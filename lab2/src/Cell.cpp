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

bool Cell::HasStatuses() const {
	return !statuses_.empty();
}

const std::vector<std::unique_ptr<Status>>& Cell::GetStatuses() const {
	return statuses_;
}

void Cell::SetPassable(bool is_passable) {
	if (!is_passable && IsOccupied()) {
		throw std::logic_error("На клетке стоит робот, она не может стать непроходимой");
	}
	if (is_passable && has_factory_) {
		throw std::logic_error("Клетка завода всегда непроходима");
	}
	if (!is_passable && HasStatuses()) {
		throw std::logic_error("Клетка со статусами должна быть проходимой");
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
	if (IsOccupied() || HasStatuses()) {
		throw std::logic_error("Клетка под завод должна быть пустой");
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

void Cell::AddStatus(std::unique_ptr<Status> status) {
	if (status == nullptr) {
		throw std::invalid_argument("Пустой статус");
	}
	if (!is_passable_) {
		throw std::logic_error("На непроходимую клетку нельзя наложить статус");
	}
	if (static_cast<int>(statuses_.size()) >= kMaxStatuses) {
		throw std::logic_error("На клетке уже максимум статусов");
	}
	statuses_.push_back(std::move(status));
}

void Cell::RemoveStatus(int index) {
	if (index < 0 || index >= static_cast<int>(statuses_.size())) {
		throw std::out_of_range("На клетке нет статуса с таким номером");
	}
	statuses_.erase(statuses_.begin() + index);
}
