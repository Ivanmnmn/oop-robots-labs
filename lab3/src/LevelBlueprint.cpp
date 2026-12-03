#include "LevelBlueprint.h"

#include <stdexcept>
#include <utility>

#include "Field.h"
#include "RobotFactory.h"

LevelBlueprint::LevelBlueprint(std::vector<std::string> rows)
	: rows_(std::move(rows)) {
	CheckShape();
	CheckSymbols();
	CheckFactories();
}

int LevelBlueprint::GetRowCount() const {
	return static_cast<int>(rows_.size());
}

int LevelBlueprint::GetColumnCount() const {
	return static_cast<int>(rows_.front().size());
}

char LevelBlueprint::GetSymbol(const Position& position) const {
	if (position.GetRow() < 0 || position.GetRow() >= GetRowCount() ||
		position.GetColumn() < 0 || position.GetColumn() >= GetColumnCount()) {
		throw std::out_of_range("Клетка вне карты уровня");
	}
	return rows_[static_cast<std::size_t>(position.GetRow())]
				[static_cast<std::size_t>(position.GetColumn())];
}

Position LevelBlueprint::GetPlayerStart() const {
	Position start;
	for (int row = 0; row < GetRowCount(); ++row) {
		for (int column = 0; column < GetColumnCount(); ++column) {
			if (GetSymbol(Position(row, column)) == kPlayerStart) {
				start = Position(row, column);
			}
		}
	}
	return start;
}

std::vector<Position> LevelBlueprint::GetFactoryCorners() const {
	// Клетки F разбиваются на непересекающиеся квадраты 2x2: при обходе
	// построчно первая непокрытая клетка F - левый верхний угол завода
	std::vector<Position> corners;
	std::vector<std::vector<bool>> is_covered(
		rows_.size(), std::vector<bool>(rows_.front().size(), false));
	for (int row = 0; row < GetRowCount(); ++row) {
		for (int column = 0; column < GetColumnCount(); ++column) {
			if (IsFactoryAt(row, column) && !is_covered[row][column]) {
				corners.emplace_back(row, column);
				CoverFactory(row, column, is_covered);
			}
		}
	}
	return corners;
}

void LevelBlueprint::CheckShape() const {
	if (rows_.empty()) {
		throw std::invalid_argument("Пустая карта уровня");
	}
	for (const std::string& row : rows_) {
		if (row.size() != rows_.front().size()) {
			throw std::invalid_argument("Строки карты уровня разной длины");
		}
	}
	if (GetRowCount() < Field::kMinSize || GetRowCount() > Field::kMaxSize ||
		GetColumnCount() < Field::kMinSize || GetColumnCount() > Field::kMaxSize) {
		throw std::invalid_argument("Недопустимый размер карты уровня");
	}
}

void LevelBlueprint::CheckSymbols() const {
	int player_count = 0;
	int enemy_or_factory_count = 0;
	for (const std::string& row : rows_) {
		for (char symbol : row) {
			if (!IsKnownSymbol(symbol)) {
				throw std::invalid_argument(std::string("Неизвестный символ на карте: ") +
											symbol);
			}
			player_count += symbol == kPlayerStart ? 1 : 0;
			enemy_or_factory_count += symbol == kEnemy || symbol == kFactory ? 1 : 0;
		}
	}
	if (player_count != 1) {
		throw std::invalid_argument("На карте должен быть ровно один старт игрока P");
	}
	if (enemy_or_factory_count == 0) {
		throw std::invalid_argument("На карте нет ни врагов, ни заводов");
	}
}

void LevelBlueprint::CheckFactories() const {
	GetFactoryCorners();
}

void LevelBlueprint::CoverFactory(
	int row, int column, std::vector<std::vector<bool>>& is_covered) const {
	for (int row_offset = 0; row_offset < RobotFactory::kSize; ++row_offset) {
		for (int column_offset = 0; column_offset < RobotFactory::kSize;
			 ++column_offset) {
			int factory_row = row + row_offset;
			int factory_column = column + column_offset;
			if (!IsFactoryAt(factory_row, factory_column) ||
				is_covered[factory_row][factory_column]) {
				throw std::invalid_argument("Завод F должен быть квадратом 2x2");
			}
			is_covered[factory_row][factory_column] = true;
		}
	}
}

bool LevelBlueprint::IsKnownSymbol(char symbol) const {
	bool is_cost = symbol >= '2' && symbol <= '9';
	return is_cost || symbol == kFloor || symbol == kWall || symbol == kFactory ||
		   symbol == kPlayerStart || symbol == kEnemy;
}

bool LevelBlueprint::IsFactoryAt(int row, int column) const {
	return row >= 0 && row < GetRowCount() && column >= 0 &&
		   column < GetColumnCount() &&
		   rows_[static_cast<std::size_t>(row)][static_cast<std::size_t>(column)] ==
			   kFactory;
}
