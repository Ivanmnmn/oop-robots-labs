#ifndef CELL_STATUS_GENERATOR_H_
#define CELL_STATUS_GENERATOR_H_

#include <memory>
#include <vector>

#include "Item.h"
#include "RandomGenerator.h"
#include "Status.h"

// Случайные статусы для клеток при генерации уровня
class CellStatusGenerator {
 public:
	explicit CellStatusGenerator(RandomGenerator& random);

	// От 0 до 2 разных статусов. Чем больше статусов, тем реже такая клетка.
	std::vector<std::unique_ptr<Status>> GenerateForCell();

 private:
	static constexpr int kTwoStatusesChancePercent = 4;
	static constexpr int kOneStatusChancePercent = 14;
	static constexpr int kItemTypeCount = 3;
	static constexpr int kCellBurningTurns = 2;
	static constexpr int kCellShieldAmount = 10;

	int RollStatusCount();
	std::unique_ptr<Status> CreateStatus(StatusType type);
	std::unique_ptr<Item> CreateRandomItem();

	RandomGenerator& random_;
};

#endif  // CELL_STATUS_GENERATOR_H_
