#include "LevelBuilder.h"

#include <cstdlib>
#include <queue>

LevelBuilder::LevelBuilder(RandomGenerator& random)
	: random_(random), status_generator_(random) {}

void LevelBuilder::FillTerrain(Field& field, const Position& player_start) {
	for (int row = 0; row < field.GetRowCount(); ++row) {
		for (int column = 0; column < field.GetColumnCount(); ++column) {
			Position position(row, column);
			if (IsInSafeStartArea(position, player_start)) {
				continue;
			}
			if (random_.Roll(kWallChancePercent)) {
				field.SetPassable(position, false);
			} else if (random_.Roll(kHardTerrainChancePercent)) {
				field.SetMoveCost(position, random_.GetNumber(kMinHardMoveCost,
															  kMaxHardMoveCost));
			}
		}
	}
}

std::vector<RobotFactory> LevelBuilder::PlaceFactories(
	Field& field, int factory_count, int spawn_interval_turns,
	const RobotConfig& enemy_config, const Position& player_start) {
	std::vector<RobotFactory> factories;
	int attempts = 0;
	while (static_cast<int>(factories.size()) < factory_count &&
		   attempts < kMaxPlacementAttempts) {
		++attempts;
		Position top_left(
			random_.GetNumber(0, field.GetRowCount() - RobotFactory::kSize),
			random_.GetNumber(0, field.GetColumnCount() - RobotFactory::kSize));
		if (top_left.GetChebyshevDistanceTo(player_start) <
			kMinFactoryDistanceFromStart) {
			continue;
		}
		if (field.PlaceFactory(top_left, RobotFactory::kSize)) {
			factories.emplace_back(top_left, spawn_interval_turns, enemy_config);
		}
	}
	return factories;
}

void LevelBuilder::SealUnreachableCells(Field& field,
										const Position& player_start) {
	std::vector<std::vector<bool>> is_reachable(
		field.GetRowCount(), std::vector<bool>(field.GetColumnCount(), false));
	std::queue<Position> positions_to_visit;
	positions_to_visit.push(player_start);
	is_reachable[player_start.GetRow()][player_start.GetColumn()] = true;
	while (!positions_to_visit.empty()) {
		Position current = positions_to_visit.front();
		positions_to_visit.pop();
		for (const Position& neighbor : current.GetNeighbors()) {
			if (!field.IsInside(neighbor) ||
				!field.GetCell(neighbor).IsPassable() ||
				is_reachable[neighbor.GetRow()][neighbor.GetColumn()]) {
				continue;
			}
			is_reachable[neighbor.GetRow()][neighbor.GetColumn()] = true;
			positions_to_visit.push(neighbor);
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

void LevelBuilder::PlaceCellStatuses(Field& field, const Position& player_start) {
	for (int row = 0; row < field.GetRowCount(); ++row) {
		for (int column = 0; column < field.GetColumnCount(); ++column) {
			Position position(row, column);
			if (!field.GetCell(position).IsPassable() ||
				IsInSafeStartArea(position, player_start)) {
				continue;
			}
			for (std::unique_ptr<Status>& status :
				 status_generator_.GenerateForCell()) {
				field.AddCellStatus(position, std::move(status));
			}
		}
	}
}

bool LevelBuilder::IsInSafeStartArea(const Position& position,
									 const Position& player_start) const {
	int distance = std::abs(position.GetRow() - player_start.GetRow()) +
				   std::abs(position.GetColumn() - player_start.GetColumn());
	return distance < kSafeStartDistance;
}
