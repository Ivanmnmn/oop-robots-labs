#include "RangedStrike.h"

#include <memory>

#include "AbilityContext.h"
#include "BurningStatus.h"

RangedStrike::RangedStrike() : LeveledAbility(kMaxLevel) {}

AbilityType RangedStrike::GetType() const {
	return AbilityType::kRangedStrike;
}

std::string RangedStrike::GetName() const {
	return "Дальний удар";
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

std::optional<Position> RangedStrike::FindAutoTarget(
	const AbilityContext& context, const Position& goal) const {
	if (!CanApply(context, goal) ||
		!context.GetUser().IsEnemyOf(*context.GetField().GetRobotAt(goal))) {
		return std::nullopt;
	}
	return goal;
}

int RangedStrike::GetDamage() const {
	return kBaseDamage + GetUpgradeCount() * kDamagePerLevel;
}
