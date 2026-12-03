#ifndef SAVE_MANAGER_H_
#define SAVE_MANAGER_H_

#include <string>

#include "GameEventListener.h"
#include "GameSession.h"
#include "LoadedGame.h"
#include "SaveFile.h"
#include "WorldSerializer.h"

// Система сохранения и загрузки
class SaveManager {
 public:
	explicit SaveManager(const std::string& path);

	const std::string& GetPath() const;
	// Бросает std::runtime_error с причиной
	void Save(const GameSession& session) const;
	// Бросает std::runtime_error с причиной
	LoadedGame Load(GameEventListener& events) const;

 private:
	SaveFile file_;
	WorldSerializer serializer_;
};

#endif  // SAVE_MANAGER_H_
