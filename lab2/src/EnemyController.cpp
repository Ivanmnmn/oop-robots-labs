#include "EnemyController.h"

#include <memory>

EnemyController::EnemyController(RobotMover& mover, AbilityCaster& caster,
								 Field& field, RandomGenerator& random)
	: mover_(mover), caster_(caster), field_(field), random_(random) {}

void EnemyController::TakeTurn(Robot& enemy, const Robot& player) {
	UseAbilities(enemy, player);
	MoveTowardsPlayer(enemy, player);
}

void EnemyController::UseAbilities(Robot& enemy, const Robot& player) {
	for (int slot = 0; slot < enemy.GetAbilities().GetCount(); ++slot) {
		switch (enemy.GetAbilities().Get(slot).GetType()) {
			case AbilityType::kHealing:
				HealIfWounded(enemy, slot);
				break;
			case AbilityType::kTeleportation:
				TeleportToPlayer(enemy, player, slot);
				break;
			default:
				// Остальные способности врагам не выдаются
				break;
		}
	}
}

void EnemyController::HealIfWounded(Robot& enemy, int slot) {
	Position enemy_position = field_.FindRobotPosition(enemy);
	// Способность можно применять сколько угодно раз, пока хватает энергии
	while (enemy.GetHealth() * kPercentBase <
		   enemy.GetMaxHealth() * kHealThresholdPercent) {
		if (caster_.Cast(enemy, slot, enemy_position) != AbilityResult::kUsed) {
			return;
		}
	}
}

void EnemyController::TeleportToPlayer(Robot& enemy, const Robot& player,
									   int slot) {
	if (!CanSeePlayer(enemy, player)) {
		return;
	}
	Position player_position = field_.FindRobotPosition(player);
	if (field_.FindRobotPosition(enemy).GetChebyshevDistanceTo(player_position) <
		kTeleportMinDistance) {
		return;
	}
	for (const Position& target : player_position.GetNeighbors()) {
		// Неподходящую клетку пропускаем, при любом другом исходе - стоп
		if (caster_.Cast(enemy, slot, target) != AbilityResult::kInvalidTarget) {
			return;
		}
	}
}

void EnemyController::MoveTowardsPlayer(Robot& enemy, const Robot& player) {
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
		} else if (result == MoveResult::kNotEnoughEnergy ||
				   result == MoveResult::kSlowed) {
			return;
		}
	}
}

bool EnemyController::CanSeePlayer(const Robot& enemy,
								   const Robot& player) const {
	return field_.FindRobotPosition(enemy).GetChebyshevDistanceTo(
			   field_.FindRobotPosition(player)) <= enemy.GetVisionRadius();
}

Direction EnemyController::ChooseDirection(const Robot& enemy,
										   const Robot& player) {
	if (!CanSeePlayer(enemy, player)) {
		return GetRandomDirection();
	}
	std::vector<Direction> directions = GetDirectionsTowards(
		field_.FindRobotPosition(enemy), field_.FindRobotPosition(player));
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

bool EnemyController::IsTeammateInDirection(const Robot& enemy,
											Direction direction) const {
	Position target = field_.FindRobotPosition(enemy).MovedTo(direction);
	std::shared_ptr<Robot> other_robot = field_.GetRobotAt(target);
	return other_robot != nullptr && !enemy.IsEnemyOf(*other_robot);
}
