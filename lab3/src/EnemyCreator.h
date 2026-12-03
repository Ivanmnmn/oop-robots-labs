#ifndef ENEMY_CREATOR_H_
#define ENEMY_CREATOR_H_

#include <memory>

#include "AbilityFactory.h"
#include "RandomGenerator.h"
#include "Robot.h"
#include "RobotConfig.h"

// Собирает вражеского робота: характеристики плюс случайная способность
// (лечение или телепортация)
class EnemyCreator {
 public:
	std::shared_ptr<Robot> Create(const RobotConfig& config,
								  RandomGenerator& random) const;

 private:
	AbilityFactory ability_factory_;
};

#endif  // ENEMY_CREATOR_H_
