#include "SaveManager.h"

#include <sstream>
#include <stdexcept>

SaveManager::SaveManager(const std::string& path) : file_(path) {}

const std::string& SaveManager::GetPath() const {
	return file_.GetPath();
}

void SaveManager::Save(const GameSession& session) const {
	std::ostringstream content;
	serializer_.Write(session.GetWorld(), session.GetMode(), content);
	file_.Write(content.str());
}

LoadedGame SaveManager::Load(GameEventListener& events) const {
	std::string content = file_.Read();
	std::istringstream input(content);
	try {
		return serializer_.Read(input, events);
	} catch (const std::exception& error) {
		// Ошибки игровых классов (нарушение инварианта) тоже означают,
		// что сохранение некорректное
		throw std::runtime_error(std::string("некорректное сохранение: ") +
								 error.what());
	}
}
