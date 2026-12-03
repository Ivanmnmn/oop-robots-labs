#include "PlayerController.h"

#include <memory>
#include <optional>

PlayerController::PlayerController(PlayerInput& input, ConsoleRenderer& renderer,
								   RobotMover& mover, AbilityCaster& caster,
								   const AbilityFactory& ability_factory,
								   const Field& field)
	: input_(input),
	  renderer_(renderer),
	  mover_(mover),
	  caster_(caster),
	  ability_factory_(ability_factory),
	  field_(field) {}

void PlayerController::ChooseStartingAbility(Robot& player) {
	std::vector<AbilityType> types = ability_factory_.GetAllTypes();
	renderer_.RenderStartingAbilityChoice(types);
	int choice = ReadChoice(static_cast<int>(types.size()));
	player.GetAbilities().Add(
		ability_factory_.Create(types[static_cast<std::size_t>(choice)]));
}

PlayerTurnResult PlayerController::ExecuteCommand(Robot& player) {
	PlayerCommand command = input_.ReadCommand();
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
			return PlayerTurnResult::kEndTurn;
		case CommandType::kQuit:
			return PlayerTurnResult::kQuit;
		case CommandType::kUnknown:
			renderer_.RenderUnknownCommand();
			break;
	}
	return PlayerTurnResult::kContinue;
}

void PlayerController::OfferRankRewards(Robot& player) {
	while (player.TakeRankReward()) {
		std::vector<RankReward> rewards = CollectRankRewards(player);
		if (rewards.empty()) {
			// Все способности получены и улучшены до предела
			continue;
		}
		renderer_.RenderRankRewards(rewards);
		int choice = ReadChoice(static_cast<int>(rewards.size()));
		ApplyRankReward(player, rewards[static_cast<std::size_t>(choice)]);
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
	Position target = field_.FindRobotPosition(player);
	if (player.GetAbilities().Get(slot).NeedsTarget()) {
		renderer_.RenderTargetPrompt();
		std::optional<Position> chosen_target = input_.ReadPosition();
		if (!chosen_target.has_value()) {
			renderer_.RenderAbilityResult(AbilityResult::kInvalidTarget);
			return;
		}
		target = chosen_target.value();
	}
	renderer_.RenderAbilityResult(caster_.Cast(player, slot, target));
}

void PlayerController::UseItem(Robot& player, int slot) {
	if (!player.HasInventory() || !player.GetInventory().HasItemAt(slot)) {
		renderer_.RenderNoSuchItem();
		return;
	}
	std::unique_ptr<Item> item = player.GetInventory().TakeItem(slot);
	item->Use(player);
	renderer_.RenderItemUsed(item->GetType());
}

std::vector<RankReward> PlayerController::CollectRankRewards(
	const Robot& player) const {
	std::vector<RankReward> rewards;
	const AbilitySet& abilities = player.GetAbilities();
	for (AbilityType type : ability_factory_.GetAllTypes()) {
		if (!abilities.Has(type)) {
			rewards.push_back(RankReward{type, 0});
		}
	}
	for (int slot = 0; slot < abilities.GetCount(); ++slot) {
		const Ability& ability = abilities.Get(slot);
		if (ability.CanUpgrade()) {
			rewards.push_back(RankReward{ability.GetType(), ability.GetLevel()});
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
	while (!input_.IsClosed()) {
		std::optional<int> number = input_.ReadNumber();
		if (number.has_value() && number.value() >= 1 &&
			number.value() <= option_count) {
			return number.value() - 1;
		}
		if (!input_.IsClosed()) {
			renderer_.RenderInvalidChoice();
		}
	}
	return 0;
}
