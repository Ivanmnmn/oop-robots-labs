#include "EventBroadcaster.h"

EventBroadcaster::EventBroadcaster(GameObserver& view) : view_(view) {}

void EventBroadcaster::AddListener(GameEventListener& listener) {
	listeners_.push_back(&listener);
}

void EventBroadcaster::OnEvent(const GameEvent& event) {
	view_.OnEvent(event);
	for (GameEventListener* listener : listeners_) {
		listener->OnEvent(event);
	}
}

void EventBroadcaster::OnWorldChanged(const GameWorld& world) {
	view_.OnWorldChanged(world);
}

void EventBroadcaster::OnChoiceRequested(const std::string& title,
										 const std::vector<std::string>& options) {
	view_.OnChoiceRequested(title, options);
}

void EventBroadcaster::OnTargetRequested() {
	view_.OnTargetRequested();
}

void EventBroadcaster::OnViewSwitchRequested() {
	view_.OnViewSwitchRequested();
}
