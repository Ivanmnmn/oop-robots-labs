#ifndef LEVEL_PARAMETERS_H_
#define LEVEL_PARAMETERS_H_

#include "RobotConfig.h"

// Насколько сложным должен быть уровень
struct LevelParameters {
	int row_count;
	int column_count;
	RobotConfig enemy_config;
	int factory_count;
	int factory_spawn_interval;
	int initial_enemy_count;
	// Добавка к шансу появления клеток со статусами, в процентах
	int extra_status_chance_percent;
};

#endif  // LEVEL_PARAMETERS_H_
