#ifndef PLAYER_CONTROLLER_H_
#define PLAYER_CONTROLLER_H_

#include <optional>
#include <vector>

#include "ChoiceDialog.h"
#include "Command.h"
#include "CommandSource.h"
#include "GameMessages.h"
#include "GameObserver.h"
#include "GameWorld.h"
#include "RankReward.h"
#include "Robot.h"
#include "RobotController.h"

// Управление роботом игрока: получает команды из источника команд и выполняет
// их в мире
class PlayerController : public RobotController {
 public:
	PlayerController(CommandSource& input, GameObserver& observer,
					 GameWorld& world);

	// Команды выполняются, пока игрок не завершит ход, у него не кончатся
	// действия или он не попросит сохраниться/загрузиться/выйти
	TurnOutcome TakeTurn(Robot& robot) override;
	void ChooseStartingAbility(Robot& robot);

 private:
	// Пусто - ход продолжается
	std::optional<TurnOutcome> Execute(Robot& robot, const Command& command);
	void Move(Robot& robot, Direction direction);
	void UseAbility(Robot& robot, int slot);
	void UseItem(Robot& robot, int slot);
	void OfferRankRewards(Robot& robot);
	std::vector<RankReward> CollectRankRewards(const Robot& robot) const;
	void ApplyRankReward(Robot& robot, const RankReward& reward);
	bool CanContinueTurn(const Robot& robot) const;
	void Report(EventCategory category, const std::string& message);

	CommandSource& input_;
	GameObserver& observer_;
	GameWorld& world_;
	ChoiceDialog choice_dialog_;
	GameMessages messages_;
};

#endif  // PLAYER_CONTROLLER_H_
