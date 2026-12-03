#ifndef EVENT_BROADCASTER_H_
#define EVENT_BROADCASTER_H_

#include <string>
#include <vector>

#include "GameObserver.h"

// Раздаёт события нескольким слушателям: всё идёт в визуализацию, а события -
// ещё и дополнительным слушателям (логгеру)
class EventBroadcaster : public GameObserver {
 public:
	explicit EventBroadcaster(GameObserver& view);

	void AddListener(GameEventListener& listener);

	void OnEvent(const GameEvent& event) override;
	void OnWorldChanged(const GameWorld& world) override;
	void OnChoiceRequested(const std::string& title,
						   const std::vector<std::string>& options) override;
	void OnTargetRequested() override;
	void OnViewSwitchRequested() override;

 private:
	GameObserver& view_;
	// Слушатели не принадлежат рассылке, они живут дольше неё
	std::vector<GameEventListener*> listeners_;
};

#endif  // EVENT_BROADCASTER_H_
