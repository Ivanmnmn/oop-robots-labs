#ifndef LEVELED_ABILITY_H_
#define LEVELED_ABILITY_H_

#include "Ability.h"

// Общая часть всех способностей: уровень улучшения и его предел.
// Что именно растёт с уровнем, решает конкретная способность.
class LeveledAbility : public Ability {
 public:
	int GetLevel() const override;
	bool CanUpgrade() const override;
	void Upgrade() override;

 protected:
	explicit LeveledAbility(int max_level);

	// Сколько улучшений уже сделано (0 на первом уровне)
	int GetUpgradeCount() const;

 private:
	int level_;
	int max_level_;
};

#endif  // LEVELED_ABILITY_H_
