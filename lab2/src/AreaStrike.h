#ifndef AREA_STRIKE_H_
#define AREA_STRIKE_H_

#include "LeveledAbility.h"

// Удар вокруг: урон всем роботам в радиусе, на выживших накладывается
// перегрузка. Улучшение увеличивает радиус.
class AreaStrike : public LeveledAbility {
 public:
	AreaStrike();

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
	static constexpr int kEnergyCost = 15;
	static constexpr int kBaseRadius = 1;
	static constexpr int kMaxLevel = 3;

	int GetRadius() const;
};

#endif  // AREA_STRIKE_H_
