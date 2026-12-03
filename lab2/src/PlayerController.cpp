#include "PlayerController.h"

#include <memory>
#include <optional>
#include <string>
#include <utility>

PlayerController::PlayerController(PlayerInput& input, ConsoleRenderer& renderer,
								   RobotMover& mover, AbilityCaster& caster,
								   const AbilityFactory& ability_factory,
								   std::function<void()> before_command)
	: input_(input),
	  renderer_(renderer),
	  mover_(mover),
	  caster_(caster),
	  ability_factory_(ability_factory),
	  before_command_(std::move(before_command)) {}

TurnOutcome PlayerController::TakeTurn(Robot& robot) {
	PlayerTurnResult result = PlayerTurnResult::kContinue;
	while (result == PlayerTurnResult::kContinue) {
		before_command_();
		result = ExecuteCommand(robot);
		OfferRankRewards(robot);
		if (result == PlayerTurnResult::kContinue && !CanContinueTurn(robot)) {
			result = PlayerTurnResult::kEndTurn;
		}
	}
	return result == PlayerTurnResult::kQuit ? TurnOutcome::kQuit
											 : TurnOutcome::kFinished;
}

void PlayerController::ChooseStartingAbility(Robot& player) {
	std::vector<AbilityType> types = ability_factory_.GetAllTypes();
	std::vector<std::string> names;
	for (AbilityType type : types) {
		names.push_back(ability_factory_.Create(type)->GetName());
	}
	renderer_.RenderStartingAbilityChoice(names);
	int choice = ReadChoice(static_cast<int>(types.size()));
	player.GetAbilities().Add(
		ability_factory_.Create(types[static_cast<std::size_t>(choice)]));
}

PlayerTurnResult PlayerController::ExecuteCommand(Robot& player) {
	PlayerCommand command = input_.ReadCommand();
	PlayerTurnResult result = PlayerTurnResult::kContinue;
	switch (command.type) {
		case CommandType::kMove:
			renderer_.RenderMoveResult(mover_.TryMove(player, command.direction));
			break;
		case CommandType::kUseAbility:
			UseAbility(player, command.slot);
			break;
		case CommandType::kUseItem:
			UseItem(player, command.slot);
			break;
		case CommandType::kSwitchView:
			renderer_.SwitchViewMode();
			break;
		case CommandType::kEndTurn:
			result = PlayerTurnResult::kEndTurn;
			break;
		case CommandType::kQuit:
			result = PlayerTurnResult::kQuit;
			break;
		case CommandType::kUnknown:
			renderer_.RenderUnknownCommand();
			break;
	}
	return result;
}

void PlayerController::OfferRankRewards(Robot& player) {
	while (player.TakeRankReward()) {
		std::vector<RankReward> rewards = CollectRankRewards(player);
		// Если всё получено и улучшено до предела, награда пропадает
		if (!rewards.empty()) {
			renderer_.RenderRankRewards(rewards);
			int choice = ReadChoice(static_cast<int>(rewards.size()));
			ApplyRankReward(player, rewards[static_cast<std::size_t>(choice)]);
		}
	}
}

bool PlayerController::CanContinueTurn(const Robot& player) const {
	bool has_items = player.HasInventory() && !player.GetInventory().IsEmpty();
	return player.HasMovementPoints() ||
		   player.GetAbilities().HasAffordable(player.GetEnergy()) || has_items;
}

void PlayerController::UseAbility(Robot& player, int slot) {
	if (!player.GetAbilities().HasSlot(slot)) {
		renderer_.RenderAbilityResult(AbilityResult::kNoSuchAbility);
		return;
	}
	std::optional<Position> target = player.GetPosition();
	if (player.GetAbilities().Get(slot).NeedsTarget()) {
		renderer_.RenderTargetPrompt();
		target = input_.ReadPosition();
	}
	if (target.has_value()) {
		renderer_.RenderAbilityResult(caster_.Cast(player, slot, *target));
	} else {
		renderer_.RenderAbilityResult(AbilityResult::kInvalidTarget);
	}
}

void PlayerController::UseItem(Robot& player, int slot) {
	if (!player.HasInventory() || !player.GetInventory().HasItemAt(slot)) {
		renderer_.RenderNoSuchItem();
		return;
	}
	std::unique_ptr<Item> item = player.GetInventory().TakeItem(slot);
	item->Use(player);
	renderer_.RenderItemUsed(*item);
}

std::vector<RankReward> PlayerController::CollectRankRewards(
	const Robot& player) const {
	std::vector<RankReward> rewards;
	const AbilitySet& abilities = player.GetAbilities();
	for (AbilityType type : ability_factory_.GetAllTypes()) {
		if (!abilities.Has(type)) {
			rewards.push_back(
				RankReward{type, 0, ability_factory_.Create(type)->GetName()});
		}
	}
	for (int slot = 0; slot < abilities.GetCount(); ++slot) {
		const Ability& ability = abilities.Get(slot);
		if (ability.CanUpgrade()) {
			rewards.push_back(RankReward{ability.GetType(), ability.GetLevel(),
										 ability.GetName()});
		}
	}
	return rewards;
}

void PlayerController::ApplyRankReward(Robot& player, const RankReward& reward) {
	if (reward.current_level == 0) {
		player.GetAbilities().Add(ability_factory_.Create(reward.ability_type));
	} else {
		player.GetAbilities().GetByType(reward.ability_type).Upgrade();
	}
}

int PlayerController::ReadChoice(int option_count) {
	std::optional<int> choice;
	while (!choice.has_value() && !input_.IsClosed()) {
		std::optional<int> number = input_.ReadNumber();
		if (number.has_value() && number.value() >= 1 &&
			number.value() <= option_count) {
			choice = number.value() - 1;
		} else if (!input_.IsClosed()) {
			renderer_.RenderInvalidChoice();
		}
	}
	return choice.value_or(0);
}
