#include "Inventory.h"

#include <stdexcept>

Inventory::Inventory(int capacity) : capacity_(capacity) {
	if (capacity <= 0) {
		throw std::invalid_argument("Вместимость инвентаря должна быть положительной");
	}
}

bool Inventory::AddItem(std::unique_ptr<Item> item) {
	if (item == nullptr) {
		throw std::invalid_argument("Пустой предмет");
	}
	if (GetItemCount() >= capacity_) {
		return false;
	}
	items_.push_back(std::move(item));
	return true;
}

bool Inventory::HasItemAt(int slot) const {
	return slot >= 0 && slot < GetItemCount();
}

std::unique_ptr<Item> Inventory::TakeItem(int slot) {
	CheckSlot(slot);
	auto position = items_.begin() + slot;
	std::unique_ptr<Item> item = std::move(*position);
	items_.erase(position);
	return item;
}

const Item& Inventory::GetItem(int slot) const {
	CheckSlot(slot);
	return *items_[static_cast<std::size_t>(slot)];
}

int Inventory::GetItemCount() const {
	return static_cast<int>(items_.size());
}

int Inventory::GetCapacity() const {
	return capacity_;
}

bool Inventory::IsEmpty() const {
	return items_.empty();
}

void Inventory::CheckSlot(int slot) const {
	if (!HasItemAt(slot)) {
		throw std::out_of_range("В инвентаре нет такого слота");
	}
}
