#include "KeyBindings.h"

#include <cctype>
#include <stdexcept>

KeyBindings::KeyBindings()
	: KeyBindings(std::map<InputAction, char>{
		  {InputAction::kMoveUp, 'w'},     {InputAction::kMoveDown, 's'},
		  {InputAction::kMoveLeft, 'a'},   {InputAction::kMoveRight, 'd'},
		  {InputAction::kAbility1, '1'},   {InputAction::kAbility2, '2'},
		  {InputAction::kAbility3, '3'},   {InputAction::kAbility4, '4'},
		  {InputAction::kUseItem, 'u'},    {InputAction::kSwitchView, 'v'},
		  {InputAction::kEndTurn, 'e'},    {InputAction::kSave, 'k'},
		  {InputAction::kLoad, 'l'},       {InputAction::kExitToMenu, 'q'}}) {}

KeyBindings::KeyBindings(const std::map<InputAction, char>& keys)
	: keys_by_action_() {
	for (int index = 0; index < kActionCount; ++index) {
		InputAction action = static_cast<InputAction>(index);
		auto found = keys.find(action);
		if (found == keys.end()) {
			throw std::invalid_argument("Не назначена клавиша для действия " +
										GetActionName(action));
		}
		char key = found->second;
		if (!std::isgraph(static_cast<unsigned char>(key))) {
			throw std::invalid_argument("Недопустимая клавиша для действия " +
										GetActionName(action));
		}
		if (actions_by_key_.count(key) > 0) {
			throw std::invalid_argument(std::string("Клавиша ") + key +
										" назначена на несколько действий");
		}
		actions_by_key_[key] = action;
		keys_by_action_[static_cast<std::size_t>(index)] = key;
	}
	if (static_cast<int>(keys.size()) != kActionCount) {
		throw std::invalid_argument("В раскладке есть лишние действия");
	}
}

std::optional<InputAction> KeyBindings::FindAction(char key) const {
	auto found = actions_by_key_.find(key);
	if (found == actions_by_key_.end()) {
		return std::nullopt;
	}
	return found->second;
}

char KeyBindings::GetKey(InputAction action) const {
	return keys_by_action_.at(static_cast<std::size_t>(action));
}

std::string KeyBindings::GetActionName(InputAction action) const {
	return kActionNames.at(static_cast<std::size_t>(action));
}

std::optional<InputAction> KeyBindings::FindActionByName(
	const std::string& name) const {
	std::optional<InputAction> result;
	for (int index = 0; index < kActionCount; ++index) {
		if (name == kActionNames[static_cast<std::size_t>(index)]) {
			result = static_cast<InputAction>(index);
		}
	}
	return result;
}

std::string KeyBindings::Describe() const {
	std::string description;
	for (int index = 0; index < kActionCount; ++index) {
		if (!description.empty()) {
			description += ", ";
		}
		description += std::string(1, keys_by_action_[static_cast<std::size_t>(index)]) +
					   " - " + kActionDescriptions[static_cast<std::size_t>(index)];
	}
	return description;
}
