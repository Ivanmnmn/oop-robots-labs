#include "Position.h"

#include <algorithm>
#include <cstdlib>
#include <stdexcept>

Position::Position() : row_(0), column_(0) {}

Position::Position(int row, int column) : row_(row), column_(column) {}

int Position::GetRow() const {
	return row_;
}

int Position::GetColumn() const {
	return column_;
}

Position Position::MovedTo(Direction direction) const {
	switch (direction) {
		case Direction::kUp:
			return Position(row_ - 1, column_);
		case Direction::kDown:
			return Position(row_ + 1, column_);
		case Direction::kLeft:
			return Position(row_, column_ - 1);
		case Direction::kRight:
			return Position(row_, column_ + 1);
	}
	throw std::invalid_argument("Неизвестное направление");
}

std::vector<Position> Position::GetNeighbors() const {
	return {MovedTo(Direction::kUp), MovedTo(Direction::kDown),
			MovedTo(Direction::kLeft), MovedTo(Direction::kRight)};
}

int Position::GetChebyshevDistanceTo(const Position& other) const {
	return std::max(std::abs(row_ - other.row_),
					std::abs(column_ - other.column_));
}

bool Position::operator==(const Position& other) const {
	return row_ == other.row_ && column_ == other.column_;
}
