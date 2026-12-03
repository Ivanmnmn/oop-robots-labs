#include "GameMessages.h"

std::string GameMessages::DescribeTeam(const Robot& robot) const {
	return robot.GetTeam() == Team::kPlayer ? "Игрок" : "Враг";
}

std::string GameMessages::DescribePosition(const Position& position) const {
	return "(" + std::to_string(position.GetRow()) + ", " +
		   std::to_string(position.GetColumn()) + ")";
}

std::string GameMessages::DescribeMove(const Robot& robot, const Position& from,
									   MoveResult result) const {
	std::string text = DescribeTeam(robot) + " " + DescribePosition(from);
	switch (result) {
		case MoveResult::kMoved:
			return text + " переместился на " + DescribePosition(robot.GetPosition());
		case MoveResult::kInteracted:
			return text + " атаковал соседнего робота";
		case MoveResult::kBlocked:
			return text + ": туда пройти нельзя (стена или граница поля)";
		case MoveResult::kNotEnoughMovementPoints:
			return text + ": не хватает очков хода, чтобы зайти на клетку";
		case MoveResult::kSlowed:
			return text + ": замедлен и не может двигаться в этом ходу";
		case MoveResult::kNotEnoughEnergy:
			return text + ": не хватает энергии для атаки";
	}
	return text;
}

std::string GameMessages::DescribeAbility(const Robot& robot, const Position& from,
										  const std::string& ability_name,
										  const Position& target,
										  AbilityResult result) const {
	std::string text = DescribeTeam(robot) + " " + DescribePosition(from) +
					   ", способность \"" +
					   ability_name +
					   "\", цель " + DescribePosition(target);
	switch (result) {
		case AbilityResult::kUsed:
			return text + ": применена";
		case AbilityResult::kNoSuchAbility:
			return "Нет способности с таким номером";
		case AbilityResult::kNotEnoughEnergy:
			return text + ": не хватает энергии";
		case AbilityResult::kInvalidTarget:
			return text + ": неподходящая цель";
		case AbilityResult::kBlockedByOverload:
			return text + ": перегрузка! способность не сработала, перегрузка снята";
	}
	return text;
}

bool GameMessages::IsMoveError(MoveResult result) const {
	return result != MoveResult::kMoved && result != MoveResult::kInteracted;
}
