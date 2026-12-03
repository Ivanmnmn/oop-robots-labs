#ifndef HEALING_H_
#define HEALING_H_

#include "LeveledAbility.h"

// Лечение: восстанавливает здоровье использующему. То, что не поместилось
// в максимальное здоровье, превращается в щит. Улучшение увеличивает лечение.
class Healing : public LeveledAbility {
 public:
	Healing();

	AbilityType GetType() const override;
	std::string GetName() const override;
	int GetEnergyCost() const override;
	bool NeedsTarget() const override;
	bool CanApply(const AbilityContext& context,
				  const Position& target) const override;
	void Apply(const AbilityContext& context,
			   const Position& target) const override;
	std::optional<Position> FindAutoTarget(const AbilityContext& context,
										   const Position& goal) const override;

 private:
	static constexpr int kEnergyCost = 10;
	static constexpr int kBaseHealAmount = 20;
	static constexpr int kHealPerLevel = 10;
	static constexpr int kMaxLevel = 5;
	// Компьютер лечится, когда здоровья меньше этой доли от максимума
	static constexpr int kAutoHealThresholdPercent = 50;
	static constexpr int kPercentBase = 100;

	int GetHealAmount() const;
};

#endif  // HEALING_H_
