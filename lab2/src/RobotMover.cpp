#include "RobotMover.h"

#include <memory>

RobotMover::RobotMover(Field& field, RandomGenerator& random)
	: field_(field), random_(random) {}

MoveResult RobotMover::TryMove(Robot& robot, Direction direction) {
	if (!robot.HasMovementPoints()) {
		return MoveResult::kNotEnoughMovementPoints;
	}
	Position target = field_.FindRobotPosition(robot).MovedTo(direction);
	if (!field_.IsInside(target)) {
		return MoveResult::kBlocked;
	}
	const Cell& target_cell = field_.GetCell(target);
	std::shared_ptr<Robot> other_robot = target_cell.GetOccupant();
	if (other_robot != nullptr) {
		if (!robot.InteractWith(*other_robot)) {
			return MoveResult::kNotEnoughEnergy;
		}
		robot.FinishMovement();
		return MoveResult::kInteracted;
	}
	if (!target_cell.IsPassable()) {
		return MoveResult::kBlocked;
	}
	if (!robot.CanMove()) {
		return MoveResult::kSlowed;
	}
	// Вход на клетку стоит столько очков хода, какова её сложность.
	// Если очков не хватает, робот остаётся на месте.
	if (!robot.SpendMovementPoints(target_cell.GetMoveCost())) {
		return MoveResult::kNotEnoughMovementPoints;
	}
	EnterCell(robot, target);
	return MoveResult::kMoved;
}

void RobotMover::Teleport(Robot& robot, const Position& target) {
	EnterCell(robot, target);
}

void RobotMover::EnterCell(Robot& robot, const Position& target) {
	field_.MoveRobot(robot, target);
	ApplyCellStatuses(robot, target);
}

void RobotMover::ApplyCellStatuses(Robot& robot, const Position& position) {
	const Cell& cell = field_.GetCell(position);
	if (!cell.HasStatuses()) {
		return;
	}
	for (const std::unique_ptr<Status>& status : cell.GetStatuses()) {
		robot.ApplyStatus(status->Clone());
	}
	int status_count = static_cast<int>(cell.GetStatuses().size());
	field_.RemoveCellStatus(position, random_.GetNumber(0, status_count - 1));
}
