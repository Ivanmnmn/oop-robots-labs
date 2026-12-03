#include "TimedStatus.h"

#include <stdexcept>

TimedStatus::TimedStatus(int turns) : remaining_turns_(turns) {
	if (turns <= 0) {
		throw std::invalid_argument("Длительность статуса должна быть положительной");
	}
}

int TimedStatus::GetAmount() const {
	return remaining_turns_;
}

void TimedStatus::StackWith(const Status& same_status) {
	remaining_turns_ += same_status.GetAmount();
}

bool TimedStatus::IsExpired() const {
	return remaining_turns_ <= 0;
}

int TimedStatus::OnTurnEnd() {
	if (remaining_turns_ > 0) {
		--remaining_turns_;
	}
	return 0;
}
