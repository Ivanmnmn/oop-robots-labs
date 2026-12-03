#include "ConsoleColors.h"

std::optional<std::string> ConsoleColors::FindCode(const std::string& name) const {
	std::optional<std::string> code;
	for (std::size_t index = 0; index < kNames.size(); ++index) {
		if (name == kNames[index]) {
			code = kCodes[index];
		}
	}
	return code;
}
