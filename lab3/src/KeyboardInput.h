#ifndef KEYBOARD_INPUT_H_
#define KEYBOARD_INPUT_H_

#include <istream>
#include <optional>

#include "CommandSource.h"
#include "KeyBindings.h"

// Ввод с клавиатуры: читает нажатую клавишу и по раскладке превращает её в
// игровую команду
class KeyboardInput : public CommandSource {
 public:
	KeyboardInput(std::istream& input, const KeyBindings& bindings);

	Command ReadCommand() override;
	std::optional<Position> ReadTarget() override;
	std::optional<int> ReadNumber() override;
	bool IsClosed() const override;

 private:
	Command ToCommand(InputAction action);

	std::istream& input_;
	KeyBindings bindings_;
	bool is_closed_;
};

#endif  // KEYBOARD_INPUT_H_
