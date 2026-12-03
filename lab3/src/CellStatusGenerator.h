#ifndef CELL_STATUS_GENERATOR_H_
#define CELL_STATUS_GENERATOR_H_

#include <memory>
#include <vector>

#include "ItemFactory.h"
#include "RandomGenerator.h"
#include "Status.h"
#include "StatusFactory.h"

// Случайные статусы для клеток при генерации уровня
class CellStatusGenerator {
 public:
	// extra_chance_percent - насколько чаще обычного появляются клетки со
	// статусами (растёт с номером уровня)
	CellStatusGenerator(RandomGenerator& random, int extra_chance_percent);

	// От 0 до 2 разных статусов
	std::vector<std::unique_ptr<Status>> GenerateForCell();

 private:
	static constexpr int kTwoStatusesChancePercent = 4;
	static constexpr int kOneStatusChancePercent = 14;
	static constexpr int kMaxExtraChancePercent = 40;

	int RollStatusCount();
	std::unique_ptr<Status> CreateStatus(int variant_index);

	RandomGenerator& random_;
	int extra_chance_percent_;
	StatusFactory status_factory_;
	ItemFactory item_factory_;
};

#endif  // CELL_STATUS_GENERATOR_H_
