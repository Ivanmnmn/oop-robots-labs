#include "KeyBindingsFile.h"

#include <fstream>
#include <sstream>
#include <stdexcept>

KeyBindingsFile::KeyBindingsFile(const std::string& path) {
	try {
		bindings_ = KeyBindings(ReadKeys(path));
	} catch (const std::exception& error) {
		warning_ = std::string("Файл управления ") + path + " некорректен (" +
				   error.what() + "), установлено управление по умолчанию";
	}
}

const KeyBindings& KeyBindingsFile::GetBindings() const {
	return bindings_;
}

bool KeyBindingsFile::HasWarning() const {
	return !warning_.empty();
}

const std::string& KeyBindingsFile::GetWarning() const {
	return warning_;
}

std::map<InputAction, char> KeyBindingsFile::ReadKeys(
	const std::string& path) const {
	std::ifstream file(path);
	if (!file.is_open()) {
		throw std::runtime_error("файл не найден");
	}
	std::map<InputAction, char> keys;
	std::string line;
	while (std::getline(file, line)) {
		std::istringstream words(line);
		std::string action_name;
		std::string key;
		if (!(words >> action_name) || action_name[0] == '#') {
			continue;
		}
		std::string extra;
		if (!(words >> key) || key.size() != 1 || (words >> extra)) {
			throw std::invalid_argument("строка \"" + line +
										"\": нужно действие и одна клавиша");
		}
		std::optional<InputAction> action = bindings_.FindActionByName(action_name);
		if (!action.has_value()) {
			throw std::invalid_argument("неизвестное действие " + action_name);
		}
		if (keys.count(*action) > 0) {
			throw std::invalid_argument("у действия " + action_name +
										" несколько клавиш");
		}
		keys[*action] = key[0];
	}
	return keys;
}
