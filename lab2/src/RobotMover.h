#ifndef ROBOT_MOVER_H_
#define ROBOT_MOVER_H_

#include "Direction.h"
#include "Field.h"
#include "MoveResult.h"
#include "RandomGenerator.h"
#include "Robot.h"

// Перемещает роботов по полю. Каждый раз, когда робот встаёт на клетку,
// на него накладываются статусы этой клетки.
class RobotMover {
 public:
	RobotMover(Field& field, RandomGenerator& random);

	MoveResult TryMove(Robot& robot, Direction direction);
	// Мгновенное перемещение на свободную клетку (для телепортации)
	void Teleport(Robot& robot, const Position& target);

 private:
	void EnterCell(Robot& robot, const Position& target);
	// Робот получает все статусы клетки, после чего клетка теряет
	// один случайный статус
	void ApplyCellStatuses(Robot& robot, const Position& position);

	Field& field_;
	RandomGenerator& random_;
};

#endif  // ROBOT_MOVER_H_
