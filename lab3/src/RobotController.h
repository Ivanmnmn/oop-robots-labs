#ifndef ROBOT_CONTROLLER_H_
#define ROBOT_CONTROLLER_H_

#include "TurnOutcome.h"

class Robot;

// Интерфейс управления роботом в течение одного хода
class RobotController {
 public:
	virtual ~RobotController() = default;

	virtual TurnOutcome TakeTurn(Robot& robot) = 0;
};

#endif  // ROBOT_CONTROLLER_H_
