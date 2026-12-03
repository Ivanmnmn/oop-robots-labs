#include "EnemyController.h"

#include "AbilityContext.h"

EnemyController::EnemyController(RobotMover& mover, AbilityCaster& caster,
								 Field& field, RandomGenerator& random,
								 GameEventListener& events)
	: mover_(mover),
	  caster_(caster),
	  field_(field),
	  random_(random),
	  events_(events) {}

TurnOutcome EnemyController::TakeTurn(Robot& robot) {
	std::shared_ptr<Robot> opponent = FindVisibleOpponent(robot);
	std::optional<Position> goal;
	if (opponent != nullptr) {
		goal = opponent->GetPosition();
	}
	// Если противника не видно, способности получают в качестве цели
	// собственную клетку робота (например, лечение всё равно имеет смысл)
	UseAbilities(robot, goal.value_or(robot.GetPosition()));
	MoveTowards(robot, goal);
	return TurnOutcome::kFinished;
}

void EnemyController::UseAbilities(Robot& robot, const Position& goal) {
	AbilityContext context(robot, field_, mover_);
	for (int slot = 0; slot < robot.GetAbilities().GetCount(); ++slot) {
		const Ability& ability = robot.GetAbilities().Get(slot);
		// Способность можно применять сколько угодно раз, пока хватает энергии
		bool keep_casting = true;
		while (keep_casting) {
			std::optional<Position> target = ability.FindAutoTarget(context, goal);
			keep_casting = false;
			if (target.has_value()) {
				std::string description =
					messages_.DescribeAbility(robot, robot.GetPosition(),
											  ability.GetName(), *target,
											  AbilityResult::kUsed);
				keep_casting =
					caster_.Cast(robot, slot, *target) == AbilityResult::kUsed;
				if (keep_casting) {
					events_.OnEvent(GameEvent(EventCategory::kGameInfo, description));
				}
			}
		}
	}
}

void EnemyController::MoveTowards(Robot& robot,
								  const std::optional<Position>& goal) {
	int failed_attempts = 0;
	bool can_keep_moving = true;
	while (can_keep_moving && robot.HasMovementPoints() &&
		   failed_attempts < kMaxFailedAttempts) {
		Direction direction = ChooseDirection(robot, goal);
		if (IsTeammateInDirection(robot, direction)) {
			++failed_attempts;
		} else {
			Position from = robot.GetPosition();
			MoveResult result = mover_.TryMove(robot, direction);
			if (!messages_.IsMoveError(result)) {
				events_.OnEvent(GameEvent(EventCategory::kGameInfo,
										  messages_.DescribeMove(robot, from, result)));
			}
			if (result == MoveResult::kBlocked ||
				result == MoveResult::kNotEnoughMovementPoints) {
				++failed_attempts;
			}
			can_keep_moving = result != MoveResult::kNotEnoughEnergy &&
							  result != MoveResult::kSlowed;
		}
	}
}

std::shared_ptr<Robot> EnemyController::FindVisibleOpponent(
	const Robot& robot) const {
	std::shared_ptr<Robot> nearest;
	int nearest_distance = 0;
	for (const std::shared_ptr<Robot>& other :
		 field_.GetRobotsAround(robot.GetPosition(), robot.GetVisionRadius())) {
		int distance =
			robot.GetPosition().GetChebyshevDistanceTo(other->GetPosition());
		if (robot.IsEnemyOf(*other) &&
			(nearest == nullptr || distance < nearest_distance)) {
			nearest = other;
			nearest_distance = distance;
		}
	}
	return nearest;
}

Direction EnemyController::ChooseDirection(const Robot& robot,
										   const std::optional<Position>& goal) {
	if (!goal.has_value()) {
		return GetRandomDirection();
	}
	std::vector<Direction> directions =
		GetDirectionsTowards(robot.GetPosition(), *goal);
	int index = random_.GetNumber(0, static_cast<int>(directions.size()) - 1);
	return directions[static_cast<std::size_t>(index)];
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

bool EnemyController::IsTeammateInDirection(const Robot& robot,
											Direction direction) const {
	Position target = robot.GetPosition().MovedTo(direction);
	std::shared_ptr<Robot> other_robot = field_.GetRobotAt(target);
	return other_robot != nullptr && !robot.IsEnemyOf(*other_robot);
}
