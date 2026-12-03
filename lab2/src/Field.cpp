#include "Field.h"

#include <stdexcept>

Field::Field(int row_count, int column_count)
	: row_count_(row_count), column_count_(column_count) {
	if (row_count < kMinSize || row_count > kMaxSize ||
		column_count < kMinSize || column_count > kMaxSize) {
		throw std::invalid_argument("Недопустимый размер игрового поля");
	}
	cells_.resize(row_count * column_count);
}

int Field::GetRowCount() const {
	return row_count_;
}

int Field::GetColumnCount() const {
	return column_count_;
}

bool Field::IsInside(const Position& position) const {
	return position.GetRow() >= 0 && position.GetRow() < row_count_ &&
		   position.GetColumn() >= 0 && position.GetColumn() < column_count_;
}

const Cell& Field::GetCell(const Position& position) const {
	return cells_[ToCheckedIndex(position)];
}

bool Field::CanStandAt(const Position& position) const {
	if (!IsInside(position)) {
		return false;
	}
	const Cell& cell = GetCell(position);
	return cell.IsPassable() && !cell.IsOccupied();
}

void Field::SetPassable(const Position& position, bool is_passable) {
	GetMutableCell(position).SetPassable(is_passable);
}

void Field::SetMoveCost(const Position& position, int move_cost) {
	GetMutableCell(position).SetMoveCost(move_cost);
}

void Field::AddCellStatus(const Position& position,
						  std::unique_ptr<Status> status) {
	GetMutableCell(position).AddStatus(std::move(status));
}

void Field::RemoveCellStatus(const Position& position, int index) {
	GetMutableCell(position).RemoveStatus(index);
}

bool Field::PlaceFactory(const Position& top_left, int size) {
	std::vector<Position> area = CollectAreaPositions(top_left, size);
	for (const Position& position : area) {
		if (!CanStandAt(position)) {
			return false;
		}
	}
	for (const Position& position : area) {
		GetMutableCell(position).PlaceFactory();
	}
	return true;
}

bool Field::PlaceRobot(const std::shared_ptr<Robot>& robot,
					   const Position& position) {
	if (robot == nullptr) {
		throw std::invalid_argument("Пустой указатель на робота");
	}
	if (robot_positions_.count(robot.get()) > 0) {
		throw std::logic_error("Робот уже стоит на поле");
	}
	if (!CanStandAt(position)) {
		return false;
	}
	GetMutableCell(position).SetOccupant(robot);
	robot_positions_.insert_or_assign(robot.get(), position);
	return true;
}

void Field::MoveRobot(const Robot& robot, const Position& target) {
	Position current = FindRobotPosition(robot);
	if (!CanStandAt(target)) {
		throw std::logic_error("Робот не может встать на эту клетку");
	}
	Cell& current_cell = GetMutableCell(current);
	std::shared_ptr<Robot> moving_robot = current_cell.GetOccupant();
	current_cell.ClearOccupant();
	GetMutableCell(target).SetOccupant(moving_robot);
	robot_positions_.insert_or_assign(&robot, target);
}

void Field::RemoveRobot(const Robot& robot) {
	Position position = FindRobotPosition(robot);
	GetMutableCell(position).ClearOccupant();
	robot_positions_.erase(&robot);
}

std::shared_ptr<Robot> Field::GetRobotAt(const Position& position) const {
	if (!IsInside(position)) {
		return nullptr;
	}
	return GetCell(position).GetOccupant();
}

std::vector<std::shared_ptr<Robot>> Field::GetRobotsAround(
	const Position& center, int radius) const {
	std::vector<std::shared_ptr<Robot>> robots;
	for (int row = center.GetRow() - radius; row <= center.GetRow() + radius;
		 ++row) {
		for (int column = center.GetColumn() - radius;
			 column <= center.GetColumn() + radius; ++column) {
			Position position(row, column);
			std::shared_ptr<Robot> robot = GetRobotAt(position);
			if (robot != nullptr && !(position == center)) {
				robots.push_back(robot);
			}
		}
	}
	return robots;
}

Position Field::FindRobotPosition(const Robot& robot) const {
	auto found = robot_positions_.find(&robot);
	if (found == robot_positions_.end()) {
		throw std::out_of_range("Робота нет на поле");
	}
	return found->second;
}

std::optional<Position> Field::FindFreeCellAround(const Position& top_left,
												  int area_size) const {
	Position corner(top_left.GetRow() - 1, top_left.GetColumn() - 1);
	for (const Position& position : CollectAreaPositions(corner, area_size + 2)) {
		if (CanStandAt(position)) {
			return position;
		}
	}
	return std::nullopt;
}

int Field::ToCheckedIndex(const Position& position) const {
	if (!IsInside(position)) {
		throw std::out_of_range("Клетка вне поля");
	}
	return position.GetRow() * column_count_ + position.GetColumn();
}

Cell& Field::GetMutableCell(const Position& position) {
	return cells_[ToCheckedIndex(position)];
}

std::vector<Position> Field::CollectAreaPositions(const Position& top_left,
												  int size) const {
	std::vector<Position> positions;
	for (int row_offset = 0; row_offset < size; ++row_offset) {
		for (int column_offset = 0; column_offset < size; ++column_offset) {
			positions.push_back(Position(top_left.GetRow() + row_offset,
										 top_left.GetColumn() + column_offset));
		}
	}
	return positions;
}
