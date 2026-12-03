#include "AbilityCaster.h"

#include "AbilityContext.h"

AbilityCaster::AbilityCaster(Field& field, RobotMover& mover)
	: field_(field), mover_(mover) {}

AbilityResult AbilityCaster::Cast(Robot& user, int slot, const Position& target) {
	if (!user.GetAbilities().HasSlot(slot)) {
		return AbilityResult::kNoSuchAbility;
	}
	const Ability& ability = user.GetAbilities().Get(slot);
	AbilityContext context(user, field_, mover_);
	if (user.GetEnergy() < ability.GetEnergyCost()) {
		return AbilityResult::kNotEnoughEnergy;
	}
	if (!ability.CanApply(context, target)) {
		return AbilityResult::kInvalidTarget;
	}
	// Перегрузка снимается этой попыткой, способность не срабатывает
	if (user.TryConsumeAbilityBlock()) {
		return AbilityResult::kBlockedByOverload;
	}
	user.SpendEnergy(ability.GetEnergyCost());
	ability.Apply(context, target);
	return AbilityResult::kUsed;
}
