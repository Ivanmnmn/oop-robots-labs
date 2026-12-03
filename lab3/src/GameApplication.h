#ifndef GAME_APPLICATION_H_
#define GAME_APPLICATION_H_

#include <memory>
#include <optional>
#include <string>

#include "ChoiceDialog.h"
#include "CommandSource.h"
#include "GameObserver.h"
#include "GameSession.h"
#include "LogFilter.h"
#include "RandomGenerator.h"
#include "SaveManager.h"
#include "SessionFactory.h"

// Главное меню, запуск игры, сохранение и загрузка по запросу игрока
class GameApplication {
 public:
	static constexpr const char* kSavePath = "savegame.txt";

	GameApplication(CommandSource& input, GameObserver& observer,
					LogFilter& log_filter);

	void Run();

 private:
	void StartNewGame();
	void LoadFromMenu();
	void ConfigureLogging();
	// Игра идёт, пока не закончится или игрок не выйдет в меню
	void Play(std::unique_ptr<GameSession> session);
	void Save(const GameSession& session);
	// Пусто, если загрузиться не удалось (текущая игра остаётся как была)
	std::unique_ptr<GameSession> TryLoad();
	std::optional<GameMode> AskMode();
	std::optional<DifficultyLevel> AskDifficulty();
	void Report(EventCategory category, const std::string& message);

	GameObserver& observer_;
	LogFilter& log_filter_;
	ChoiceDialog choice_dialog_;
	SessionFactory session_factory_;
	SaveManager save_manager_;
	RandomGenerator random_;
};

#endif  // GAME_APPLICATION_H_
