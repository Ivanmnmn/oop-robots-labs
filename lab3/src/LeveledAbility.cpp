#include "LeveledAbility.h"

#include <stdexcept>

LeveledAbility::LeveledAbility(int max_level) : level_(1), max_level_(max_level) {
	if (max_level < 1) {
		throw std::invalid_argument("Максимальный уровень способности меньше 1");
	}
}

int LeveledAbility::GetLevel() const {
	return level_;
}

bool LeveledAbility::CanUpgrade() const {
	return level_ < max_level_;
}

void LeveledAbility::Upgrade() {
	if (!CanUpgrade()) {
		throw std::logic_error("Способность уже максимального уровня");
	}
	++level_;
}

int LeveledAbility::GetUpgradeCount() const {
	return level_ - 1;
}
