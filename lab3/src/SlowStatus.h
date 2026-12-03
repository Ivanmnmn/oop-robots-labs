#ifndef SLOW_STATUS_H_
#define SLOW_STATUS_H_

#include "TimedStatus.h"

// Замедление: запрещает передвижение до конца хода
class SlowStatus : public TimedStatus {
 public:
	static constexpr int kTurnsPerApplication = 1;

	SlowStatus();
	explicit SlowStatus(int turns);

	StatusType GetType() const override;
	std::string GetName() const override;
	std::unique_ptr<Status> Clone() const override;
	bool BlocksMovement() const override;
};

#endif  // SLOW_STATUS_H_
