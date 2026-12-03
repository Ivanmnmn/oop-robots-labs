#ifndef LEVEL_BUILDER_H_
#define LEVEL_BUILDER_H_

#include <vector>

#include "Field.h"
#include "Position.h"
#include "RandomGenerator.h"
#include "RobotConfig.h"
#include "RobotFactory.h"

class LevelBuilder {
 public:
	explicit LevelBuilder(RandomGenerator& random);

	void FillTerrain(Field& field);
	std::vector<RobotFactory> PlaceFactories(Field& field, int factory_count,
											 int spawn_interval_turns,
											 const RobotConfig& enemy_config,
											 const Position& player_start);
	// Делает непроходимыми клетки, до которых нельзя дойти от старта игрока,
	// чтобы враг не мог появиться там, где игрок его никогда не достанет.
	void SealUnreachableCells(Field& field, const Position& player_start);

 private:
	static constexpr int kSafeStartDistance = 3;
	static constexpr int kWallChancePercent = 15;
	static constexpr int kHardTerrainChancePercent = 30;
	static constexpr int kMinHardMoveCost = 2;
	static constexpr int kMaxHardMoveCost = 3;
	static constexpr int kMinFactoryDistanceFromStart = 5;
	static constexpr int kMaxPlacementAttempts = 200;

	RandomGenerator& random_;
};

#endif  // LEVEL_BUILDER_H_
