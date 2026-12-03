#include "Difficulty.h"

#include <algorithm>
#include <stdexcept>
#include <utility>

Difficulty::Difficulty(DifficultyLevel level, RandomGenerator& random)
	: level_(level) {
	std::vector<DifficultyModifier> candidates = {
		DifficultyModifier::kSingleAbilityPerTurn,
		DifficultyModifier::kRandomStatusEachTurn,
		DifficultyModifier::kStatusesPersist, DifficultyModifier::kNoUpgrades};
	for (int chosen = 0; chosen < GetModifierCount(); ++chosen) {
		int index = random.GetNumber(0, static_cast<int>(candidates.size()) - 1);
		modifiers_.push_back(candidates[static_cast<std::size_t>(index)]);
		candidates.erase(candidates.begin() + index);
	}
}

Difficulty::Difficulty(DifficultyLevel level,
					   std::vector<DifficultyModifier> modifiers)
	: level_(level), modifiers_(std::move(modifiers)) {
	CheckModifiers();
}

DifficultyLevel Difficulty::GetLevel() const {
	return level_;
}

std::string Difficulty::GetName() const {
	switch (level_) {
		case DifficultyLevel::kEasy:
			return "лёгкая";
		case DifficultyLevel::kNormal:
			return "средняя";
		case DifficultyLevel::kHard:
			return "сложная";
	}
	return "?";
}

const std::vector<DifficultyModifier>& Difficulty::GetModifiers() const {
	return modifiers_;
}

bool Difficulty::HasModifier(DifficultyModifier modifier) const {
	return std::find(modifiers_.begin(), modifiers_.end(), modifier) !=
		   modifiers_.end();
}

std::vector<std::string> Difficulty::DescribeModifiers() const {
	std::vector<std::string> descriptions;
	for (DifficultyModifier modifier : modifiers_) {
		switch (modifier) {
			case DifficultyModifier::kSingleAbilityPerTurn:
				descriptions.push_back("только 1 способность 1 раз за ход");
				break;
			case DifficultyModifier::kRandomStatusEachTurn:
				descriptions.push_back("каждый ход на игрока случайный статус");
				break;
			case DifficultyModifier::kStatusesPersist:
				descriptions.push_back("статусы не снимаются между уровнями");
				break;
			case DifficultyModifier::kNoUpgrades:
				descriptions.push_back("нельзя улучшать способности");
				break;
		}
	}
	return descriptions;
}

LevelParameters Difficulty::GetLevelParameters(int level_number) const {
	if (level_number < 1) {
		throw std::invalid_argument("Номер уровня начинается с 1");
	}
	int growth = level_number - 1;
	LevelParameters parameters;
	parameters.row_count = std::min(kBaseFieldSize + growth, kMaxFieldSize);
	parameters.column_count = std::min(kBaseFieldSize + 3 + growth, kMaxFieldSize);
	parameters.enemy_config.max_health = 40;
	parameters.enemy_config.attack = 8;
	parameters.enemy_config.max_energy = 30;
	parameters.enemy_config.experience_for_rank = 20;
	parameters.enemy_config.speed = 2;
	parameters.enemy_config.vision_radius = 4;
	parameters.enemy_config.inventory_capacity = 0;
	// Каждый уровень и каждая ступень сложности поднимают ранг врагов
	parameters.enemy_config.starting_rank = 1 + growth + GetEnemyRankBonus();
	parameters.factory_count =
		std::min(1 + level_number / kLevelsPerExtraFactory + 1, kMaxFactoryCount);
	parameters.factory_spawn_interval =
		std::max(kBaseSpawnInterval - growth, kMinSpawnInterval);
	parameters.initial_enemy_count = 1 + level_number / 2;
	parameters.extra_status_chance_percent = growth * kStatusChancePerLevel;
	return parameters;
}

int Difficulty::GetModifierCount() const {
	switch (level_) {
		case DifficultyLevel::kEasy:
			return 0;
		case DifficultyLevel::kNormal:
			return 1;
		case DifficultyLevel::kHard:
			return 2;
	}
	return 0;
}

int Difficulty::GetEnemyRankBonus() const {
	// Ступень сложности по порядку: лёгкая 0, средняя 1, сложная 2
	return static_cast<int>(level_);
}

void Difficulty::CheckModifiers() const {
	for (std::size_t index = 0; index < modifiers_.size(); ++index) {
		int value = static_cast<int>(modifiers_[index]);
		bool is_repeated =
			std::count(modifiers_.begin(), modifiers_.end(), modifiers_[index]) > 1;
		if (value < 0 || value >= kModifierCount || is_repeated) {
			throw std::invalid_argument("Некорректный набор модификаторов сложности");
		}
	}
	if (static_cast<int>(modifiers_.size()) != GetModifierCount()) {
		throw std::invalid_argument("Число модификаторов не совпадает со сложностью");
	}
}
