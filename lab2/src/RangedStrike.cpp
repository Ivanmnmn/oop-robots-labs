#include "RangedStrike.h"

#include <memory>

#include "AbilityContext.h"
#include "BurningStatus.h"

RangedStrike::RangedStrike() : LeveledAbility(kMaxLevel) {}

AbilityType RangedStrike::GetType() const {
	return AbilityType::kRangedStrike;
}

int RangedStrike::GetEnergyCost() const {
	return kEnergyCost;
}

bool RangedStrike::NeedsTarget() const {
	return true;
}

bool RangedStrike::CanApply(const AbilityContext& context,
							const Position& target) const {
	return context.IsInRange(target, kRange) &&
		   !(target == context.GetUserPosition()) &&
		   context.GetField().GetRobotAt(target) != nullptr;
}

void RangedStrike::Apply(const AbilityContext& context,
						 const Position& target) const {
	std::shared_ptr<Robot> victim = context.GetField().GetRobotAt(target);
	context.GetUser().Strike(*victim, GetDamage());
	if (victim->IsAlive()) {
		victim->ApplyStatus(std::make_unique<BurningStatus>(kBurningTurns));
	}
}

int RangedStrike::GetDamage() const {
	return kBaseDamage + GetUpgradeCount() * kDamagePerLevel;
}
