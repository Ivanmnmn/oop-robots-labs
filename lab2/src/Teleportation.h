#ifndef TELEPORTATION_H_
#define TELEPORTATION_H_

#include "LeveledAbility.h"

// Телепортация на свободную проходимую клетку в радиусе 5 клеток.
// Улучшение снижает стоимость в энергии.
class Teleportation : public LeveledAbility {
 public:
	Teleportation();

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
	static constexpr int kRange = 5;
	static constexpr int kBaseEnergyCost = 15;
	static constexpr int kCostReductionPerLevel = 3;
	// На последнем уровне стоимость 15 - 4 * 3 = 3
	static constexpr int kMaxLevel = 5;
	// С такого расстояния компьютеру выгоднее телепортироваться, чем идти
	static constexpr int kAutoTeleportMinDistance = 3;
};

#endif  // TELEPORTATION_H_
