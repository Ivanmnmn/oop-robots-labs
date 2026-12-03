#include "RepairKit.h"

#include "Robot.h"

ItemType RepairKit::GetType() const {
	return ItemType::kRepairKit;
}

void RepairKit::Use(Robot& user) const {
	user.RestoreHealth(kHealthRestored);
}

std::unique_ptr<Item> RepairKit::Clone() const {
	return std::make_unique<RepairKit>(*this);
}
