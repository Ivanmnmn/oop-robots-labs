#include "EndlessLevelSource.h"

GameMode EndlessLevelSource::GetMode() const {
	return GameMode::kEndless;
}

bool EndlessLevelSource::HasLevel(int level_number) const {
	return level_number >= 1;
}

std::unique_ptr<Level> EndlessLevelSource::CreateLevel(
	int /*level_number*/, const LevelParameters& parameters,
	RandomGenerator& random) const {
	return generator_.Generate(parameters, random);
}
