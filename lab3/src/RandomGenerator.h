#ifndef RANDOM_GENERATOR_H_
#define RANDOM_GENERATOR_H_

#include <random>

class RandomGenerator {
 public:
	RandomGenerator();

	int GetNumber(int min_value, int max_value);
	bool Roll(int percent);

 private:
	std::mt19937 engine_;
};

#endif  // RANDOM_GENERATOR_H_
