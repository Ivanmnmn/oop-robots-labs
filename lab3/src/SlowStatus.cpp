#include "SlowStatus.h"

SlowStatus::SlowStatus() : TimedStatus(kTurnsPerApplication) {}

SlowStatus::SlowStatus(int turns) : TimedStatus(turns) {}

StatusType SlowStatus::GetType() const {
	return StatusType::kSlow;
}

std::string SlowStatus::GetName() const {
	return "Замедление";
}

std::unique_ptr<Status> SlowStatus::Clone() const {
	return std::make_unique<SlowStatus>(*this);
}

bool SlowStatus::BlocksMovement() const {
	return !IsExpired();
}
