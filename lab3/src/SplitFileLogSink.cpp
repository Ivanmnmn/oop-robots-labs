#include "SplitFileLogSink.h"

SplitFileLogSink::SplitFileLogSink()
	: info_file_(kInfoPath, std::ios::app), errors_file_(kErrorsPath, std::ios::app) {}

void SplitFileLogSink::Write(const GameEvent& event, const std::string& line) {
	std::ofstream& file = event.IsError() ? errors_file_ : info_file_;
	file << line << std::endl;
}
