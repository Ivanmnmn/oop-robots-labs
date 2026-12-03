#ifndef GAME_H_
#define GAME_H_

#include <memory>
#include <optional>
#include <stdexcept>
#include <string>
#include <utility>

#include "CommandSource.h"
#include "Difficulty.h"
#include "GameObserver.h"
#include "GameSession.h"
#include "GameWorld.h"
#include "PlayerController.h"
#include "RandomGenerator.h"

// Шаблонный класс игры: игровой цикл, переход между уровнями и завершение игры
template <typename LevelSource>
class Game : public GameSession {
 public:
	// Новая игра с первого уровня
	Game(CommandSource& input, GameObserver& observer, const Difficulty& difficulty)
		: observer_(observer),
		  level_source_(),
		  world_(std::make_unique<GameWorld>(
			  observer, difficulty, CreateLevel(1, difficulty))),
		  player_controller_(input, observer, *world_) {}

	// Продолжение загруженной игры
	Game(CommandSource& input, GameObserver& observer,
		 std::unique_ptr<GameWorld> world)
		: observer_(observer),
		  level_source_(),
		  world_(std::move(world)),
		  player_controller_(input, observer, *world_) {
		if (!level_source_.HasLevel(world_->GetProgress().level_number)) {
			throw std::invalid_argument("В этом режиме нет такого уровня");
		}
	}

	SessionResult Run() override {
		if (world_->GetPlayer().GetAbilities().GetCount() == 0) {
			player_controller_.ChooseStartingAbility(world_->GetPlayer());
		}
		std::optional<SessionResult> result;
		while (!result.has_value()) {
			world_->BeginTurnIfNeeded();
			result = HandleTurnOutcome(
				player_controller_.TakeTurn(world_->GetPlayer()));
		}
		return *result;
	}

	GameMode GetMode() const override {
		return level_source_.GetMode();
	}

	const GameWorld& GetWorld() const override {
		return *world_;
	}

 private:
	std::unique_ptr<Level> CreateLevel(int level_number,
									   const Difficulty& difficulty) {
		return level_source_.CreateLevel(
			level_number, difficulty.GetLevelParameters(level_number),
			level_random_);
	}

	// Пусто - игра продолжается
	std::optional<SessionResult> HandleTurnOutcome(TurnOutcome outcome) {
		std::optional<SessionResult> result;
		switch (outcome) {
			case TurnOutcome::kSaveRequested:
				result = SessionResult::kSaveRequested;
				break;
			case TurnOutcome::kLoadRequested:
				result = SessionResult::kLoadRequested;
				break;
			case TurnOutcome::kExitToMenu:
				result = SessionResult::kExitToMenu;
				break;
			case TurnOutcome::kFinished:
				world_->FinishRound();
				result = CheckProgress();
				break;
		}
		return result;
	}

	std::optional<SessionResult> CheckProgress() {
		std::optional<SessionResult> result;
		WorldStatus status = world_->GetStatus();
		if (status == WorldStatus::kPlayerDestroyed) {
			result = SessionResult::kLost;
		} else if (status == WorldStatus::kLevelCleared) {
			int next_level = world_->GetProgress().level_number + 1;
			observer_.OnEvent(GameEvent(
				EventCategory::kGameInfo,
				"Уровень " + std::to_string(next_level - 1) + " пройден"));
			if (level_source_.HasLevel(next_level)) {
				world_->EnterLevel(CreateLevel(next_level, world_->GetDifficulty()));
			} else {
				result = SessionResult::kWon;
			}
		}
		return result;
	}

	GameObserver& observer_;
	RandomGenerator level_random_;
	LevelSource level_source_;
	std::unique_ptr<GameWorld> world_;
	PlayerController player_controller_;
};

#endif  // GAME_H_
