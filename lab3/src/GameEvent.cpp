#include "GameEvent.h"

#include <utility>

GameEvent::GameEvent(EventCategory category, std::string message)
	: category_(category), message_(std::move(message)) {}

EventCategory GameEvent::GetCategory() const {
	return category_;
}

const std::string& GameEvent::GetMessage() const {
	return message_;
}

bool GameEvent::IsError() const {
	return category_ == EventCategory::kProgramError ||
		   category_ == EventCategory::kGameError;
}
