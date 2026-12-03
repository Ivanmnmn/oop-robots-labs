#include "StatusBase.h"

void StatusBase::OnApplied(Robot& /*robot*/) {}

int StatusBase::OnTurnEnd() {
	return 0;
}

int StatusBase::AbsorbDamage(int damage) {
	return damage;
}

bool StatusBase::BlocksMovement() const {
	return false;
}

bool StatusBase::BlocksAbilities() const {
	return false;
}

int StatusBase::GetAttackBonus() const {
	return 0;
}
