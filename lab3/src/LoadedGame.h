#ifndef LOADED_GAME_H_
#define LOADED_GAME_H_

#include <memory>

#include "GameMode.h"
#include "GameWorld.h"

// Результат загрузки: состояние игры и режим, в котором она шла
struct LoadedGame {
	GameMode mode;
	std::unique_ptr<GameWorld> world;
};

#endif  // LOADED_GAME_H_
