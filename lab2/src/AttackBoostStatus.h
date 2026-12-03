#ifndef ATTACK_BOOST_STATUS_H_
#define ATTACK_BOOST_STATUS_H_

#include "TimedStatus.h"

// Временное повышение атаки (от предмета). Повторное наложение продлевает.
class AttackBoostStatus : public TimedStatus {
 public:
	static constexpr int kAttackBonus = 10;

	explicit AttackBoostStatus(int turns);

	StatusType GetType() const override;
	std::string GetName() const override;
	std::unique_ptr<Status> Clone() const override;
	int GetAttackBonus() const override;
};

#endif  // ATTACK_BOOST_STATUS_H_
