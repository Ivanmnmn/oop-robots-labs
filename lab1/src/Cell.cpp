#include "Cell.h"

#include <stdexcept>

Cell::Cell()
	: is_passable_(true),
	  move_cost_(1),
	  has_factory_(false),
	  occupant_() {}

bool Cell::IsPassable() const {
	return is_passable_;
}

int Cell::GetMoveCost() const {
	return move_cost_;
}

bool Cell::HasFactory() const {
	return has_factory_;
}

bool Cell::IsOccupied() const {
	return !occupant_.expired();
}

std::shared_ptr<Robot> Cell::GetOccupant() const {
	return occupant_.lock();
}

void Cell::SetPassable(bool is_passable) {
	if (!is_passable && IsOccupied()) {
		throw std::logic_error("На клетке стоит робот, она не может стать непроходимой");
	}
	if (is_passable && has_factory_) {
		throw std::logic_error("Клетка завода всегда непроходима");
	}
	is_passable_ = is_passable;
}

void Cell::SetMoveCost(int move_cost) {
	if (move_cost < 1 || move_cost > kMaxMoveCost) {
		throw std::invalid_argument("Сложность клетки вне допустимого диапазона");
	}
	move_cost_ = move_cost;
}

void Cell::PlaceFactory() {
	if (IsOccupied()) {
		throw std::logic_error("Нельзя построить завод под роботом");
	}
	has_factory_ = true;
	is_passable_ = false;
}

void Cell::SetOccupant(const std::shared_ptr<Robot>& robot) {
	if (robot == nullptr) {
		throw std::invalid_argument("Пустой указатель на робота");
	}
	if (!is_passable_ || IsOccupied()) {
		throw std::logic_error("Клетка недоступна для робота");
	}
	occupant_ = robot;
}

void Cell::ClearOccupant() {
	occupant_.reset();
}
