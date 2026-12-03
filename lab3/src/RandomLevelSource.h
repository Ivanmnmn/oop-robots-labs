#ifndef RANDOM_LEVEL_SOURCE_H_
#define RANDOM_LEVEL_SOURCE_H_

#include <memory>

#include "GameMode.h"
#include "Level.h"
#include "LevelParameters.h"
#include "RandomGenerator.h"
#include "RandomLevelGenerator.h"

// Генератор уровней для шаблона игры: kLevelCount случайных уровней
template <int kLevelCount>
class RandomLevelSource {
 public:
	static_assert(kLevelCount > 0, "Должен быть хотя бы один уровень");

	GameMode GetMode() const {
		return GameMode::kRandomLevels;
	}

	bool HasLevel(int level_number) const {
		return level_number >= 1 && level_number <= kLevelCount;
	}

	std::unique_ptr<Level> CreateLevel(int /*level_number*/,
									   const LevelParameters& parameters,
									   RandomGenerator& random) const {
		return generator_.Generate(parameters, random);
	}

 private:
	RandomLevelGenerator generator_;
};

#endif  // RANDOM_LEVEL_SOURCE_H_
