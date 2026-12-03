#ifndef SINGLE_FILE_LOG_SINK_H_
#define SINGLE_FILE_LOG_SINK_H_

#include <fstream>
#include <string>

#include "GameEvent.h"

// Все записи лога в один файл game.log
class SingleFileLogSink {
 public:
	static constexpr const char* kLogPath = "game.log";

	SingleFileLogSink();

	void Write(const GameEvent& event, const std::string& line);

 private:
	std::ofstream file_;
};

#endif  // SINGLE_FILE_LOG_SINK_H_
