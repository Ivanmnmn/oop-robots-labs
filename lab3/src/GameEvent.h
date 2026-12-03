#ifndef GAME_EVENT_H_
#define GAME_EVENT_H_

#include <string>

#include "EventCategory.h"

// Сообщение о том, что произошло в программе или в игре
class GameEvent {
 public:
	GameEvent(EventCategory category, std::string message);

	EventCategory GetCategory() const;
	const std::string& GetMessage() const;
	bool IsError() const;

 private:
	EventCategory category_;
	std::string message_;
};

#endif  // GAME_EVENT_H_
