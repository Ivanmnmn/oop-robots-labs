#ifndef FIXED_LEVEL_SOURCE_H_
#define FIXED_LEVEL_SOURCE_H_

#include <memory>
#include <vector>

#include "EnemyCreator.h"
#include "GameMode.h"
#include "Level.h"
#include "LevelBlueprint.h"
#include "LevelParameters.h"
#include "RandomGenerator.h"
#include "RandomLevelGenerator.h"

// Генератор уровней для шаблона игры: фиксированные уровни из файла
class FixedLevelSource {
 public:
	static constexpr const char* kLevelsPath = "levels.txt";

	// Бросает std::runtime_error, если файл уровней некорректный
	FixedLevelSource();

	GameMode GetMode() const;
	bool HasLevel(int level_number) const;
	std::unique_ptr<Level> CreateLevel(int level_number,
									   const LevelParameters& parameters,
									   RandomGenerator& random) const;

 private:
	Field BuildField(const LevelBlueprint& blueprint) const;
	std::vector<RobotFactory> PlaceFactories(Field& field,
											 const LevelBlueprint& blueprint,
											 const LevelParameters& parameters) const;
	void PlaceEnemies(Level& level, const LevelBlueprint& blueprint,
					  const LevelParameters& parameters,
					  RandomGenerator& random) const;

	std::vector<LevelBlueprint> blueprints_;
	EnemyCreator enemy_creator_;
	RandomLevelGenerator status_placer_;
};

#endif  // FIXED_LEVEL_SOURCE_H_
