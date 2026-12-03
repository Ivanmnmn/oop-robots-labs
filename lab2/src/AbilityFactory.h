#ifndef ABILITY_FACTORY_H_
#define ABILITY_FACTORY_H_

#include <memory>
#include <vector>

#include "Ability.h"
#include "RandomGenerator.h"

// Создаёт способности по типу. Единственное место, где перечислены
// все виды способностей.
class AbilityFactory {
 public:
	std::unique_ptr<Ability> Create(AbilityType type) const;
	std::vector<AbilityType> GetAllTypes() const;
	// Враги получают случайно лечение или телепортацию
	std::unique_ptr<Ability> CreateRandomEnemyAbility(RandomGenerator& random) const;

 private:
	static constexpr int kEnemyHealingChancePercent = 50;
};

#endif  // ABILITY_FACTORY_H_
