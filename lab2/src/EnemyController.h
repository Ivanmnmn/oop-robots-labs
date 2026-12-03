#ifndef ENEMY_CONTROLLER_H_
#define ENEMY_CONTROLLER_H_

#include <vector>

#include "AbilityCaster.h"
#include "Direction.h"
#include "Field.h"
#include "RandomGenerator.h"
#include "Robot.h"
#include "RobotMover.h"

class EnemyController {
 public:
	EnemyController(RobotMover& mover, AbilityCaster& caster, Field& field,
					RandomGenerator& random);

	void TakeTurn(Robot& enemy, const Robot& player);

 private:
	static constexpr int kDirectionCount = 4;
	static constexpr int kMaxFailedAttempts = 8;
	// Враг лечится, когда здоровья меньше этой доли от максимума
	static constexpr int kHealThresholdPercent = 50;
	static constexpr int kPercentBase = 100;
	// С этого расстояния враг телепортируется к игроку, а не идёт пешком
	static constexpr int kTeleportMinDistance = 3;

	void UseAbilities(Robot& enemy, const Robot& player);
	void HealIfWounded(Robot& enemy, int slot);
	void TeleportToPlayer(Robot& enemy, const Robot& player, int slot);
	void MoveTowardsPlayer(Robot& enemy, const Robot& player);

	bool CanSeePlayer(const Robot& enemy, const Robot& player) const;
	Direction ChooseDirection(const Robot& enemy, const Robot& player);
	Direction GetRandomDirection();
	std::vector<Direction> GetDirectionsTowards(const Position& from,
												const Position& to) const;
	bool IsTeammateInDirection(const Robot& enemy, Direction direction) const;

	RobotMover& mover_;
	AbilityCaster& caster_;
	Field& field_;
	RandomGenerator& random_;
};

#endif  // ENEMY_CONTROLLER_H_
