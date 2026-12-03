#ifndef EVENT_LOGGER_H_
#define EVENT_LOGGER_H_

#include <array>
#include <ctime>
#include <string>

#include "GameEventListener.h"
#include "LogFilter.h"

// Логгер событий
template <typename Sink>
class EventLogger : public GameEventListener {
 public:
	explicit EventLogger(const LogFilter& filter) : filter_(filter), sink_() {}

	void OnEvent(const GameEvent& event) override {
		if (filter_.IsEnabled(event.GetCategory())) {
			sink_.Write(event, FormatLine(event));
		}
	}

 private:
	static constexpr std::array<const char*, LogFilter::kCategoryCount> kTags = {
		"PROGRAM", "GAME", "PROGRAM_ERROR", "GAME_ERROR"};

	std::string FormatLine(const GameEvent& event) const {
		std::time_t now = std::time(nullptr);
		char time_text[32] = {};
		std::strftime(time_text, sizeof(time_text), "%Y-%m-%d %H:%M:%S",
					  std::localtime(&now));
		return std::string(time_text) + " [" +
			   kTags[static_cast<std::size_t>(event.GetCategory())] + "] " +
			   event.GetMessage();
	}

	const LogFilter& filter_;
	Sink sink_;
};

#endif  // EVENT_LOGGER_H_
