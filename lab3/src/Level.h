#ifndef LEVEL_H_
#define LEVEL_H_

#include <memory>
#include <vector>

#include "EnemyCreator.h"
#include "Field.h"
#include "Position.h"
#include "RandomGenerator.h"
#include "Robot.h"
#include "RobotFactory.h"

// Один уровень: поле, вражеские роботы на нём и заводы
class Level {
 public:
	Level(Field field, std::vector<RobotFactory> factories,
		  const Position& player_start);

	// Поле хранится по значению, на него ссылаются другие объекты, поэтому
	// уровень нельзя копировать и перемещать
	Level(const Level&) = delete;
	Level& operator=(const Level&) = delete;

	Field& GetField();
	const Field& GetField() const;
	const Position& GetPlayerStart() const;
	const std::vector<std::shared_ptr<Robot>>& GetEnemies() const;
	const std::vector<RobotFactory>& GetFactories() const;

	// false, если на клетку встать нельзя
	bool AddEnemy(std::shared_ptr<Robot> enemy, const Position& position);
	// Убирает уничтоженных врагов, возвращает их количество
	int RemoveDestroyedEnemies();
	// Отсчёт хода у заводов; готовые заводы создают врагов рядом с собой
	int AdvanceFactories(const EnemyCreator& enemy_creator,
						 RandomGenerator& random);

 private:
	Field field_;
	std::vector<RobotFactory> factories_;
	std::vector<std::shared_ptr<Robot>> enemies_;
	Position player_start_;
};

#endif  // LEVEL_H_
