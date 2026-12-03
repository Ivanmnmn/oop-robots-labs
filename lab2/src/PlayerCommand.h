#ifndef PLAYER_COMMAND_H_
#define PLAYER_COMMAND_H_

#include "CommandType.h"
#include "Direction.h"

// Команда игрока вместе с её параметром
struct PlayerCommand {
	CommandType type = CommandType::kUnknown;
	// Для kMove
	Direction direction = Direction::kUp;
	// Для kUseAbility и kUseItem, нумерация с нуля
	int slot = 0;
};

#endif  // PLAYER_COMMAND_H_
