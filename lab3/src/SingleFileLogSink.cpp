#include "SingleFileLogSink.h"

SingleFileLogSink::SingleFileLogSink() : file_(kLogPath, std::ios::app) {}

void SingleFileLogSink::Write(const GameEvent& /*event*/, const std::string& line) {
	file_ << line << std::endl;
}
