#ifndef SPLIT_FILE_LOG_SINK_H_
#define SPLIT_FILE_LOG_SINK_H_

#include <fstream>
#include <string>

#include "GameEvent.h"

// Информация пишется в info.log, ошибки - в errors.log
class SplitFileLogSink {
 public:
	static constexpr const char* kInfoPath = "info.log";
	static constexpr const char* kErrorsPath = "errors.log";

	SplitFileLogSink();

	void Write(const GameEvent& event, const std::string& line);

 private:
	std::ofstream info_file_;
	std::ofstream errors_file_;
};

#endif  // SPLIT_FILE_LOG_SINK_H_
