#ifndef GAME_EVENT_LISTENER_H_
#define GAME_EVENT_LISTENER_H_

#include "GameEvent.h"

// Получатель событий (наблюдатель)
class GameEventListener {
 public:
	virtual ~GameEventListener() = default;

	virtual void OnEvent(const GameEvent& event) = 0;
};

#endif  // GAME_EVENT_LISTENER_H_
