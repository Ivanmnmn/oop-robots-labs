#include "AbilityFactory.h"

#include <stdexcept>

#include "AreaStrike.h"
#include "Healing.h"
#include "RangedStrike.h"
#include "Teleportation.h"

std::unique_ptr<Ability> AbilityFactory::Create(AbilityType type) const {
	switch (type) {
		case AbilityType::kAreaStrike:
			return std::make_unique<AreaStrike>();
		case AbilityType::kRangedStrike:
			return std::make_unique<RangedStrike>();
		case AbilityType::kHealing:
			return std::make_unique<Healing>();
		case AbilityType::kTeleportation:
			return std::make_unique<Teleportation>();
	}
	throw std::invalid_argument("Неизвестный тип способности");
}

std::vector<AbilityType> AbilityFactory::GetAllTypes() const {
	return {AbilityType::kAreaStrike, AbilityType::kRangedStrike,
			AbilityType::kHealing, AbilityType::kTeleportation};
}

std::unique_ptr<Ability> AbilityFactory::CreateRandomEnemyAbility(
	RandomGenerator& random) const {
	return Create(random.Roll(kEnemyHealingChancePercent)
					  ? AbilityType::kHealing
					  : AbilityType::kTeleportation);
}
