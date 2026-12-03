#ifndef ABILITY_H_
#define ABILITY_H_

#include <optional>
#include <string>

#include "AbilityType.h"
#include "Position.h"

class AbilityContext;

// Интерфейс способности робота. Ничего не хранит, содержит только
// публичные чисто виртуальные методы.
class Ability {
 public:
	virtual ~Ability() = default;

	virtual AbilityType GetType() const = 0;
	// Название для игрока: каждая способность знает своё имя сама,
	// поэтому отображению не нужен switch по типу
	virtual std::string GetName() const = 0;
	virtual int GetEnergyCost() const = 0;
	virtual int GetLevel() const = 0;
	// Нужно ли выбирать клетку-цель (для дальнего удара и телепортации)
	virtual bool NeedsTarget() const = 0;
	// Проверка без побочных эффектов: можно ли применить к этой цели
	virtual bool CanApply(const AbilityContext& context,
						  const Position& target) const = 0;
	// Применение к цели, для которой CanApply вернул true
	virtual void Apply(const AbilityContext& context,
					   const Position& target) const = 0;
	// Цель, которую выбрал бы робот под управлением компьютера, если его
	// интересует клетка goal (обычно - клетка противника)
	virtual std::optional<Position> FindAutoTarget(const AbilityContext& context,
												   const Position& goal) const = 0;
	virtual bool CanUpgrade() const = 0;
	virtual void Upgrade() = 0;
};

#endif  // ABILITY_H_
