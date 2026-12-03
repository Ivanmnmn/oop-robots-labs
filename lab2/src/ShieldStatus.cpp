#include "ShieldStatus.h"

#include <algorithm>
#include <stdexcept>

ShieldStatus::ShieldStatus(int amount) : amount_(amount) {
	if (amount <= 0) {
		throw std::invalid_argument("Щит должен быть положительным");
	}
}

StatusType ShieldStatus::GetType() const {
	return StatusType::kShield;
}

std::string ShieldStatus::GetName() const {
	return "Щит";
}

int ShieldStatus::GetAmount() const {
	return amount_;
}

std::unique_ptr<Status> ShieldStatus::Clone() const {
	return std::make_unique<ShieldStatus>(*this);
}

void ShieldStatus::StackWith(const Status& same_status) {
	amount_ += same_status.GetAmount();
}

bool ShieldStatus::IsExpired() const {
	return amount_ <= 0;
}

int ShieldStatus::AbsorbDamage(int damage) {
	int absorbed = std::min(amount_, damage);
	amount_ -= absorbed;
	return damage - absorbed;
}
