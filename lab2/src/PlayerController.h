#ifndef PLAYER_CONTROLLER_H_
#define PLAYER_CONTROLLER_H_

#include <functional>
#include <vector>

#include "AbilityCaster.h"
#include "AbilityFactory.h"
#include "ConsoleRenderer.h"
#include "PlayerInput.h"
#include "PlayerTurnResult.h"
#include "RankReward.h"
#include "Robot.h"
#include "RobotController.h"
#include "RobotMover.h"

// Управление роботом игрока: превращает введённые команды в действия робота,
// а также проводит выбор способностей (в начале игры и при новом ранге).
class PlayerController : public RobotController {
 public:
	// before_command вызывается перед чтением каждой команды, чтобы игра
	// обновила и показала поле
	PlayerController(PlayerInput& input, ConsoleRenderer& renderer,
					 RobotMover& mover, AbilityCaster& caster,
					 const AbilityFactory& ability_factory,
					 std::function<void()> before_command);

	// Команды читаются, пока игрок не завершит ход или у него не кончатся
	// возможные действия
	TurnOutcome TakeTurn(Robot& robot) override;
	void ChooseStartingAbility(Robot& player);

 private:
	// Читает и выполняет одну команду
	PlayerTurnResult ExecuteCommand(Robot& player);
	// Награда за каждое повышение ранга: новая способность или улучшение
	void OfferRankRewards(Robot& player);
	// Есть ли у игрока ещё какие-то действия в этом ходу
	bool CanContinueTurn(const Robot& player) const;
	void UseAbility(Robot& player, int slot);
	void UseItem(Robot& player, int slot);
	std::vector<RankReward> CollectRankRewards(const Robot& player) const;
	void ApplyRankReward(Robot& player, const RankReward& reward);
	// Номер варианта с нуля. Если ввод закончился - первый вариант.
	int ReadChoice(int option_count);

	PlayerInput& input_;
	ConsoleRenderer& renderer_;
	RobotMover& mover_;
	AbilityCaster& caster_;
	const AbilityFactory& ability_factory_;
	std::function<void()> before_command_;
};

#endif  // PLAYER_CONTROLLER_H_
