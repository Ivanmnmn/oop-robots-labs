#ifndef ROBOT_FACTORY_H_
#define ROBOT_FACTORY_H_

#include "Position.h"
#include "Robot.h"
#include "RobotConfig.h"

class RobotFactory {
 public:
	static constexpr int kSize = 2;

	RobotFactory(const Position& top_left, int spawn_interval_turns,
				 const RobotConfig& enemy_config);
	// Восстановление сохранённого завода вместе с отсчётом до следующего робота
	RobotFactory(const Position& top_left, int spawn_interval_turns,
				 const RobotConfig& enemy_config, int turns_until_spawn);

	const Position& GetTopLeft() const;
	int GetSpawnInterval() const;
	int GetTurnsUntilSpawn() const;
	const RobotConfig& GetEnemyConfig() const;
	void AdvanceTurn();
	bool IsReadyToSpawn() const;
	// Запускает отсчёт заново и возвращает характеристики нового врага
	RobotConfig Spawn();

 private:
	Position top_left_;
	int spawn_interval_turns_;
	int turns_until_spawn_;
	RobotConfig enemy_config_;
};

#endif  // ROBOT_FACTORY_H_
