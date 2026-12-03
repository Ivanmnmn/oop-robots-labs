#include "DisplayNames.h"

std::string DisplayNames::GetAbilityName(AbilityType type) const {
	switch (type) {
		case AbilityType::kAreaStrike:
			return "Удар вокруг";
		case AbilityType::kRangedStrike:
			return "Дальний удар";
		case AbilityType::kHealing:
			return "Лечение";
		case AbilityType::kTeleportation:
			return "Телепортация";
	}
	return "?";
}

std::string DisplayNames::GetStatusName(StatusType type) const {
	switch (type) {
		case StatusType::kSlow:
			return "Замедление";
		case StatusType::kOverload:
			return "Перегрузка";
		case StatusType::kBurning:
			return "Горение";
		case StatusType::kShield:
			return "Щит";
		case StatusType::kAttackBoost:
			return "Усиление атаки";
		case StatusType::kItemPickup:
			return "Получение предмета";
	}
	return "?";
}

std::string DisplayNames::GetItemName(ItemType type) const {
	switch (type) {
		case ItemType::kRepairKit:
			return "Ремкомплект";
		case ItemType::kEnergyCell:
			return "Энергоячейка";
		case ItemType::kAttackBooster:
			return "Усилитель атаки";
	}
	return "?";
}

std::string DisplayNames::GetViewModeName(ViewMode mode) const {
	switch (mode) {
		case ViewMode::kStandard:
			return "стандартный";
		case ViewMode::kEnemies:
			return "подсветка врагов";
		case ViewMode::kImpassable:
			return "подсветка непроходимых клеток";
		case ViewMode::kStatusCells:
			return "подсветка клеток со статусами";
	}
	return "?";
}
