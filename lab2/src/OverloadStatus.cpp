#include "OverloadStatus.h"

StatusType OverloadStatus::GetType() const {
	return StatusType::kOverload;
}

std::string OverloadStatus::GetName() const {
	return "Перегрузка";
}

int OverloadStatus::GetAmount() const {
	return 1;
}

std::unique_ptr<Status> OverloadStatus::Clone() const {
	return std::make_unique<OverloadStatus>(*this);
}

void OverloadStatus::StackWith(const Status& /*same_status*/) {
	// Повторная перегрузка ничего не добавляет
}

bool OverloadStatus::IsExpired() const {
	// Снимается не по времени, а при попытке использовать способность
	return false;
}

bool OverloadStatus::BlocksAbilities() const {
	return true;
}
