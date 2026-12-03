#ifndef HEALING_H_
#define HEALING_H_

#include "LeveledAbility.h"

// Лечение: восстанавливает здоровье использующему. То, что не поместилось
// в максимальное здоровье, превращается в щит. Улучшение увеличивает лечение.
class Healing : public LeveledAbility {
 public:
	Healing();

	AbilityType GetType() const override;
	int GetEnergyCost() const override;
	bool NeedsTarget() const override;
	bool CanApply(const AbilityContext& context,
				  const Position& target) const override;
	void Apply(const AbilityContext& context,
			   const Position& target) const override;

 private:
	static constexpr int kEnergyCost = 10;
	static constexpr int kBaseHealAmount = 20;
	static constexpr int kHealPerLevel = 10;
	static constexpr int kMaxLevel = 5;

	int GetHealAmount() const;
};

#endif  // HEALING_H_
