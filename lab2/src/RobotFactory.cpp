#include "RobotFactory.h"

#include <stdexcept>

RobotFactory::RobotFactory(const Position& top_left, int spawn_interval_turns,
						   const RobotConfig& enemy_config)
	: top_left_(top_left),
	  spawn_interval_turns_(spawn_interval_turns),
	  turns_until_spawn_(1),
	  enemy_config_(enemy_config) {
	if (spawn_interval_turns <= 0) {
		throw std::invalid_argument("Интервал создания роботов должен быть положительным");
	}
}

const Position& RobotFactory::GetTopLeft() const {
	return top_left_;
}

void RobotFactory::AdvanceTurn() {
	if (turns_until_spawn_ > 0) {
		--turns_until_spawn_;
	}
}

bool RobotFactory::IsReadyToSpawn() const {
	return turns_until_spawn_ == 0;
}

std::shared_ptr<Robot> RobotFactory::SpawnRobot(
	std::unique_ptr<Ability> ability) {
	if (!IsReadyToSpawn()) {
		throw std::logic_error("Завод ещё не готов создать робота");
	}
	std::shared_ptr<Robot> robot =
		std::make_shared<Robot>(Team::kEnemy, enemy_config_);
	robot->GetAbilities().Add(std::move(ability));
	turns_until_spawn_ = spawn_interval_turns_;
	return robot;
}
