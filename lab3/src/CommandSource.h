#ifndef COMMAND_SOURCE_H_
#define COMMAND_SOURCE_H_

#include <optional>

#include "Command.h"
#include "Position.h"

// Откуда игра получает команды
class CommandSource {
 public:
	virtual ~CommandSource() = default;

	virtual Command ReadCommand() = 0;
	// Клетка-цель способности
	virtual std::optional<Position> ReadTarget() = 0;
	// Номер варианта (как ввёл пользователь, с единицы)
	virtual std::optional<int> ReadNumber() = 0;
	// Ввод закончился (например, закрыт поток)
	virtual bool IsClosed() const = 0;
};

#endif  // COMMAND_SOURCE_H_
