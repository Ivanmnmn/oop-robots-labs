#ifndef ABILITY_CONTEXT_H_
#define ABILITY_CONTEXT_H_

#include "Field.h"
#include "Position.h"
#include "Robot.h"
#include "RobotMover.h"

// Всё, что нужно способности для применения: кто применяет, на каком поле
// и через что перемещать роботов.
class AbilityContext {
 public:
	AbilityContext(Robot& user, Field& field, RobotMover& mover);

	Robot& GetUser() const;
	Field& GetField() const;
	RobotMover& GetMover() const;
	Position GetUserPosition() const;
	// Клетка на поле и не дальше range клеток от использующего
	bool IsInRange(const Position& target, int range) const;

 private:
	Robot& user_;
	Field& field_;
	RobotMover& mover_;
};

#endif  // ABILITY_CONTEXT_H_
