#include "CellStatusGenerator.h"

#include <algorithm>
#include <stdexcept>

CellStatusGenerator::CellStatusGenerator(RandomGenerator& random,
										 int extra_chance_percent)
	: random_(random),
	  extra_chance_percent_(std::min(extra_chance_percent, kMaxExtraChancePercent)) {
	if (extra_chance_percent < 0) {
		throw std::invalid_argument("Добавка к шансу статусов не может быть отрицательной");
	}
}

std::vector<std::unique_ptr<Status>> CellStatusGenerator::GenerateForCell() {
	// Варианты: статусы, которые бывают случайными, и получение предмета
	int variant_count =
		static_cast<int>(status_factory_.GetRandomizableTypes().size()) + 1;
	std::vector<int> available_variants;
	for (int variant = 0; variant < variant_count; ++variant) {
		available_variants.push_back(variant);
	}
	std::vector<std::unique_ptr<Status>> statuses;
	int status_count = RollStatusCount();
	for (int created = 0; created < status_count; ++created) {
		int index =
			random_.GetNumber(0, static_cast<int>(available_variants.size()) - 1);
		statuses.push_back(
			CreateStatus(available_variants[static_cast<std::size_t>(index)]));
		// Один и тот же статус на клетке не повторяется
		available_variants.erase(available_variants.begin() + index);
	}
	return statuses;
}

int CellStatusGenerator::RollStatusCount() {
	// Добавка делится между клетками с одним и с двумя статусами,
	// клетки с двумя статусами всё равно остаются более редкими
	int two_chance = kTwoStatusesChancePercent + extra_chance_percent_ / 4;
	int one_chance = kOneStatusChancePercent + extra_chance_percent_ * 3 / 4;
	int roll = random_.GetNumber(1, 100);
	int status_count = 0;
	if (roll <= two_chance) {
		status_count = 2;
	} else if (roll <= two_chance + one_chance) {
		status_count = 1;
	}
	return status_count;
}

std::unique_ptr<Status> CellStatusGenerator::CreateStatus(int variant_index) {
	std::vector<StatusType> types = status_factory_.GetRandomizableTypes();
	if (variant_index < static_cast<int>(types.size())) {
		StatusType type = types[static_cast<std::size_t>(variant_index)];
		return status_factory_.Create(type, status_factory_.GetDefaultAmount(type));
	}
	std::vector<ItemType> item_types = item_factory_.GetAllTypes();
	int item_index = random_.GetNumber(0, static_cast<int>(item_types.size()) - 1);
	return status_factory_.CreateItemPickup(
		item_types[static_cast<std::size_t>(item_index)]);
}
