#include "CellStatusGenerator.h"

#include <stdexcept>

#include "AttackBooster.h"
#include "BurningStatus.h"
#include "EnergyCell.h"
#include "ItemPickupStatus.h"
#include "OverloadStatus.h"
#include "RepairKit.h"
#include "ShieldStatus.h"
#include "SlowStatus.h"

CellStatusGenerator::CellStatusGenerator(RandomGenerator& random)
	: random_(random) {}

std::vector<std::unique_ptr<Status>> CellStatusGenerator::GenerateForCell() {
	std::vector<StatusType> available_types = {
		StatusType::kSlow, StatusType::kOverload, StatusType::kBurning,
		StatusType::kShield, StatusType::kItemPickup};
	std::vector<std::unique_ptr<Status>> statuses;
	int status_count = RollStatusCount();
	for (int created = 0; created < status_count; ++created) {
		int index =
			random_.GetNumber(0, static_cast<int>(available_types.size()) - 1);
		StatusType type = available_types[static_cast<std::size_t>(index)];
		statuses.push_back(CreateStatus(type));
		// Один и тот же статус на клетке не повторяется
		available_types.erase(available_types.begin() + index);
	}
	return statuses;
}

int CellStatusGenerator::RollStatusCount() {
	int roll = random_.GetNumber(1, 100);
	if (roll <= kTwoStatusesChancePercent) {
		return 2;
	}
	if (roll <= kTwoStatusesChancePercent + kOneStatusChancePercent) {
		return 1;
	}
	return 0;
}

std::unique_ptr<Status> CellStatusGenerator::CreateStatus(StatusType type) {
	switch (type) {
		case StatusType::kSlow:
			return std::make_unique<SlowStatus>();
		case StatusType::kOverload:
			return std::make_unique<OverloadStatus>();
		case StatusType::kBurning:
			return std::make_unique<BurningStatus>(kCellBurningTurns);
		case StatusType::kShield:
			return std::make_unique<ShieldStatus>(kCellShieldAmount);
		case StatusType::kItemPickup:
			return std::make_unique<ItemPickupStatus>(CreateRandomItem());
		case StatusType::kAttackBoost:
			break;
	}
	throw std::invalid_argument("Такой статус не накладывается клетками");
}

std::unique_ptr<Item> CellStatusGenerator::CreateRandomItem() {
	switch (static_cast<ItemType>(random_.GetNumber(0, kItemTypeCount - 1))) {
		case ItemType::kRepairKit:
			return std::make_unique<RepairKit>();
		case ItemType::kEnergyCell:
			return std::make_unique<EnergyCell>();
		case ItemType::kAttackBooster:
			return std::make_unique<AttackBooster>();
	}
	throw std::logic_error("Неизвестный тип предмета");
}
