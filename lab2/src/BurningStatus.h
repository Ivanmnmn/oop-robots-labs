#ifndef BURNING_STATUS_H_
#define BURNING_STATUS_H_

#include "TimedStatus.h"

// Горение: наносит урон в конце каждого хода, пока не истечёт.
// Повторное горение продлевает длительность.
class BurningStatus : public TimedStatus {
 public:
	static constexpr int kDamagePerTurn = 4;

	explicit BurningStatus(int turns);

	StatusType GetType() const override;
	std::string GetName() const override;
	std::unique_ptr<Status> Clone() const override;
	int OnTurnEnd() override;
};

#endif  // BURNING_STATUS_H_
