#include "LevelFileReader.h"

#include <fstream>
#include <stdexcept>

std::vector<LevelBlueprint> LevelFileReader::Read(const std::string& path) const {
	std::ifstream file(path);
	if (!file.is_open()) {
		throw std::runtime_error("Нет файла уровней " + path);
	}
	std::vector<LevelBlueprint> blueprints;
	std::vector<std::string> rows;
	bool is_inside_level = false;
	int line_number = 0;
	std::string raw_line;
	try {
		while (std::getline(file, raw_line)) {
			++line_number;
			std::string line = TrimLineEnd(raw_line);
			if (IsSkippedLine(line, is_inside_level)) {
				continue;
			}
			if (!is_inside_level && line == kLevelStart) {
				is_inside_level = true;
				rows.clear();
			} else if (is_inside_level && line == kLevelEnd) {
				is_inside_level = false;
				blueprints.emplace_back(rows);
			} else if (is_inside_level) {
				rows.push_back(line);
			} else {
				throw std::invalid_argument("Ожидалось слово level");
			}
		}
	} catch (const std::invalid_argument& error) {
		throw std::runtime_error("Файл уровней " + path + ", строка " +
								 std::to_string(line_number) + ": " + error.what());
	}
	if (is_inside_level) {
		throw std::runtime_error("Файл уровней " + path + ": нет слова end в конце");
	}
	if (blueprints.empty()) {
		throw std::runtime_error("В файле уровней " + path + " нет ни одного уровня");
	}
	return blueprints;
}

bool LevelFileReader::IsSkippedLine(const std::string& line,
									bool is_inside_level) const {
	// Внутри карты '#' - стена, поэтому комментарии только между уровнями
	bool is_comment = !is_inside_level && !line.empty() && line[0] == kCommentMark;
	return line.empty() || is_comment;
}

std::string LevelFileReader::TrimLineEnd(const std::string& line) const {
	std::size_t end = line.find_last_not_of(" \t\r");
	return end == std::string::npos ? "" : line.substr(0, end + 1);
}
