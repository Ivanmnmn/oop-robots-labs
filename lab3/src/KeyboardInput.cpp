#include "KeyboardInput.h"

#include <limits>

KeyboardInput::KeyboardInput(std::istream& input, const KeyBindings& bindings)
	: input_(input), bindings_(bindings), is_closed_(false) {}

Command KeyboardInput::ReadCommand() {
	Command command;
	char key = 0;
	if (input_ >> key) {
		std::optional<InputAction> action = bindings_.FindAction(key);
		if (action.has_value()) {
			command = ToCommand(*action);
		}
	} else {
		// Ввод закончился: выходим в меню, чтобы программа не зависла
		is_closed_ = true;
		command.kind = CommandKind::kExitToMenu;
	}
	return command;
}

std::optional<Position> KeyboardInput::ReadTarget() {
	std::optional<int> row = ReadNumber();
	std::optional<int> column;
	if (row.has_value()) {
		column = ReadNumber();
	}
	if (!column.has_value()) {
		return std::nullopt;
	}
	return Position(*row, *column);
}

std::optional<int> KeyboardInput::ReadNumber() {
	int number = 0;
	if (input_ >> number) {
		return number;
	}
	if (input_.eof()) {
		is_closed_ = true;
	} else {
		// Не число: пропускаем остаток строки
		input_.clear();
		input_.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
	}
	return std::nullopt;
}

bool KeyboardInput::IsClosed() const {
	return is_closed_;
}

Command KeyboardInput::ToCommand(InputAction action) {
	Command command;
	switch (action) {
		case InputAction::kMoveUp:
		case InputAction::kMoveDown:
		case InputAction::kMoveLeft:
		case InputAction::kMoveRight:
			command.kind = CommandKind::kMove;
			// Действия движения идут в том же порядке, что и Direction
			command.direction = static_cast<Direction>(
				static_cast<int>(action) - static_cast<int>(InputAction::kMoveUp));
			break;
		case InputAction::kAbility1:
		case InputAction::kAbility2:
		case InputAction::kAbility3:
		case InputAction::kAbility4:
			command.kind = CommandKind::kUseAbility;
			command.slot =
				static_cast<int>(action) - static_cast<int>(InputAction::kAbility1);
			break;
		case InputAction::kUseItem: {
			std::optional<int> item_number = ReadNumber();
			if (item_number.has_value()) {
				command.kind = CommandKind::kUseItem;
				command.slot = *item_number - 1;
			}
			break;
		}
		case InputAction::kSwitchView:
			command.kind = CommandKind::kSwitchView;
			break;
		case InputAction::kEndTurn:
			command.kind = CommandKind::kEndTurn;
			break;
		case InputAction::kSave:
			command.kind = CommandKind::kSave;
			break;
		case InputAction::kLoad:
			command.kind = CommandKind::kLoad;
			break;
		case InputAction::kExitToMenu:
			command.kind = CommandKind::kExitToMenu;
			break;
		case InputAction::kCount:
			break;
	}
	return command;
}
