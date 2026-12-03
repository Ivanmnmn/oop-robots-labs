#include "RandomLevelGenerator.h"

#include <cstdlib>
#include <queue>
#include <utility>

#include "CellStatusGenerator.h"

std::unique_ptr<Level> RandomLevelGenerator::Generate(
	const LevelParameters& parameters, RandomGenerator& random) const {
	Position player_start(0, 0);
	Field field(parameters.row_count, parameters.column_count);
	FillTerrain(field, player_start, random);
	std::vector<RobotFactory> factories =
		PlaceFactories(field, parameters, player_start, random);
	SealUnreachableCells(field, player_start);
	PlaceCellStatuses(field, player_start, parameters.extra_status_chance_percent,
					  random);
	auto level = std::make_unique<Level>(std::move(field), std::move(factories),
										 player_start);
	PlaceInitialEnemies(*level, parameters, random);
	return level;
}

void RandomLevelGenerator::PlaceCellStatuses(Field& field,
											 const Position& player_start,
											 int extra_chance_percent,
											 RandomGenerator& random) const {
	CellStatusGenerator status_generator(random, extra_chance_percent);
	for (int row = 0; row < field.GetRowCount(); ++row) {
		for (int column = 0; column < field.GetColumnCount(); ++column) {
			Position position(row, column);
			if (field.GetCell(position).IsPassable() &&
				!IsInSafeStartArea(position, player_start)) {
				for (std::unique_ptr<Status>& status :
					 status_generator.GenerateForCell()) {
					field.AddCellStatus(position, std::move(status));
				}
			}
		}
	}
}

void RandomLevelGenerator::FillTerrain(Field& field, const Position& player_start,
									   RandomGenerator& random) const {
	for (int row = 0; row < field.GetRowCount(); ++row) {
		for (int column = 0; column < field.GetColumnCount(); ++column) {
			Position position(row, column);
			if (IsInSafeStartArea(position, player_start)) {
				continue;
			}
			if (random.Roll(kWallChancePercent)) {
				field.SetPassable(position, false);
			} else if (random.Roll(kHardTerrainChancePercent)) {
				field.SetMoveCost(position,
								  random.GetNumber(kMinHardMoveCost, kMaxHardMoveCost));
			}
		}
	}
}

std::vector<RobotFactory> RandomLevelGenerator::PlaceFactories(
	Field& field, const LevelParameters& parameters,
	const Position& player_start, RandomGenerator& random) const {
	std::vector<RobotFactory> factories;
	int attempts = 0;
	while (static_cast<int>(factories.size()) < parameters.factory_count &&
		   attempts < kMaxPlacementAttempts) {
		++attempts;
		Position top_left(
			random.GetNumber(0, field.GetRowCount() - RobotFactory::kSize),
			random.GetNumber(0, field.GetColumnCount() - RobotFactory::kSize));
		bool is_far_enough = top_left.GetChebyshevDistanceTo(player_start) >=
							 kMinFactoryDistanceFromStart;
		if (is_far_enough && field.PlaceFactory(top_left, RobotFactory::kSize)) {
			factories.emplace_back(top_left, parameters.factory_spawn_interval,
								   parameters.enemy_config);
		}
	}
	return factories;
}

void RandomLevelGenerator::SealUnreachableCells(Field& field,
												const Position& player_start) const {
	std::vector<std::vector<bool>> is_reachable(
		field.GetRowCount(), std::vector<bool>(field.GetColumnCount(), false));
	std::queue<Position> positions_to_visit;
	positions_to_visit.push(player_start);
	is_reachable[player_start.GetRow()][player_start.GetColumn()] = true;
	while (!positions_to_visit.empty()) {
		Position current = positions_to_visit.front();
		positions_to_visit.pop();
		for (const Position& neighbor : current.GetNeighbors()) {
			if (field.IsInside(neighbor) && field.GetCell(neighbor).IsPassable() &&
				!is_reachable[neighbor.GetRow()][neighbor.GetColumn()]) {
				is_reachable[neighbor.GetRow()][neighbor.GetColumn()] = true;
				positions_to_visit.push(neighbor);
			}
		}
	}
	for (int row = 0; row < field.GetRowCount(); ++row) {
		for (int column = 0; column < field.GetColumnCount(); ++column) {
			Position position(row, column);
			if (field.GetCell(position).IsPassable() && !is_reachable[row][column]) {
				field.SetPassable(position, false);
			}
		}
	}
}

void RandomLevelGenerator::PlaceInitialEnemies(Level& level,
											   const LevelParameters& parameters,
											   RandomGenerator& random) const {
	const Field& field = level.GetField();
	int placed_count = 0;
	int attempts = 0;
	while (placed_count < parameters.initial_enemy_count &&
		   attempts < kMaxPlacementAttempts) {
		++attempts;
		Position position(random.GetNumber(0, field.GetRowCount() - 1),
						  random.GetNumber(0, field.GetColumnCount() - 1));
		bool is_far_enough = position.GetChebyshevDistanceTo(level.GetPlayerStart()) >=
							 kMinEnemyDistanceFromStart;
		if (is_far_enough && field.CanStandAt(position) &&
			level.AddEnemy(enemy_creator_.Create(parameters.enemy_config, random),
						   position)) {
			++placed_count;
		}
	}
}

bool RandomLevelGenerator::IsInSafeStartArea(const Position& position,
											 const Position& player_start) const {
	int distance = std::abs(position.GetRow() - player_start.GetRow()) +
				   std::abs(position.GetColumn() - player_start.GetColumn());
	return distance < kSafeStartDistance;
}
