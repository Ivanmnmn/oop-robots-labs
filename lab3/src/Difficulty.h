#ifndef DIFFICULTY_H_
#define DIFFICULTY_H_

#include <string>
#include <vector>

#include "DifficultyLevel.h"
#include "DifficultyModifier.h"
#include "LevelParameters.h"
#include "RandomGenerator.h"

// Сложность игры: насколько сильны враги на каждом уровне и какие модификаторы
// действуют
class Difficulty {
 public:
	// Новая игра: модификаторы выбираются случайно (чем сложнее, тем больше)
	Difficulty(DifficultyLevel level, RandomGenerator& random);
	// Загрузка: модификаторы известны
	Difficulty(DifficultyLevel level, std::vector<DifficultyModifier> modifiers);

	DifficultyLevel GetLevel() const;
	std::string GetName() const;
	const std::vector<DifficultyModifier>& GetModifiers() const;
	bool HasModifier(DifficultyModifier modifier) const;
	std::vector<std::string> DescribeModifiers() const;
	LevelParameters GetLevelParameters(int level_number) const;

 private:
	static constexpr int kModifierCount = 4;
	static constexpr int kBaseFieldSize = 12;
	static constexpr int kMaxFieldSize = 20;
	static constexpr int kStatusChancePerLevel = 4;
	static constexpr int kMaxFactoryCount = 4;
	static constexpr int kLevelsPerExtraFactory = 3;
	static constexpr int kBaseSpawnInterval = 7;
	static constexpr int kMinSpawnInterval = 3;

	int GetModifierCount() const;
	int GetEnemyRankBonus() const;
	void CheckModifiers() const;

	DifficultyLevel level_;
	std::vector<DifficultyModifier> modifiers_;
};

#endif  // DIFFICULTY_H_
