#include "FixedLevelSource.h"

#include <stdexcept>
#include <utility>

#include "LevelFileReader.h"

FixedLevelSource::FixedLevelSource()
	: blueprints_(LevelFileReader().Read(kLevelsPath)) {}

GameMode FixedLevelSource::GetMode() const {
	return GameMode::kFixedLevels;
}

bool FixedLevelSource::HasLevel(int level_number) const {
	return level_number >= 1 &&
		   level_number <= static_cast<int>(blueprints_.size());
}

std::unique_ptr<Level> FixedLevelSource::CreateLevel(
	int level_number, const LevelParameters& parameters,
	RandomGenerator& random) const {
	if (!HasLevel(level_number)) {
		throw std::out_of_range("В файле нет уровня с таким номером");
	}
	const LevelBlueprint& blueprint =
		blueprints_[static_cast<std::size_t>(level_number - 1)];
	Field field = BuildField(blueprint);
	std::vector<RobotFactory> factories =
		PlaceFactories(field, blueprint, parameters);
	status_placer_.PlaceCellStatuses(field, blueprint.GetPlayerStart(),
									 parameters.extra_status_chance_percent, random);
	auto level = std::make_unique<Level>(std::move(field), std::move(factories),
										 blueprint.GetPlayerStart());
	PlaceEnemies(*level, blueprint, parameters, random);
	return level;
}

Field FixedLevelSource::BuildField(const LevelBlueprint& blueprint) const {
	Field field(blueprint.GetRowCount(), blueprint.GetColumnCount());
	for (int row = 0; row < blueprint.GetRowCount(); ++row) {
		for (int column = 0; column < blueprint.GetColumnCount(); ++column) {
			Position position(row, column);
			char symbol = blueprint.GetSymbol(position);
			if (symbol == LevelBlueprint::kWall) {
				field.SetPassable(position, false);
			} else if (symbol >= '2' && symbol <= '9') {
				field.SetMoveCost(position, symbol - '0');
			}
		}
	}
	return field;
}

std::vector<RobotFactory> FixedLevelSource::PlaceFactories(
	Field& field, const LevelBlueprint& blueprint,
	const LevelParameters& parameters) const {
	std::vector<RobotFactory> factories;
	for (const Position& corner : blueprint.GetFactoryCorners()) {
		if (!field.PlaceFactory(corner, RobotFactory::kSize)) {
			throw std::runtime_error("Не удалось поставить завод из файла уровней");
		}
		factories.emplace_back(corner, parameters.factory_spawn_interval,
							   parameters.enemy_config);
	}
	return factories;
}

void FixedLevelSource::PlaceEnemies(Level& level, const LevelBlueprint& blueprint,
									const LevelParameters& parameters,
									RandomGenerator& random) const {
	for (int row = 0; row < blueprint.GetRowCount(); ++row) {
		for (int column = 0; column < blueprint.GetColumnCount(); ++column) {
			Position position(row, column);
			if (blueprint.GetSymbol(position) == LevelBlueprint::kEnemy) {
				level.AddEnemy(enemy_creator_.Create(parameters.enemy_config, random),
							   position);
			}
		}
	}
}
