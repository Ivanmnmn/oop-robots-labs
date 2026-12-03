#include "ItemPickupStatus.h"

#include <stdexcept>

#include "Inventory.h"
#include "Robot.h"

ItemPickupStatus::ItemPickupStatus(std::unique_ptr<Item> item)
	: item_(std::move(item)) {
	if (item_ == nullptr) {
		throw std::invalid_argument("Статус получения предмета без предмета");
	}
}

StatusType ItemPickupStatus::GetType() const {
	return StatusType::kItemPickup;
}

std::string ItemPickupStatus::GetName() const {
	return "Получение предмета";
}

int ItemPickupStatus::GetAmount() const {
	// Величина статуса получения предмета - тип выдаваемого предмета
	return static_cast<int>(item_->GetType());
}

std::unique_ptr<Status> ItemPickupStatus::Clone() const {
	return std::make_unique<ItemPickupStatus>(item_->Clone());
}

void ItemPickupStatus::StackWith(const Status& /*same_status*/) {
	// Не хранится на роботе, поэтому складывать нечего
}

bool ItemPickupStatus::IsExpired() const {
	// Действует мгновенно в OnApplied
	return true;
}

void ItemPickupStatus::OnApplied(Robot& robot) {
	if (robot.HasInventory()) {
		robot.GetInventory().AddItem(item_->Clone());
	}
}

