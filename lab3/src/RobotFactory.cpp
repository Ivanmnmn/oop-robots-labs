#include "RobotFactory.h"

#include <stdexcept>

RobotFactory::RobotFactory(const Position& top_left, int spawn_interval_turns,
						   const RobotConfig& enemy_config)
	: RobotFactory(top_left, spawn_interval_turns, enemy_config, 1) {}

RobotFactory::RobotFactory(const Position& top_left, int spawn_interval_turns,
						   const RobotConfig& enemy_config, int turns_until_spawn)
	: top_left_(top_left),
	  spawn_interval_turns_(spawn_interval_turns),
	  turns_until_spawn_(turns_until_spawn),
	  enemy_config_(enemy_config) {
	if (spawn_interval_turns <= 0) {
		throw std::invalid_argument("Интервал создания роботов должен быть положительным");
	}
	if (turns_until_spawn < 0 || turns_until_spawn > spawn_interval_turns) {
		throw std::invalid_argument("Некорректный отсчёт до создания робота");
	}
	// Проверяем конфигурацию заранее, чтобы завод не мог создать
	// некорректного робота посреди игры
	Robot check_robot(Team::kEnemy, enemy_config_);
}

const Position& RobotFactory::GetTopLeft() const {
	return top_left_;
}

int RobotFactory::GetSpawnInterval() const {
	return spawn_interval_turns_;
}

int RobotFactory::GetTurnsUntilSpawn() const {
	return turns_until_spawn_;
}

const RobotConfig& RobotFactory::GetEnemyConfig() const {
	return enemy_config_;
}

void RobotFactory::AdvanceTurn() {
	if (turns_until_spawn_ > 0) {
		--turns_until_spawn_;
	}
}

bool RobotFactory::IsReadyToSpawn() const {
	return turns_until_spawn_ == 0;
}

RobotConfig RobotFactory::Spawn() {
	if (!IsReadyToSpawn()) {
		throw std::logic_error("Завод ещё не готов создать робота");
	}
	turns_until_spawn_ = spawn_interval_turns_;
	return enemy_config_;
}
