#include "RobotMover.h"

#include <memory>

RobotMover::RobotMover(Field& field) : field_(field) {}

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
	// Вход на клетку стоит столько очков хода, какова её сложность.
	// Если очков не хватает, робот остаётся на месте.
	if (!robot.SpendMovementPoints(target_cell.GetMoveCost())) {
		return MoveResult::kNotEnoughMovementPoints;
	}
	field_.MoveRobot(robot, target);
	return MoveResult::kMoved;
}
