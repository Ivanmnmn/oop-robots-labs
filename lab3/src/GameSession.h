#ifndef GAME_SESSION_H_
#define GAME_SESSION_H_

#include "GameMode.h"
#include "GameWorld.h"
#include "SessionResult.h"

// Общий интерфейс всех вариантов шаблонной игры, чтобы программа могла
// хранить любую из них и переключаться между ними при загрузке.
class GameSession {
 public:
	virtual ~GameSession() = default;

	// Игровой цикл до победы, поражения или просьбы игрока
	virtual SessionResult Run() = 0;
	virtual GameMode GetMode() const = 0;
	virtual const GameWorld& GetWorld() const = 0;
};

#endif  // GAME_SESSION_H_
