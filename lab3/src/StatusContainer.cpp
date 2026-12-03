#include "StatusContainer.h"

#include <algorithm>
#include <stdexcept>

void StatusContainer::Add(std::unique_ptr<Status> status) {
	if (status == nullptr) {
		throw std::invalid_argument("Пустой статус");
	}
	if (status->IsExpired()) {
		// Мгновенные статусы уже сработали при наложении
		return;
	}
	auto same_type = std::find_if(
		statuses_.begin(), statuses_.end(),
		[&status](const std::unique_ptr<Status>& current) {
			return current->GetType() == status->GetType();
		});
	if (same_type != statuses_.end()) {
		(*same_type)->StackWith(*status);
		return;
	}
	statuses_.push_back(std::move(status));
}

bool StatusContainer::BlocksMovement() const {
	return std::any_of(statuses_.begin(), statuses_.end(),
					   [](const std::unique_ptr<Status>& status) {
						   return status->BlocksMovement();
					   });
}

bool StatusContainer::TryConsumeAbilityBlock() {
	auto blockers_begin = std::remove_if(
		statuses_.begin(), statuses_.end(),
		[](const std::unique_ptr<Status>& status) {
			return status->BlocksAbilities();
		});
	bool was_blocked = blockers_begin != statuses_.end();
	statuses_.erase(blockers_begin, statuses_.end());
	return was_blocked;
}

int StatusContainer::AbsorbDamage(int damage) {
	for (const std::unique_ptr<Status>& status : statuses_) {
		damage = status->AbsorbDamage(damage);
	}
	RemoveExpired();
	return damage;
}

int StatusContainer::GetAttackBonus() const {
	int bonus = 0;
	for (const std::unique_ptr<Status>& status : statuses_) {
		bonus += status->GetAttackBonus();
	}
	return bonus;
}

int StatusContainer::ProcessTurnEnd() {
	int damage = 0;
	for (const std::unique_ptr<Status>& status : statuses_) {
		damage += status->OnTurnEnd();
	}
	RemoveExpired();
	return damage;
}

const std::vector<std::unique_ptr<Status>>& StatusContainer::GetAll() const {
	return statuses_;
}

void StatusContainer::Clear() {
	statuses_.clear();
}

void StatusContainer::RemoveExpired() {
	statuses_.erase(std::remove_if(statuses_.begin(), statuses_.end(),
								   [](const std::unique_ptr<Status>& status) {
									   return status->IsExpired();
								   }),
					statuses_.end());
}
