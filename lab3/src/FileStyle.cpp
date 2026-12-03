#include "FileStyle.h"

#include <fstream>
#include <optional>
#include <sstream>
#include <stdexcept>

FileStyle::FileStyle() {
	FillStandard();
	try {
		Load(kStylePath);
	} catch (const std::exception& error) {
		FillStandard();
		warning_ = std::string("Файл стиля ") + kStylePath + " некорректен (" +
				   error.what() + "), используется стандартная визуализация";
	}
}

bool FileStyle::HasWarning() const {
	return !warning_.empty();
}

const std::string& FileStyle::GetWarning() const {
	return warning_;
}

void FileStyle::Load(const std::string& path) {
	std::ifstream file(path);
	if (!file.is_open()) {
		throw std::runtime_error("файл не найден");
	}
	std::array<bool, kKindCount> is_defined{};
	std::string line;
	while (std::getline(file, line)) {
		std::istringstream words(line);
		std::string first_word;
		if ((words >> first_word) && first_word[0] != '#') {
			ReadLine(line, is_defined);
		}
	}
	for (std::size_t index = 0; index < is_defined.size(); ++index) {
		if (!is_defined[index]) {
			throw std::invalid_argument(std::string("не задан вид ") + kKindNames[index]);
		}
	}
}

void FileStyle::ReadLine(const std::string& line,
						 std::array<bool, kKindCount>& is_defined) {
	std::istringstream words(line);
	std::string kind_name;
	std::string symbol;
	words >> kind_name >> symbol;
	CellKind kind = FindKind(kind_name);
	if (is_defined[static_cast<std::size_t>(kind)]) {
		throw std::invalid_argument("вид " + kind_name + " задан дважды");
	}
	if (symbol.size() != 1) {
		throw std::invalid_argument("у вида " + kind_name + " должен быть один символ");
	}
	SetSymbol(kind, symbol[0]);
	for (int mode = 0; mode < kModeCount; ++mode) {
		std::string color_name;
		if (!(words >> color_name)) {
			throw std::invalid_argument("у вида " + kind_name + " не хватает цветов");
		}
		std::optional<std::string> code = palette_.FindCode(color_name);
		if (!code.has_value()) {
			throw std::invalid_argument("неизвестный цвет " + color_name);
		}
		SetColor(kind, static_cast<ViewMode>(mode), *code);
	}
	std::string extra;
	if (words >> extra) {
		throw std::invalid_argument("лишнее в строке вида " + kind_name);
	}
	is_defined[static_cast<std::size_t>(kind)] = true;
}

CellKind FileStyle::FindKind(const std::string& name) const {
	for (std::size_t index = 0; index < kKindNames.size(); ++index) {
		if (name == kKindNames[index]) {
			return static_cast<CellKind>(index);
		}
	}
	throw std::invalid_argument("неизвестный вид клетки " + name);
}
