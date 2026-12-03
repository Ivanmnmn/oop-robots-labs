#include "AttackBoostStatus.h"

AttackBoostStatus::AttackBoostStatus(int turns) : TimedStatus(turns) {}

StatusType AttackBoostStatus::GetType() const {
	return StatusType::kAttackBoost;
}

std::string AttackBoostStatus::GetName() const {
	return "Усиление атаки";
}

std::unique_ptr<Status> AttackBoostStatus::Clone() const {
	return std::make_unique<AttackBoostStatus>(*this);
}

int AttackBoostStatus::GetAttackBonus() const {
	return IsExpired() ? 0 : kAttackBonus;
}
