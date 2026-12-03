#ifndef ROBOT_MOVER_H_
#define ROBOT_MOVER_H_

#include "Direction.h"
#include "Field.h"
#include "MoveResult.h"
#include "Robot.h"

class RobotMover {
 public:
	explicit RobotMover(Field& field);

	MoveResult TryMove(Robot& robot, Direction direction);

 private:
	Field& field_;
};

#endif  // ROBOT_MOVER_H_
