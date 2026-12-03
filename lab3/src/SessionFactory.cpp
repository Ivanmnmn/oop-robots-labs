#include "SessionFactory.h"

#include <stdexcept>
#include <utility>

#include "EndlessLevelSource.h"
#include "FixedLevelSource.h"
#include "Game.h"
#include "RandomLevelSource.h"

SessionFactory::SessionFactory(CommandSource& input, GameObserver& observer)
	: input_(input), observer_(observer) {}

std::unique_ptr<GameSession> SessionFactory::CreateNew(
	GameMode mode, const Difficulty& difficulty) const {
	switch (mode) {
		case GameMode::kFixedLevels:
			return std::make_unique<Game<FixedLevelSource>>(input_, observer_,
															difficulty);
		case GameMode::kRandomLevels:
			return std::make_unique<Game<RandomLevelSource<kRandomLevelCount>>>(
				input_, observer_, difficulty);
		case GameMode::kEndless:
			return std::make_unique<Game<EndlessLevelSource>>(input_, observer_,
															  difficulty);
	}
	throw std::invalid_argument("Неизвестный режим игры");
}

std::unique_ptr<GameSession> SessionFactory::Restore(LoadedGame loaded) const {
	switch (loaded.mode) {
		case GameMode::kFixedLevels:
			return std::make_unique<Game<FixedLevelSource>>(input_, observer_,
															std::move(loaded.world));
		case GameMode::kRandomLevels:
			return std::make_unique<Game<RandomLevelSource<kRandomLevelCount>>>(
				input_, observer_, std::move(loaded.world));
		case GameMode::kEndless:
			return std::make_unique<Game<EndlessLevelSource>>(input_, observer_,
															  std::move(loaded.world));
	}
	throw std::invalid_argument("Неизвестный режим игры");
}
