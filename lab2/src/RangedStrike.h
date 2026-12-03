#ifndef RANGED_STRIKE_H_
#define RANGED_STRIKE_H_

#include "LeveledAbility.h"

// Дальний удар: урон одному выбранному роботу в радиусе 3 клеток и горение.
// Улучшение увеличивает урон.
class RangedStrike : public LeveledAbility {
 public:
	RangedStrike();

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
	static constexpr int kEnergyCost = 12;
	static constexpr int kRange = 3;
	static constexpr int kBaseDamage = 12;
	static constexpr int kDamagePerLevel = 6;
	static constexpr int kBurningTurns = 3;
	static constexpr int kMaxLevel = 5;

	int GetDamage() const;
};

#endif  // RANGED_STRIKE_H_
