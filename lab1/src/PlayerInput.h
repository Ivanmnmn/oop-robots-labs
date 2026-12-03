#ifndef PLAYER_INPUT_H_
#define PLAYER_INPUT_H_

#include <istream>

#include "Direction.h"
#include "PlayerCommand.h"

class PlayerInput {
 public:
	explicit PlayerInput(std::istream& input);

	PlayerCommand ReadCommand();
	// Имеет смысл только после команды kMove
	Direction GetChosenDirection() const;

 private:
	std::istream& input_;
	Direction chosen_direction_;
};

#endif  // PLAYER_INPUT_H_
