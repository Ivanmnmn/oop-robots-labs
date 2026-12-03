#ifndef ROBOT_FACTORY_H_
#define ROBOT_FACTORY_H_

#include <memory>

#include "Ability.h"
#include "Position.h"
#include "Robot.h"
#include "RobotConfig.h"

class RobotFactory {
 public:
	static constexpr int kSize = 2;

	RobotFactory(const Position& top_left, int spawn_interval_turns,
				 const RobotConfig& enemy_config);

	const Position& GetTopLeft() const;
	void AdvanceTurn();
	bool IsReadyToSpawn() const;
	// Создаёт врага с переданной способностью
	std::shared_ptr<Robot> SpawnRobot(std::unique_ptr<Ability> ability);

 private:
	Position top_left_;
	int spawn_interval_turns_;
	int turns_until_spawn_;
	RobotConfig enemy_config_;
};

#endif  // ROBOT_FACTORY_H_
