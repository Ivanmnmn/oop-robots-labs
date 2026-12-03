#ifndef CONSOLE_COLORS_H_
#define CONSOLE_COLORS_H_

#include <array>
#include <optional>
#include <string>

// Названия цветов (как в файле стиля) и соответствующие им
// ANSI-последовательности консоли
class ConsoleColors {
 public:
	static constexpr const char* kReset = "\033[0m";

	// Пусто, если такого цвета нет
	std::optional<std::string> FindCode(const std::string& name) const;

 private:
	static constexpr int kColorCount = 14;
	static constexpr std::array<const char*, kColorCount> kNames = {
		"none",     "red",        "green",    "yellow",   "blue",
		"magenta",  "cyan",       "white",    "on_red",   "on_green",
		"on_yellow", "on_blue",   "on_magenta", "on_cyan"};
	static constexpr std::array<const char*, kColorCount> kCodes = {
		"",         "\033[1;31m", "\033[1;32m", "\033[1;33m", "\033[1;34m",
		"\033[1;35m", "\033[1;36m", "\033[1;37m", "\033[30;41m", "\033[30;42m",
		"\033[30;43m", "\033[30;44m", "\033[30;45m", "\033[30;46m"};
};

#endif  // CONSOLE_COLORS_H_
