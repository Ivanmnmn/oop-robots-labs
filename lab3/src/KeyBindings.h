#ifndef KEY_BINDINGS_H_
#define KEY_BINDINGS_H_

#include <array>
#include <map>
#include <optional>
#include <string>

#include "InputAction.h"

// Какая клавиша за какое действие отвечает
class KeyBindings {
 public:
	static constexpr int kActionCount = static_cast<int>(InputAction::kCount);

	// Управление по умолчанию
	KeyBindings();
	// Бросает std::invalid_argument с причиной, если раскладка некорректна
	explicit KeyBindings(const std::map<InputAction, char>& keys);

	std::optional<InputAction> FindAction(char key) const;
	char GetKey(InputAction action) const;
	// Имя действия в файле управления (например, move_up)
	std::string GetActionName(InputAction action) const;
	std::optional<InputAction> FindActionByName(const std::string& name) const;
	// Подсказка для игрока: какая клавиша что делает
	std::string Describe() const;

 private:
	static constexpr std::array<const char*, kActionCount> kActionNames = {
		"move_up",   "move_down", "move_left", "move_right", "ability_1",
		"ability_2", "ability_3", "ability_4", "use_item",   "switch_view",
		"end_turn",  "save",      "load",      "menu"};
	static constexpr std::array<const char*, kActionCount> kActionDescriptions = {
		"вверх",       "вниз",           "влево",      "вправо",
		"способность 1", "способность 2", "способность 3", "способность 4",
		"предмет (затем номер)", "режим отображения", "конец хода",
		"сохранить",   "загрузить",      "выход в меню"};

	std::map<char, InputAction> actions_by_key_;
	std::array<char, kActionCount> keys_by_action_;
};

#endif  // KEY_BINDINGS_H_
