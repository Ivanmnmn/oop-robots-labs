#include "TokenReader.h"

#include <stdexcept>

TokenReader::TokenReader(std::istream& input) : input_(input) {}

void TokenReader::Expect(const std::string& word) {
	std::string actual;
	if (!(input_ >> actual) || actual != word) {
		throw std::runtime_error("ожидалось \"" + word + "\"");
	}
}

int TokenReader::ReadInt(const std::string& what, int min_value, int max_value) {
	long long value = 0;
	if (!(input_ >> value)) {
		throw std::runtime_error("не удалось прочитать " + what);
	}
	if (value < min_value || value > max_value) {
		throw std::runtime_error("недопустимое значение " + what + ": " +
								 std::to_string(value));
	}
	return static_cast<int>(value);
}

bool TokenReader::ReadBool(const std::string& what) {
	return ReadInt(what, 0, 1) == 1;
}

void TokenReader::ExpectEnd() {
	std::string rest;
	if (input_ >> rest) {
		throw std::runtime_error("лишние данные в конце: " + rest);
	}
}
