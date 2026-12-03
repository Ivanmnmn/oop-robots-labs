#include "RandomGenerator.h"

#include <stdexcept>

RandomGenerator::RandomGenerator() : engine_(std::random_device{}()) {}

int RandomGenerator::GetNumber(int min_value, int max_value) {
	if (min_value > max_value) {
		throw std::invalid_argument("Минимум больше максимума");
	}
	std::uniform_int_distribution<int> distribution(min_value, max_value);
	return distribution(engine_);
}

bool RandomGenerator::Roll(int percent) {
	return GetNumber(1, 100) <= percent;
}
