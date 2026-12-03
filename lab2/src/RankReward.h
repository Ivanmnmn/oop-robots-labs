#ifndef RANK_REWARD_H_
#define RANK_REWARD_H_

#include "AbilityType.h"

// Вариант награды за повышение ранга: новая способность (current_level = 0)
// или улучшение уже имеющейся
struct RankReward {
	AbilityType ability_type;
	int current_level;
};

#endif  // RANK_REWARD_H_
