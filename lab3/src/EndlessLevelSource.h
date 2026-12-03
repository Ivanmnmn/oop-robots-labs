#ifndef ENDLESS_LEVEL_SOURCE_H_
#define ENDLESS_LEVEL_SOURCE_H_

#include <memory>

#include "GameMode.h"
#include "Level.h"
#include "LevelParameters.h"
#include "RandomGenerator.h"
#include "RandomLevelGenerator.h"

// Генератор уровней для шаблона игры: бесконечный режим
class EndlessLevelSource {
 public:
	GameMode GetMode() const;
	bool HasLevel(int level_number) const;
	std::unique_ptr<Level> CreateLevel(int level_number,
									   const LevelParameters& parameters,
									   RandomGenerator& random) const;

 private:
	RandomLevelGenerator generator_;
};

#endif  // ENDLESS_LEVEL_SOURCE_H_
