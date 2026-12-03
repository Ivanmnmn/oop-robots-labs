#ifndef COMMAND_H_
#define COMMAND_H_

#include "CommandKind.h"
#include "Direction.h"

// Команда игрока вместе с её параметром
struct Command {
	CommandKind kind = CommandKind::kUnknown;
	// Для kMove
	Direction direction = Direction::kUp;
	// Для kUseAbility и kUseItem, нумерация с нуля
	int slot = 0;
};

#endif  // COMMAND_H_
