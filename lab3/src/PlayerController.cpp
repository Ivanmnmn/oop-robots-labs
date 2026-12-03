#include "PlayerController.h"

#include <memory>
#include <string>

PlayerController::PlayerController(CommandSource& input, GameObserver& observer,
								   GameWorld& world)
	: input_(input),
	  observer_(observer),
	  world_(world),
	  choice_dialog_(input, observer) {}

TurnOutcome PlayerController::TakeTurn(Robot& robot) {
	std::optional<TurnOutcome> outcome;
	while (!outcome.has_value()) {
		world_.Refresh();
		observer_.OnWorldChanged(world_);
		outcome = Execute(robot, input_.ReadCommand());
		OfferRankRewards(robot);
		if (!outcome.has_value() && !CanContinueTurn(robot)) {
			outcome = TurnOutcome::kFinished;
		}
	}
	return *outcome;
}

void PlayerController::ChooseStartingAbility(Robot& robot) {
	const AbilityFactory& factory = world_.GetAbilityFactory();
	std::vector<AbilityType> types = factory.GetAllTypes();
	std::vector<std::string> names;
	for (AbilityType type : types) {
		names.push_back(factory.Create(type)->GetName());
	}
	int choice = choice_dialog_.Ask("Выберите стартовую способность", names)
					 .value_or(0);
	robot.GetAbilities().Add(factory.Create(types[static_cast<std::size_t>(choice)]));
	Report(EventCategory::kGameInfo,
		   "Стартовая способность: " + names[static_cast<std::size_t>(choice)]);
}

std::optional<TurnOutcome> PlayerController::Execute(Robot& robot,
													 const Command& command) {
	std::optional<TurnOutcome> outcome;
	switch (command.kind) {
		case CommandKind::kMove:
			Move(robot, command.direction);
			break;
		case CommandKind::kUseAbility:
			UseAbility(robot, command.slot);
			break;
		case CommandKind::kUseItem:
			UseItem(robot, command.slot);
			break;
		case CommandKind::kSwitchView:
			observer_.OnViewSwitchRequested();
			break;
		case CommandKind::kEndTurn:
			Report(EventCategory::kGameInfo, "Игрок завершил ход");
			outcome = TurnOutcome::kFinished;
			break;
		case CommandKind::kSave:
			outcome = TurnOutcome::kSaveRequested;
			break;
		case CommandKind::kLoad:
			outcome = TurnOutcome::kLoadRequested;
			break;
		case CommandKind::kExitToMenu:
			outcome = TurnOutcome::kExitToMenu;
			break;
		case CommandKind::kUnknown:
			Report(EventCategory::kGameError, "Неизвестная команда");
			break;
	}
	return outcome;
}

void PlayerController::Move(Robot& robot, Direction direction) {
	Position from = robot.GetPosition();
	MoveResult result = world_.GetMover().TryMove(robot, direction);
	Report(messages_.IsMoveError(result) ? EventCategory::kGameError
										 : EventCategory::kGameInfo,
		   messages_.DescribeMove(robot, from, result));
}

void PlayerController::UseAbility(Robot& robot, int slot) {
	if (!robot.GetAbilities().HasSlot(slot)) {
		Report(EventCategory::kGameError, "Нет способности с таким номером");
		return;
	}
	if (!world_.CanUseAbilityThisTurn()) {
		Report(EventCategory::kGameError,
			   "Модификатор сложности: в этом ходу способность уже применялась");
		return;
	}
	const Ability& ability = robot.GetAbilities().Get(slot);
	std::optional<Position> target = robot.GetPosition();
	if (ability.NeedsTarget()) {
		observer_.OnTargetRequested();
		target = input_.ReadTarget();
	}
	if (!target.has_value()) {
		Report(EventCategory::kGameError, "Цель способности не введена");
		return;
	}
	std::string name = ability.GetName();
	Position user_position = robot.GetPosition();
	AbilityResult result = world_.GetCaster().Cast(robot, slot, *target);
	if (result == AbilityResult::kUsed) {
		world_.RegisterAbilityUse();
	}
	Report(result == AbilityResult::kUsed ? EventCategory::kGameInfo
										  : EventCategory::kGameError,
		   messages_.DescribeAbility(robot, user_position, name, *target, result));
}

void PlayerController::UseItem(Robot& robot, int slot) {
	if (!robot.HasInventory() || !robot.GetInventory().HasItemAt(slot)) {
		Report(EventCategory::kGameError, "Нет предмета с таким номером");
		return;
	}
	std::unique_ptr<Item> item = robot.GetInventory().TakeItem(slot);
	item->Use(robot);
	Report(EventCategory::kGameInfo, "Игрок использовал предмет: " + item->GetName());
}

void PlayerController::OfferRankRewards(Robot& robot) {
	while (robot.TakeRankReward()) {
		Report(EventCategory::kGameInfo,
			   "Игрок получил ранг " + std::to_string(robot.GetRank()));
		std::vector<RankReward> rewards = CollectRankRewards(robot);
		// Если выбирать нечего, награда пропадает
		if (!rewards.empty()) {
			std::vector<std::string> options;
			for (const RankReward& reward : rewards) {
				options.push_back(
					reward.current_level == 0
						? "Новая способность: " + reward.ability_name
						: "Улучшить: " + reward.ability_name + " (ур. " +
							  std::to_string(reward.current_level) + " -> " +
							  std::to_string(reward.current_level + 1) + ")");
			}
			int choice =
				choice_dialog_.Ask("Новый ранг! Выберите награду", options).value_or(0);
			ApplyRankReward(robot, rewards[static_cast<std::size_t>(choice)]);
			Report(EventCategory::kGameInfo,
				   "Награда за ранг: " + options[static_cast<std::size_t>(choice)]);
		}
	}
}

std::vector<RankReward> PlayerController::CollectRankRewards(
	const Robot& robot) const {
	const AbilityFactory& factory = world_.GetAbilityFactory();
	std::vector<RankReward> rewards;
	const AbilitySet& abilities = robot.GetAbilities();
	for (AbilityType type : factory.GetAllTypes()) {
		if (!abilities.Has(type)) {
			rewards.push_back(RankReward{type, 0, factory.Create(type)->GetName()});
		}
	}
	bool are_upgrades_allowed =
		!world_.GetDifficulty().HasModifier(DifficultyModifier::kNoUpgrades);
	for (int slot = 0; slot < abilities.GetCount() && are_upgrades_allowed; ++slot) {
		const Ability& ability = abilities.Get(slot);
		if (ability.CanUpgrade()) {
			rewards.push_back(
				RankReward{ability.GetType(), ability.GetLevel(), ability.GetName()});
		}
	}
	return rewards;
}

void PlayerController::ApplyRankReward(Robot& robot, const RankReward& reward) {
	if (reward.current_level == 0) {
		robot.GetAbilities().Add(world_.GetAbilityFactory().Create(reward.ability_type));
	} else {
		robot.GetAbilities().GetByType(reward.ability_type).Upgrade();
	}
}

bool PlayerController::CanContinueTurn(const Robot& robot) const {
	bool has_items = robot.HasInventory() && !robot.GetInventory().IsEmpty();
	bool can_use_ability = world_.CanUseAbilityThisTurn() &&
						   robot.GetAbilities().HasAffordable(robot.GetEnergy());
	return robot.IsAlive() &&
		   (robot.HasMovementPoints() || can_use_ability || has_items);
}

void PlayerController::Report(EventCategory category, const std::string& message) {
	observer_.OnEvent(GameEvent(category, message));
}
