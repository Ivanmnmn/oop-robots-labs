#include "AttackBooster.h"

#include "AttackBoostStatus.h"
#include "Robot.h"

ItemType AttackBooster::GetType() const {
	return ItemType::kAttackBooster;
}

std::string AttackBooster::GetName() const {
	return "Усилитель атаки";
}

void AttackBooster::Use(Robot& user) const {
	user.ApplyStatus(std::make_unique<AttackBoostStatus>(kBoostTurns));
}

std::unique_ptr<Item> AttackBooster::Clone() const {
	return std::make_unique<AttackBooster>(*this);
}
