#include "EnemyController.h"

#include <memory>

EnemyController::EnemyController(RobotMover& mover, Field& field,
								 RandomGenerator& random)
	: mover_(mover), field_(field), random_(random) {}

void EnemyController::TakeTurn(Robot& enemy, const Robot& player) {
	int failed_attempts = 0;
	while (enemy.HasMovementPoints() && failed_attempts < kMaxFailedAttempts) {
		Direction direction = ChooseDirection(enemy, player);
		if (IsTeammateInDirection(enemy, direction)) {
			++failed_attempts;
			continue;
		}
		MoveResult result = mover_.TryMove(enemy, direction);
		if (result == MoveResult::kBlocked ||
			result == MoveResult::kNotEnoughMovementPoints) {
			++failed_attempts;
		} else if (result == MoveResult::kNotEnoughEnergy) {
			return;
		}
	}
}

Direction EnemyController::ChooseDirection(const Robot& enemy,
										   const Robot& player) {
	Position enemy_position = field_.FindRobotPosition(enemy);
	Position player_position = field_.FindRobotPosition(player);
	if (enemy_position.GetChebyshevDistanceTo(player_position) >
		enemy.GetVisionRadius()) {
		return GetRandomDirection();
	}
	std::vector<Direction> directions =
		GetDirectionsTowards(enemy_position, player_position);
	int index = random_.GetNumber(0, static_cast<int>(directions.size()) - 1);
	return directions[index];
}

Direction EnemyController::GetRandomDirection() {
	return static_cast<Direction>(random_.GetNumber(0, kDirectionCount - 1));
}

std::vector<Direction> EnemyController::GetDirectionsTowards(
	const Position& from, const Position& to) const {
	int row_difference = to.GetRow() - from.GetRow();
	int column_difference = to.GetColumn() - from.GetColumn();
	std::vector<Direction> directions;
	if (row_difference != 0) {
		directions.push_back(row_difference > 0 ? Direction::kDown
												: Direction::kUp);
	}
	if (column_difference != 0) {
		directions.push_back(column_difference > 0 ? Direction::kRight
												   : Direction::kLeft);
	}
	return directions;
}

bool EnemyController::IsTeammateInDirection(const Robot& enemy,
											Direction direction) const {
	Position target = field_.FindRobotPosition(enemy).MovedTo(direction);
	std::shared_ptr<Robot> other_robot = field_.GetRobotAt(target);
	return other_robot != nullptr && !enemy.IsEnemyOf(*other_robot);
}
