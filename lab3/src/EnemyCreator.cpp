#include "EnemyCreator.h"

std::shared_ptr<Robot> EnemyCreator::Create(const RobotConfig& config,
											RandomGenerator& random) const {
	std::shared_ptr<Robot> enemy = std::make_shared<Robot>(Team::kEnemy, config);
	enemy->GetAbilities().Add(ability_factory_.CreateRandomEnemyAbility(random));
	return enemy;
}
