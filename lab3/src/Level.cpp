#include "Level.h"

#include <optional>
#include <stdexcept>
#include <utility>

Level::Level(Field field, std::vector<RobotFactory> factories,
			 const Position& player_start)
	: field_(std::move(field)),
	  factories_(std::move(factories)),
	  player_start_(player_start) {
	if (!field_.IsInside(player_start_) ||
		!field_.GetCell(player_start_).IsPassable()) {
		throw std::invalid_argument("Старт игрока должен быть на проходимой клетке");
	}
	for (const RobotFactory& factory : factories_) {
		if (!field_.IsInside(factory.GetTopLeft()) ||
			!field_.GetCell(factory.GetTopLeft()).HasFactory()) {
			throw std::invalid_argument("Завод должен стоять на клетках завода");
		}
	}
}

Field& Level::GetField() {
	return field_;
}

const Field& Level::GetField() const {
	return field_;
}

const Position& Level::GetPlayerStart() const {
	return player_start_;
}

const std::vector<std::shared_ptr<Robot>>& Level::GetEnemies() const {
	return enemies_;
}

const std::vector<RobotFactory>& Level::GetFactories() const {
	return factories_;
}

bool Level::AddEnemy(std::shared_ptr<Robot> enemy, const Position& position) {
	if (enemy == nullptr || enemy->GetTeam() != Team::kEnemy) {
		throw std::invalid_argument("На уровень добавляются только враги");
	}
	bool is_placed = field_.PlaceRobot(enemy, position);
	if (is_placed) {
		enemies_.push_back(std::move(enemy));
	}
	return is_placed;
}

int Level::RemoveDestroyedEnemies() {
	int removed_count = 0;
	for (std::size_t index = 0; index < enemies_.size();) {
		if (enemies_[index]->IsAlive()) {
			++index;
		} else {
			field_.RemoveRobot(*enemies_[index]);
			enemies_.erase(enemies_.begin() + static_cast<std::ptrdiff_t>(index));
			++removed_count;
		}
	}
	return removed_count;
}

int Level::AdvanceFactories(const EnemyCreator& enemy_creator,
							RandomGenerator& random) {
	int spawned_count = 0;
	for (RobotFactory& factory : factories_) {
		factory.AdvanceTurn();
		std::optional<Position> free_position;
		if (factory.IsReadyToSpawn()) {
			free_position =
				field_.FindFreeCellAround(factory.GetTopLeft(), RobotFactory::kSize);
		}
		if (free_position.has_value() &&
			AddEnemy(enemy_creator.Create(factory.Spawn(), random), *free_position)) {
			++spawned_count;
		}
	}
	return spawned_count;
}
