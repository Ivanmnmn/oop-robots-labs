#ifndef GAME_MESSAGES_H_
#define GAME_MESSAGES_H_

#include <string>

#include "AbilityResult.h"
#include "MoveResult.h"
#include "Position.h"
#include "Robot.h"

// Тексты событий игры
class GameMessages {
 public:
	std::string DescribeTeam(const Robot& robot) const;
	std::string DescribePosition(const Position& position) const;
	std::string DescribeMove(const Robot& robot, const Position& from,
							 MoveResult result) const;
	// from - клетка, с которой робот применял способность
	std::string DescribeAbility(const Robot& robot, const Position& from,
								const std::string& ability_name,
								const Position& target, AbilityResult result) const;
	bool IsMoveError(MoveResult result) const;
};

#endif  // GAME_MESSAGES_H_
