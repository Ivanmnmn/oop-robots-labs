#ifndef GAME_H_
#define GAME_H_

#include <memory>
#include <vector>

#include "AbilityCaster.h"
#include "AbilityFactory.h"
#include "ConsoleRenderer.h"
#include "EnemyController.h"
#include "Field.h"
#include "GameStatus.h"
#include "PlayerController.h"
#include "PlayerInput.h"
#include "RandomGenerator.h"
#include "Robot.h"
#include "RobotFactory.h"
#include "RobotMover.h"
#include "VisibilityTracker.h"

class Game {
 public:
	Game(int row_count, int column_count);

	void Run();

 private:
	static constexpr int kFactoryCount = 2;
	static constexpr int kFactorySpawnInterval = 6;
	static constexpr int kPlayerStartRow = 0;
	static constexpr int kPlayerStartColumn = 0;

	void CreatePlayer(const Position& start_position);
	RobotConfig CreatePlayerConfig() const;
	RobotConfig CreateEnemyConfig() const;

	GameStatus PlayTurn();
	// Ход любого робота: игрок и компьютер управляются через один интерфейс
	TurnOutcome PlayRobotTurn(Robot& robot, RobotController& controller);
	void ExecuteEnemyActions();
	GameStatus EvaluateStatus() const;
	// Перед каждой командой игрока: убрать уничтоженных, обновить и показать поле
	void PrepareForPlayerCommand();
	void FinishTurn();
	void UpdateFactories();
	void RemoveDeadEnemies();
	void UpdateVisibility();
	void RenderScreen() const;

	RandomGenerator random_;
	Field field_;
	// Game - единственный владелец роботов. shared_ptr нужен для того, чтобы
	// клетки поля могли ссылаться на роботов через невладеющие weak_ptr.
	std::shared_ptr<Robot> player_robot_;
	std::vector<std::shared_ptr<Robot>> enemies_;
	std::vector<RobotFactory> factories_;
	VisibilityTracker visibility_tracker_;
	RobotMover mover_;
	AbilityFactory ability_factory_;
	AbilityCaster ability_caster_;
	EnemyController enemy_controller_;
	PlayerInput player_input_;
	ConsoleRenderer renderer_;
	PlayerController player_controller_;
	int turn_number_;
};

#endif  // GAME_H_
