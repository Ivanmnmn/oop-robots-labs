#ifndef LEVEL_FILE_READER_H_
#define LEVEL_FILE_READER_H_

#include <string>
#include <vector>

#include "LevelBlueprint.h"

// Читает карты уровней из текстового файла
class LevelFileReader {
 public:
	std::vector<LevelBlueprint> Read(const std::string& path) const;

 private:
	static constexpr const char* kLevelStart = "level";
	static constexpr const char* kLevelEnd = "end";
	static constexpr char kCommentMark = '#';

	bool IsSkippedLine(const std::string& line, bool is_inside_level) const;
	std::string TrimLineEnd(const std::string& line) const;
};

#endif  // LEVEL_FILE_READER_H_
