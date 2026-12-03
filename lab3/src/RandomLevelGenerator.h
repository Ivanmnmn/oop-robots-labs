#ifndef RANDOM_LEVEL_GENERATOR_H_
#define RANDOM_LEVEL_GENERATOR_H_

#include <memory>
#include <vector>

#include "EnemyCreator.h"
#include "Field.h"
#include "Level.h"
#include "LevelParameters.h"
#include "Position.h"
#include "RandomGenerator.h"
#include "RobotFactory.h"

// Строит случайный уровень по параметрам сложности: стены, сложные клетки,
// заводы, начальные враги и клетки со статусами.
class RandomLevelGenerator {
 public:
	std::unique_ptr<Level> Generate(const LevelParameters& parameters,
									RandomGenerator& random) const;
	// Клетки со статусами: используется и для уровней из файла
	void PlaceCellStatuses(Field& field, const Position& player_start,
						   int extra_chance_percent, RandomGenerator& random) const;

 private:
	static constexpr int kSafeStartDistance = 3;
	static constexpr int kWallChancePercent = 15;
	static constexpr int kHardTerrainChancePercent = 30;
	static constexpr int kMinHardMoveCost = 2;
	static constexpr int kMaxHardMoveCost = 3;
	static constexpr int kMinFactoryDistanceFromStart = 5;
	static constexpr int kMinEnemyDistanceFromStart = 5;
	static constexpr int kMaxPlacementAttempts = 200;

	void FillTerrain(Field& field, const Position& player_start,
					 RandomGenerator& random) const;
	std::vector<RobotFactory> PlaceFactories(Field& field,
											 const LevelParameters& parameters,
											 const Position& player_start,
											 RandomGenerator& random) const;
	// Делает непроходимыми клетки, до которых нельзя дойти от старта игрока,
	// чтобы враг не мог появиться там, где игрок его никогда не достанет
	void SealUnreachableCells(Field& field, const Position& player_start) const;
	void PlaceInitialEnemies(Level& level, const LevelParameters& parameters,
							 RandomGenerator& random) const;
	// Рядом со стартом игрока нет стен, сложных клеток и статусов
	bool IsInSafeStartArea(const Position& position,
						   const Position& player_start) const;

	EnemyCreator enemy_creator_;
};

#endif  // RANDOM_LEVEL_GENERATOR_H_
