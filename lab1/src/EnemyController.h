#ifndef ENEMY_CONTROLLER_H_
#define ENEMY_CONTROLLER_H_

#include <vector>

#include "Direction.h"
#include "Field.h"
#include "RandomGenerator.h"
#include "Robot.h"
#include "RobotMover.h"

class EnemyController {
 public:
	EnemyController(RobotMover& mover, Field& field, RandomGenerator& random);

	void TakeTurn(Robot& enemy, const Robot& player);

 private:
	static constexpr int kDirectionCount = 4;
	static constexpr int kMaxFailedAttempts = 8;

	Direction ChooseDirection(const Robot& enemy, const Robot& player);
	Direction GetRandomDirection();
	std::vector<Direction> GetDirectionsTowards(const Position& from,
												const Position& to) const;
	bool IsTeammateInDirection(const Robot& enemy, Direction direction) const;

	RobotMover& mover_;
	Field& field_;
	RandomGenerator& random_;
};

#endif  // ENEMY_CONTROLLER_H_
