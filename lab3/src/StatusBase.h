#ifndef STATUS_BASE_H_
#define STATUS_BASE_H_

#include "Status.h"

// Поведение статуса "по умолчанию": ни на что не влияет
class StatusBase : public Status {
 public:
	void OnApplied(Robot& robot) override;
	int OnTurnEnd() override;
	int AbsorbDamage(int damage) override;
	bool BlocksMovement() const override;
	bool BlocksAbilities() const override;
	int GetAttackBonus() const override;
};

#endif  // STATUS_BASE_H_
