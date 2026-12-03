#include "ItemFactory.h"

#include <stdexcept>

#include "AttackBooster.h"
#include "EnergyCell.h"
#include "RepairKit.h"

std::unique_ptr<Item> ItemFactory::Create(ItemType type) const {
	switch (type) {
		case ItemType::kRepairKit:
			return std::make_unique<RepairKit>();
		case ItemType::kEnergyCell:
			return std::make_unique<EnergyCell>();
		case ItemType::kAttackBooster:
			return std::make_unique<AttackBooster>();
	}
	throw std::invalid_argument("Неизвестный тип предмета");
}

std::vector<ItemType> ItemFactory::GetAllTypes() const {
	return {ItemType::kRepairKit, ItemType::kEnergyCell, ItemType::kAttackBooster};
}
