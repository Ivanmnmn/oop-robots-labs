#include "PlayerInput.h"

PlayerInput::PlayerInput(std::istream& input)
	: input_(input), chosen_direction_(Direction::kUp) {}

PlayerCommand PlayerInput::ReadCommand() {
	char symbol;
	if (!(input_ >> symbol)) {
		return PlayerCommand::kQuit;
	}
	switch (symbol) {
		case 'w':
			chosen_direction_ = Direction::kUp;
			return PlayerCommand::kMove;
		case 's':
			chosen_direction_ = Direction::kDown;
			return PlayerCommand::kMove;
		case 'a':
			chosen_direction_ = Direction::kLeft;
			return PlayerCommand::kMove;
		case 'd':
			chosen_direction_ = Direction::kRight;
			return PlayerCommand::kMove;
		case 'e':
			return PlayerCommand::kEndTurn;
		case 'q':
			return PlayerCommand::kQuit;
		default:
			return PlayerCommand::kUnknown;
	}
}

Direction PlayerInput::GetChosenDirection() const {
	return chosen_direction_;
}
