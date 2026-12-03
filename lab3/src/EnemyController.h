#ifndef ENEMY_CONTROLLER_H_
#define ENEMY_CONTROLLER_H_

#include <memory>
#include <optional>
#include <vector>

#include "AbilityCaster.h"
#include "Direction.h"
#include "Field.h"
#include "GameEventListener.h"
#include "GameMessages.h"
#include "Position.h"
#include "RandomGenerator.h"
#include "Robot.h"
#include "RobotController.h"
#include "RobotMover.h"

// Управление роботом компьютером: применить способности, затем идти
// к ближайшему видимому противнику (или бродить, если никого не видно).
class EnemyController : public RobotController {
 public:
	EnemyController(RobotMover& mover, AbilityCaster& caster, Field& field,
					RandomGenerator& random, GameEventListener& events);

	TurnOutcome TakeTurn(Robot& robot) override;

 private:
	static constexpr int kDirectionCount = 4;
	static constexpr int kMaxFailedAttempts = 8;

	// Каждую способность применяет, пока она сама предлагает цель и применение
	// удаётся
	void UseAbilities(Robot& robot, const Position& goal);
	void MoveTowards(Robot& robot, const std::optional<Position>& goal);

	// Ближайший противник в радиусе обзора
	std::shared_ptr<Robot> FindVisibleOpponent(const Robot& robot) const;
	Direction ChooseDirection(const Robot& robot,
							  const std::optional<Position>& goal);
	Direction GetRandomDirection();
	std::vector<Direction> GetDirectionsTowards(const Position& from,
												const Position& to) const;
	bool IsTeammateInDirection(const Robot& robot, Direction direction) const;

	RobotMover& mover_;
	AbilityCaster& caster_;
	Field& field_;
	RandomGenerator& random_;
	GameEventListener& events_;
	GameMessages messages_;
};

#endif  // ENEMY_CONTROLLER_H_
