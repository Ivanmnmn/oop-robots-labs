#ifndef ABILITY_CASTER_H_
#define ABILITY_CASTER_H_

#include "AbilityResult.h"
#include "Field.h"
#include "Position.h"
#include "Robot.h"
#include "RobotMover.h"

// Общие правила применения способностей для игрока и врагов:
// энергия, проверка цели, перегрузка.
class AbilityCaster {
 public:
	AbilityCaster(Field& field, RobotMover& mover);

	// Для способностей без цели target не используется
	AbilityResult Cast(Robot& user, int slot, const Position& target);

 private:
	Field& field_;
	RobotMover& mover_;
};

#endif  // ABILITY_CASTER_H_
