#ifndef CHOICE_DIALOG_H_
#define CHOICE_DIALOG_H_

#include <optional>
#include <string>
#include <vector>

#include "CommandSource.h"
#include "GameObserver.h"

// Выбор одного варианта из списка: показать варианты через наблюдателя,
// получить номер из источника команд, при ошибке спросить снова.
class ChoiceDialog {
 public:
	ChoiceDialog(CommandSource& input, GameObserver& observer);

	// Номер варианта с нуля; пусто, если ввод закончился
	std::optional<int> Ask(const std::string& title,
						   const std::vector<std::string>& options);

 private:
	CommandSource& input_;
	GameObserver& observer_;
};

#endif  // CHOICE_DIALOG_H_
