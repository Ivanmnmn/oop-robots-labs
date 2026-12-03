#ifndef SESSION_FACTORY_H_
#define SESSION_FACTORY_H_

#include <memory>

#include "CommandSource.h"
#include "Difficulty.h"
#include "GameMode.h"
#include "GameObserver.h"
#include "GameSession.h"
#include "LoadedGame.h"

// Связывает выбор режима во время работы программы с параметром шаблона
// игры: здесь и только здесь решается, какой Game<...> создать.
class SessionFactory {
 public:
	static constexpr int kRandomLevelCount = 3;

	SessionFactory(CommandSource& input, GameObserver& observer);

	// Бросает исключение, если игру создать нельзя (например, нет файла уровней)
	std::unique_ptr<GameSession> CreateNew(GameMode mode,
										   const Difficulty& difficulty) const;
	std::unique_ptr<GameSession> Restore(LoadedGame loaded) const;

 private:
	CommandSource& input_;
	GameObserver& observer_;
};

#endif  // SESSION_FACTORY_H_
