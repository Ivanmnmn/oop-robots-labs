#include "StatusFactory.h"

#include <stdexcept>

#include "AttackBoostStatus.h"
#include "BurningStatus.h"
#include "ItemPickupStatus.h"
#include "OverloadStatus.h"
#include "ShieldStatus.h"
#include "SlowStatus.h"

std::unique_ptr<Status> StatusFactory::Create(StatusType type, int amount) const {
	switch (type) {
		case StatusType::kSlow:
			return std::make_unique<SlowStatus>(amount);
		case StatusType::kOverload:
			return std::make_unique<OverloadStatus>();
		case StatusType::kBurning:
			return std::make_unique<BurningStatus>(amount);
		case StatusType::kShield:
			return std::make_unique<ShieldStatus>(amount);
		case StatusType::kAttackBoost:
			return std::make_unique<AttackBoostStatus>(amount);
		case StatusType::kItemPickup:
			if (amount < 0 || amount > static_cast<int>(ItemType::kAttackBooster)) {
				throw std::invalid_argument("Неизвестный тип предмета");
			}
			return CreateItemPickup(static_cast<ItemType>(amount));
	}
	throw std::invalid_argument("Неизвестный тип статуса");
}

std::unique_ptr<Status> StatusFactory::CreateItemPickup(ItemType item_type) const {
	return std::make_unique<ItemPickupStatus>(item_factory_.Create(item_type));
}

std::vector<StatusType> StatusFactory::GetRandomizableTypes() const {
	return {StatusType::kSlow, StatusType::kOverload, StatusType::kBurning,
			StatusType::kShield};
}

int StatusFactory::GetDefaultAmount(StatusType type) const {
	switch (type) {
		case StatusType::kBurning:
			return kDefaultBurningTurns;
		case StatusType::kShield:
			return kDefaultShieldAmount;
		case StatusType::kSlow:
			return kDefaultSlowTurns;
		case StatusType::kOverload:
		case StatusType::kAttackBoost:
		case StatusType::kItemPickup:
			break;
	}
	return 1;
}
