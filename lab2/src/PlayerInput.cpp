#include "PlayerInput.h"

#include <limits>

PlayerInput::PlayerInput(std::istream& input) : input_(input), is_closed_(false) {}

PlayerCommand PlayerInput::ReadCommand() {
	PlayerCommand command;
	char symbol;
	if (!(input_ >> symbol)) {
		is_closed_ = true;
		command.type = CommandType::kQuit;
		return command;
	}
	if (symbol >= '1' && symbol <= '9') {
		command.type = CommandType::kUseAbility;
		command.slot = symbol - '1';
		return command;
	}
	switch (symbol) {
		case 'w':
			command.type = CommandType::kMove;
			command.direction = Direction::kUp;
			break;
		case 's':
			command.type = CommandType::kMove;
			command.direction = Direction::kDown;
			break;
		case 'a':
			command.type = CommandType::kMove;
			command.direction = Direction::kLeft;
			break;
		case 'd':
			command.type = CommandType::kMove;
			command.direction = Direction::kRight;
			break;
		case 'u': {
			std::optional<int> item_number = ReadNumber();
			if (item_number.has_value()) {
				command.type = CommandType::kUseItem;
				command.slot = item_number.value() - 1;
			}
			break;
		}
		case 'v':
			command.type = CommandType::kSwitchView;
			break;
		case 'e':
			command.type = CommandType::kEndTurn;
			break;
		case 'q':
			command.type = CommandType::kQuit;
			break;
		default:
			break;
	}
	return command;
}

std::optional<Position> PlayerInput::ReadPosition() {
	std::optional<int> row = ReadNumber();
	if (!row.has_value()) {
		return std::nullopt;
	}
	std::optional<int> column = ReadNumber();
	if (!column.has_value()) {
		return std::nullopt;
	}
	return Position(row.value(), column.value());
}

std::optional<int> PlayerInput::ReadNumber() {
	int number;
	if (input_ >> number) {
		return number;
	}
	if (input_.eof()) {
		is_closed_ = true;
		return std::nullopt;
	}
	// Не число: пропускаем остаток строки
	input_.clear();
	input_.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
	return std::nullopt;
}

bool PlayerInput::IsClosed() const {
	return is_closed_;
}
