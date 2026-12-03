#include "Teleportation.h"

#include "AbilityContext.h"

Teleportation::Teleportation() : LeveledAbility(kMaxLevel) {}

AbilityType Teleportation::GetType() const {
	return AbilityType::kTeleportation;
}

int Teleportation::GetEnergyCost() const {
	return kBaseEnergyCost - GetUpgradeCount() * kCostReductionPerLevel;
}

bool Teleportation::NeedsTarget() const {
	return true;
}

bool Teleportation::CanApply(const AbilityContext& context,
							 const Position& target) const {
	return context.IsInRange(target, kRange) &&
		   context.GetField().CanStandAt(target);
}

void Teleportation::Apply(const AbilityContext& context,
						  const Position& target) const {
	context.GetMover().Teleport(context.GetUser(), target);
}
