#include "AreaStrike.h"

#include <memory>
#include <vector>

#include "AbilityContext.h"
#include "OverloadStatus.h"

AreaStrike::AreaStrike() : LeveledAbility(kMaxLevel) {}

AbilityType AreaStrike::GetType() const {
	return AbilityType::kAreaStrike;
}

std::string AreaStrike::GetName() const {
	return "Удар вокруг";
}

int AreaStrike::GetEnergyCost() const {
	return kEnergyCost;
}

bool AreaStrike::NeedsTarget() const {
	return false;
}

bool AreaStrike::CanApply(const AbilityContext& context,
						  const Position& /*target*/) const {
	return !context.GetField()
				.GetRobotsAround(context.GetUserPosition(), GetRadius())
				.empty();
}

void AreaStrike::Apply(const AbilityContext& context,
					   const Position& /*target*/) const {
	Robot& user = context.GetUser();
	int damage = user.GetAttack();
	std::vector<std::shared_ptr<Robot>> targets =
		context.GetField().GetRobotsAround(context.GetUserPosition(), GetRadius());
	for (const std::shared_ptr<Robot>& target : targets) {
		user.Strike(*target, damage);
		if (target->IsAlive()) {
			target->ApplyStatus(std::make_unique<OverloadStatus>());
		}
	}
}

std::optional<Position> AreaStrike::FindAutoTarget(
	const AbilityContext& context, const Position& /*goal*/) const {
	const Robot& user = context.GetUser();
	bool has_enemy_around = false;
	for (const std::shared_ptr<Robot>& robot :
		 context.GetField().GetRobotsAround(user.GetPosition(), GetRadius())) {
		has_enemy_around = has_enemy_around || user.IsEnemyOf(*robot);
	}
	if (!has_enemy_around) {
		return std::nullopt;
	}
	return user.GetPosition();
}

int AreaStrike::GetRadius() const {
	return kBaseRadius + GetUpgradeCount();
}
