#ifndef GAME_WORLD_H_
#define GAME_WORLD_H_

#include <memory>
#include <vector>

#include "AbilityCaster.h"
#include "AbilityFactory.h"
#include "Difficulty.h"
#include "EnemyController.h"
#include "EnemyCreator.h"
#include "GameEventListener.h"
#include "GameMessages.h"
#include "Level.h"
#include "RandomGenerator.h"
#include "Robot.h"
#include "RobotMover.h"
#include "StatusFactory.h"
#include "VisibilityTracker.h"
#include "WorldProgress.h"
#include "WorldStatus.h"

// Состояние одной партии и правила хода: игрок, текущий уровень, сложность,
// счётчики хода
class GameWorld {
 public:
	// Новая игра: создаётся робот игрока и ставится на старт первого уровня
	GameWorld(GameEventListener& events, const Difficulty& difficulty,
			  std::unique_ptr<Level> first_level);
	// Загрузка: всё состояние передаётся готовым
	GameWorld(GameEventListener& events, const Difficulty& difficulty,
			  std::shared_ptr<Robot> player, std::unique_ptr<Level> level,
			  const Position& player_position, const WorldProgress& progress,
			  const std::vector<Position>& known_impassable);

	GameWorld(const GameWorld&) = delete;
	GameWorld& operator=(const GameWorld&) = delete;

	Robot& GetPlayer();
	const Robot& GetPlayer() const;
	const Level& GetLevel() const;
	const VisibilityTracker& GetVisibility() const;
	const Difficulty& GetDifficulty() const;
	const WorldProgress& GetProgress() const;
	RobotMover& GetMover();
	AbilityCaster& GetCaster();
	const AbilityFactory& GetAbilityFactory() const;
	GameEventListener& GetEvents();

	// Начало хода игрока (если он ещё не начат)
	void BeginTurnIfNeeded();
	// Убрать уничтоженных и обновить видимость (после каждого действия)
	void Refresh();
	bool CanUseAbilityThisTurn() const;
	void RegisterAbilityUse();
	// Ходы врагов, конец хода для всех, работа заводов
	void FinishRound();
	WorldStatus GetStatus() const;
	// Переход игрока на следующий уровень
	void EnterLevel(std::unique_ptr<Level> next_level);

 private:
	static constexpr int kMaxAbilitiesWithModifier = 1;

	RobotConfig CreatePlayerConfig() const;
	// Связывает с полем уровня всё, что работает с конкретным полем
	void AttachToLevel();
	void ApplyRandomStatusToPlayer();
	void RemoveDestroyedEnemies();
	void ReportGameInfo(const std::string& message);

	GameEventListener& events_;
	Difficulty difficulty_;
	RandomGenerator random_;
	AbilityFactory ability_factory_;
	StatusFactory status_factory_;
	EnemyCreator enemy_creator_;
	GameMessages messages_;
	std::shared_ptr<Robot> player_;
	std::unique_ptr<Level> level_;
	WorldProgress progress_;
	// Зависят от поля текущего уровня, пересоздаются при смене уровня
	std::unique_ptr<VisibilityTracker> visibility_;
	std::unique_ptr<RobotMover> mover_;
	std::unique_ptr<AbilityCaster> caster_;
	std::unique_ptr<EnemyController> enemy_controller_;
};

#endif  // GAME_WORLD_H_
