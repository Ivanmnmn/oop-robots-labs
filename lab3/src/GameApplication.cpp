#include "GameApplication.h"

#include <stdexcept>
#include <utility>
#include <vector>

GameApplication::GameApplication(CommandSource& input, GameObserver& observer,
								 LogFilter& log_filter)
	: observer_(observer),
	  log_filter_(log_filter),
	  choice_dialog_(input, observer),
	  session_factory_(input, observer),
	  save_manager_(kSavePath) {}

void GameApplication::Run() {
	Report(EventCategory::kProgramInfo, "Программа запущена");
	bool is_running = true;
	while (is_running) {
		std::optional<int> choice = choice_dialog_.Ask(
			"Главное меню",
			{"Новая игра", "Загрузить игру", "Настройки логирования", "Выход"});
		switch (choice.value_or(3)) {
			case 0:
				StartNewGame();
				break;
			case 1:
				LoadFromMenu();
				break;
			case 2:
				ConfigureLogging();
				break;
			default:
				is_running = false;
				break;
		}
	}
	Report(EventCategory::kProgramInfo, "Выход из программы");
}

void GameApplication::StartNewGame() {
	std::optional<GameMode> mode = AskMode();
	std::optional<DifficultyLevel> level;
	if (mode.has_value()) {
		level = AskDifficulty();
	}
	if (!level.has_value()) {
		return;
	}
	Difficulty difficulty(*level, random_);
	std::unique_ptr<GameSession> session;
	try {
		session = session_factory_.CreateNew(*mode, difficulty);
	} catch (const std::exception& error) {
		Report(EventCategory::kProgramError,
			   std::string("Не удалось начать игру: ") + error.what());
		return;
	}
	std::string modifiers;
	for (const std::string& modifier : difficulty.DescribeModifiers()) {
		modifiers += (modifiers.empty() ? "" : ", ") + modifier;
	}
	Report(EventCategory::kProgramInfo,
		   "Новая игра, сложность " + difficulty.GetName() + ", модификаторы: " +
			   (modifiers.empty() ? "нет" : modifiers));
	Play(std::move(session));
}

void GameApplication::LoadFromMenu() {
	std::unique_ptr<GameSession> session = TryLoad();
	if (session != nullptr) {
		Play(std::move(session));
	}
}

void GameApplication::ConfigureLogging() {
	std::vector<EventCategory> categories = {
		EventCategory::kProgramInfo, EventCategory::kGameInfo,
		EventCategory::kProgramError, EventCategory::kGameError};
	bool is_done = false;
	while (!is_done) {
		std::vector<std::string> options;
		for (EventCategory category : categories) {
			options.push_back(log_filter_.GetCategoryName(category) +
							  (log_filter_.IsEnabled(category) ? " [вкл]" : " [выкл]"));
		}
		options.push_back("Готово");
		std::optional<int> choice = choice_dialog_.Ask(
			"Логирование (выберите уровень, чтобы включить или выключить)", options);
		int done_index = static_cast<int>(categories.size());
		is_done = !choice.has_value() || *choice == done_index;
		if (!is_done) {
			log_filter_.Toggle(categories[static_cast<std::size_t>(*choice)]);
		}
	}
}

void GameApplication::Play(std::unique_ptr<GameSession> session) {
	while (session != nullptr) {
		switch (session->Run()) {
			case SessionResult::kSaveRequested:
				Save(*session);
				break;
			case SessionResult::kLoadRequested: {
				std::unique_ptr<GameSession> loaded = TryLoad();
				if (loaded != nullptr) {
					session = std::move(loaded);
				}
				break;
			}
			case SessionResult::kExitToMenu:
				Report(EventCategory::kProgramInfo, "Выход в главное меню");
				session.reset();
				break;
			case SessionResult::kWon:
				Report(EventCategory::kGameInfo, "Победа! Все уровни пройдены");
				session.reset();
				break;
			case SessionResult::kLost:
				Report(EventCategory::kGameInfo, "Робот игрока уничтожен. Поражение");
				session.reset();
				break;
		}
	}
}

void GameApplication::Save(const GameSession& session) {
	try {
		save_manager_.Save(session);
		Report(EventCategory::kProgramInfo,
			   "Игра сохранена в " + save_manager_.GetPath());
	} catch (const std::exception& error) {
		Report(EventCategory::kProgramError,
			   std::string("Не удалось сохранить игру: ") + error.what());
	}
}

std::unique_ptr<GameSession> GameApplication::TryLoad() {
	Report(EventCategory::kProgramInfo,
		   "Попытка загрузки из " + save_manager_.GetPath());
	std::unique_ptr<GameSession> session;
	try {
		session = session_factory_.Restore(save_manager_.Load(observer_));
		Report(EventCategory::kProgramInfo, "Игра загружена");
	} catch (const std::exception& error) {
		Report(EventCategory::kProgramError,
			   std::string("Загрузка невозможна: ") + error.what());
	}
	return session;
}

std::optional<GameMode> GameApplication::AskMode() {
	std::optional<int> choice = choice_dialog_.Ask(
		"Режим игры",
		{"Фиксированные уровни из файла levels.txt",
		 "Случайные уровни (" + std::to_string(SessionFactory::kRandomLevelCount) +
			 " шт.)",
		 "Бесконечный режим", "Назад"});
	std::optional<GameMode> mode;
	if (choice.has_value() && *choice < 3) {
		mode = static_cast<GameMode>(*choice);
	}
	return mode;
}

std::optional<DifficultyLevel> GameApplication::AskDifficulty() {
	std::optional<int> choice = choice_dialog_.Ask(
		"Сложность",
		{"Лёгкая: обычные враги, без модификаторов",
		 "Средняя: враги на ранг сильнее, 1 случайный модификатор",
		 "Сложная: враги на 2 ранга сильнее, 2 случайных модификатора", "Назад"});
	std::optional<DifficultyLevel> level;
	if (choice.has_value() && *choice < 3) {
		level = static_cast<DifficultyLevel>(*choice);
	}
	return level;
}

void GameApplication::Report(EventCategory category, const std::string& message) {
	observer_.OnEvent(GameEvent(category, message));
}
