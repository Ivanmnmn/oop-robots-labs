#ifndef PLAYER_INPUT_H_
#define PLAYER_INPUT_H_

#include <istream>
#include <optional>

#include "PlayerCommand.h"
#include "Position.h"

class PlayerInput {
 public:
	explicit PlayerInput(std::istream& input);

	PlayerCommand ReadCommand();
	// Клетка в виде "строка столбец"
	std::optional<Position> ReadPosition();
	std::optional<int> ReadNumber();
	// Ввод закончился (например, закрыт поток)
	bool IsClosed() const;

 private:
	std::istream& input_;
	bool is_closed_;
};

#endif  // PLAYER_INPUT_H_
