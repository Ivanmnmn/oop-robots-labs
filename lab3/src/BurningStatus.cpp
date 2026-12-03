#include "BurningStatus.h"

BurningStatus::BurningStatus(int turns) : TimedStatus(turns) {}

StatusType BurningStatus::GetType() const {
	return StatusType::kBurning;
}

std::string BurningStatus::GetName() const {
	return "Горение";
}

std::unique_ptr<Status> BurningStatus::Clone() const {
	return std::make_unique<BurningStatus>(*this);
}

int BurningStatus::OnTurnEnd() {
	if (IsExpired()) {
		return 0;
	}
	TimedStatus::OnTurnEnd();
	return kDamagePerTurn;
}
