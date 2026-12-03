// Автоматическая проверка требований лабораторной №2. В проект игры не входит.
// Сборка из папки lab2:
//   g++ -std=c++17 -Isrc -o requirements_test tests/RequirementsTest.cpp <все .cpp из src, кроме main.cpp>
// Если все проверки прошли, в конце выводится ALL OK.
#include <cassert>
#include <iostream>
#include <map>
#include <memory>
#include <sstream>
#include <type_traits>

#include "AbilityCaster.h"
#include "AbilityFactory.h"
#include "AttackBooster.h"
#include "AttackBoostStatus.h"
#include "BurningStatus.h"
#include "CellStatusGenerator.h"
#include "ConsoleRenderer.h"
#include "EnergyCell.h"
#include "ItemPickupStatus.h"
#include "OverloadStatus.h"
#include "RepairKit.h"
#include "ShieldStatus.h"
#include "SlowStatus.h"
#include "VisibilityTracker.h"

static_assert(std::is_abstract<Ability>::value, "Ability must be abstract");
static_assert(sizeof(Ability) == sizeof(void*), "Ability stores nothing but vptr");
static_assert(std::is_abstract<Status>::value, "Status must be abstract");
static_assert(sizeof(Status) == sizeof(void*), "Status stores nothing but vptr");

RobotConfig Config(int health, int attack, int energy, int inventory) {
	return RobotConfig{health, attack, energy, 30, 3, 4, inventory};
}

struct World {
	RandomGenerator random;
	Field field{10, 10};
	RobotMover mover{field, random};
	AbilityCaster caster{field, mover};
	AbilityFactory factory;
	std::shared_ptr<Robot> Place(Team team, Position position, int health = 100,
	                             int attack = 10, int energy = 100, int inventory = 0) {
		auto robot = std::make_shared<Robot>(team, Config(health, attack, energy, inventory));
		assert(field.PlaceRobot(robot, position));
		return robot;
	}
	int Give(Robot& robot, AbilityType type) {
		robot.GetAbilities().Add(factory.Create(type));
		return robot.GetAbilities().GetCount() - 1;
	}
};

int main() {
	// --- Удар вокруг: всем в радиусе 1, перегрузка, улучшение радиуса
	{
		World w;
		auto player = w.Place(Team::kPlayer, Position(5, 5), 100, 10);
		auto near1 = w.Place(Team::kEnemy, Position(4, 4));
		auto near2 = w.Place(Team::kEnemy, Position(5, 6));
		auto far = w.Place(Team::kEnemy, Position(5, 7));
		int slot = w.Give(*player, AbilityType::kAreaStrike);
		assert(w.caster.Cast(*player, slot, Position(5, 5)) == AbilityResult::kUsed);
		assert(near1->GetHealth() == 90 && near2->GetHealth() == 90 && far->GetHealth() == 100);
		assert(near1->GetStatuses().GetAll().size() == 1 &&
		       near1->GetStatuses().GetAll()[0]->GetType() == StatusType::kOverload);
		player->GetAbilities().Get(slot).Upgrade();
		w.caster.Cast(*player, slot, Position(5, 5));
		assert(far->GetHealth() == 90);
		std::cout << "AreaStrike ok\n";
	}
	// --- Дальний удар: радиус 3, горение, улучшение урона
	{
		World w;
		auto player = w.Place(Team::kPlayer, Position(0, 0));
		auto target = w.Place(Team::kEnemy, Position(3, 3), 100);
		auto too_far = w.Place(Team::kEnemy, Position(4, 0), 100);
		int slot = w.Give(*player, AbilityType::kRangedStrike);
		assert(w.caster.Cast(*player, slot, Position(4, 0)) == AbilityResult::kInvalidTarget);
		assert(w.caster.Cast(*player, slot, Position(2, 2)) == AbilityResult::kInvalidTarget);
		assert(w.caster.Cast(*player, slot, Position(3, 3)) == AbilityResult::kUsed);
		assert(target->GetHealth() == 88);
		assert(target->GetStatuses().GetAll()[0]->GetType() == StatusType::kBurning);
		player->GetAbilities().Get(slot).Upgrade();
		w.caster.Cast(*player, slot, Position(3, 3));
		assert(target->GetHealth() == 88 - 18);
		assert(target->GetStatuses().GetAll()[0]->GetAmount() == 6);  // горение продлено
		std::cout << "RangedStrike ok\n";
	}
	// --- Лечение: фиксированное, излишек в щит, улучшение
	{
		World w;
		auto player = w.Place(Team::kPlayer, Position(0, 0), 100);
		int slot = w.Give(*player, AbilityType::kHealing);
		player->TakeDamage(30);
		w.caster.Cast(*player, slot, Position(0, 0));
		assert(player->GetHealth() == 90 && player->GetStatuses().GetAll().empty());
		w.caster.Cast(*player, slot, Position(0, 0));
		assert(player->GetHealth() == 100);
		assert(player->GetStatuses().GetAll()[0]->GetType() == StatusType::kShield);
		assert(player->GetStatuses().GetAll()[0]->GetAmount() == 10);
		player->GetAbilities().Get(slot).Upgrade();
		player->TakeDamage(50);  // 10 в щит, 40 по здоровью
		assert(player->GetHealth() == 60);
		w.caster.Cast(*player, slot, Position(0, 0));
		assert(player->GetHealth() == 90);
		std::cout << "Healing ok\n";
	}
	// --- Телепортация: радиус 5, проходимая и свободная, улучшение снижает цену
	{
		World w;
		auto player = w.Place(Team::kPlayer, Position(0, 0), 100, 10, 100);
		auto blocker = w.Place(Team::kEnemy, Position(2, 2));
		w.field.SetPassable(Position(3, 3), false);
		int slot = w.Give(*player, AbilityType::kTeleportation);
		assert(w.caster.Cast(*player, slot, Position(6, 0)) == AbilityResult::kInvalidTarget);
		assert(w.caster.Cast(*player, slot, Position(2, 2)) == AbilityResult::kInvalidTarget);
		assert(w.caster.Cast(*player, slot, Position(3, 3)) == AbilityResult::kInvalidTarget);
		assert(w.caster.Cast(*player, slot, Position(5, 5)) == AbilityResult::kUsed);
		assert(w.field.FindRobotPosition(*player) == Position(5, 5));
		assert(player->GetEnergy() == 85);
		assert(player->GetAbilities().Get(slot).GetEnergyCost() == 15);
		player->GetAbilities().Get(slot).Upgrade();
		assert(player->GetAbilities().Get(slot).GetEnergyCost() == 12);
		std::cout << "Teleportation ok\n";
	}
	// --- Энергия: много раз за ход, пока есть энергия
	{
		World w;
		auto player = w.Place(Team::kPlayer, Position(0, 0), 100, 10, 25);
		int slot = w.Give(*player, AbilityType::kHealing);
		assert(w.caster.Cast(*player, slot, Position(0, 0)) == AbilityResult::kUsed);
		assert(w.caster.Cast(*player, slot, Position(0, 0)) == AbilityResult::kUsed);
		assert(w.caster.Cast(*player, slot, Position(0, 0)) == AbilityResult::kNotEnoughEnergy);
		std::cout << "Energy ok\n";
	}
	// --- Замедление: запрет хода, спадает в конце хода, несколько = несколько ходов
	{
		World w;
		auto robot = w.Place(Team::kPlayer, Position(0, 0));
		robot->ApplyStatus(std::make_unique<SlowStatus>());
		robot->ApplyStatus(std::make_unique<SlowStatus>());
		robot->StartTurn();
		assert(w.mover.TryMove(*robot, Direction::kRight) == MoveResult::kSlowed);
		robot->EndTurn();
		robot->StartTurn();
		assert(w.mover.TryMove(*robot, Direction::kRight) == MoveResult::kSlowed);
		robot->EndTurn();
		robot->StartTurn();
		assert(w.mover.TryMove(*robot, Direction::kRight) == MoveResult::kMoved);
		std::cout << "Slow ok\n";
	}
	// --- Перегрузка: блок способности, снимается попыткой, несколько = одна
	{
		World w;
		auto robot = w.Place(Team::kPlayer, Position(0, 0), 100, 10, 50);
		int slot = w.Give(*robot, AbilityType::kHealing);
		robot->ApplyStatus(std::make_unique<OverloadStatus>());
		robot->ApplyStatus(std::make_unique<OverloadStatus>());
		assert(robot->GetStatuses().GetAll().size() == 1);
		assert(w.caster.Cast(*robot, slot, Position(0, 0)) == AbilityResult::kBlockedByOverload);
		assert(robot->GetEnergy() == 50);
		assert(robot->GetStatuses().GetAll().empty());
		assert(w.caster.Cast(*robot, slot, Position(0, 0)) == AbilityResult::kUsed);
		std::cout << "Overload ok\n";
	}
	// --- Горение: урон N ходов, продление
	{
		World w;
		auto robot = w.Place(Team::kEnemy, Position(0, 0), 100);
		robot->ApplyStatus(std::make_unique<BurningStatus>(2));
		robot->ApplyStatus(std::make_unique<BurningStatus>(1));
		for (int turn = 0; turn < 5; ++turn) {
			robot->EndTurn();
		}
		assert(robot->GetHealth() == 100 - 3 * BurningStatus::kDamagePerTurn);
		assert(robot->GetStatuses().GetAll().empty());
		std::cout << "Burning ok\n";
	}
	// --- Щит: блок, спадание с разницей по здоровью, сложение
	{
		World w;
		auto robot = w.Place(Team::kEnemy, Position(0, 0), 100);
		robot->ApplyStatus(std::make_unique<ShieldStatus>(5));
		robot->ApplyStatus(std::make_unique<ShieldStatus>(5));
		robot->TakeDamage(4);
		assert(robot->GetHealth() == 100);
		robot->TakeDamage(10);
		assert(robot->GetHealth() == 96 && robot->GetStatuses().GetAll().empty());
		std::cout << "Shield ok\n";
	}
	// --- Клетки: робот получает все статусы клетки, клетка теряет один
	{
		World w;
		w.field.AddCellStatus(Position(0, 1), std::make_unique<SlowStatus>());
		w.field.AddCellStatus(Position(0, 1), std::make_unique<ShieldStatus>(7));
		auto robot = w.Place(Team::kEnemy, Position(0, 0));
		robot->StartTurn();
		assert(w.mover.TryMove(*robot, Direction::kRight) == MoveResult::kMoved);
		assert(robot->GetStatuses().GetAll().size() == 2);
		assert(w.field.GetCell(Position(0, 1)).GetStatuses().size() == 1);
		assert(w.mover.TryMove(*robot, Direction::kRight) == MoveResult::kSlowed);
		bool thrown = false;
		try {
			w.field.AddCellStatus(Position(0, 1), std::make_unique<OverloadStatus>());
			w.field.AddCellStatus(Position(0, 1), std::make_unique<OverloadStatus>());
		} catch (const std::logic_error&) {
			thrown = true;
		}
		assert(thrown);  // максимум 2 статуса
		std::cout << "Cell statuses ok\n";
	}
	// --- Генерация: 0-2 статуса, чем больше, тем реже
	{
		RandomGenerator random;
		CellStatusGenerator generator(random);
		std::map<std::size_t, int> counts;
		for (int i = 0; i < 20000; ++i) {
			++counts[generator.GenerateForCell().size()];
		}
		assert(counts.size() == 3 && counts[0] > counts[1] && counts[1] > counts[2]);
		std::cout << "Generation ok: " << counts[0] << " / " << counts[1] << " / "
		          << counts[2] << "\n";
	}
	// --- Получение предмета только игроком, предметы инвентаря
	{
		World w;
		auto player = w.Place(Team::kPlayer, Position(0, 0), 100, 10, 40, 5);
		auto enemy = w.Place(Team::kEnemy, Position(9, 9));
		ItemPickupStatus pickup(std::make_unique<RepairKit>());
		player->ApplyStatus(pickup.Clone());
		enemy->ApplyStatus(pickup.Clone());
		player->ApplyStatus(std::make_unique<ItemPickupStatus>(std::make_unique<EnergyCell>()));
		player->ApplyStatus(std::make_unique<ItemPickupStatus>(std::make_unique<AttackBooster>()));
		assert(player->GetInventory().GetItemCount() == 3);
		assert(!enemy->HasInventory() && enemy->GetStatuses().GetAll().empty());
		player->TakeDamage(50);
		player->GetInventory().TakeItem(0)->Use(*player);
		assert(player->GetHealth() == 80);
		player->SpendEnergy(30);
		player->GetInventory().TakeItem(0)->Use(*player);
		assert(player->GetEnergy() == 30);
		player->GetInventory().TakeItem(0)->Use(*player);
		assert(player->GetAttack() == 10 + AttackBoostStatus::kAttackBonus);
		for (int turn = 0; turn < AttackBooster::kBoostTurns; ++turn) {
			player->EndTurn();
		}
		assert(player->GetAttack() == 10 && player->GetInventory().IsEmpty());
		std::cout << "Inventory ok\n";
	}
	// --- Повышение ранга даёт награду; враги - лечение или телепортация
	{
		World w;
		auto player = w.Place(Team::kPlayer, Position(0, 0), 100, 100);
		auto enemy = w.Place(Team::kEnemy, Position(0, 1), 50);
		assert(!player->TakeRankReward());
		player->AddExperience(30);
		assert(player->GetRank() == 2 && player->TakeRankReward() && !player->TakeRankReward());
		std::map<AbilityType, int> enemy_abilities;
		for (int i = 0; i < 200; ++i) {
			++enemy_abilities[w.factory.CreateRandomEnemyAbility(w.random)->GetType()];
		}
		assert(enemy_abilities.size() == 2 && enemy_abilities.count(AbilityType::kHealing) &&
		       enemy_abilities.count(AbilityType::kTeleportation));
		std::cout << "Rank & enemy abilities ok\n";
	}
	// --- Режимы отображения: подсветка цветом
	{
		World w;
		auto player = w.Place(Team::kPlayer, Position(0, 0));
		auto enemy = w.Place(Team::kEnemy, Position(1, 1));
		w.field.SetPassable(Position(2, 2), false);
		w.field.AddCellStatus(Position(0, 2), std::make_unique<SlowStatus>());
		VisibilityTracker tracker(w.field);
		tracker.Update(Position(0, 0), 4);
		std::ostringstream out;
		ConsoleRenderer renderer(out);
		renderer.RenderField(w.field, tracker);
		assert(out.str().find("\033[") == std::string::npos);
		const char* expected[] = {"\033[1;31m E ", "\033[30;43m # ", "\033[30;45m . "};
		for (const char* fragment : expected) {
			renderer.SwitchViewMode();
			out.str("");
			renderer.RenderField(w.field, tracker);
			assert(out.str().find(fragment) != std::string::npos);
		}
		renderer.SwitchViewMode();
		out.str("");
		renderer.RenderField(w.field, tracker);
		assert(out.str().find("\033[") == std::string::npos);
		std::cout << "View modes ok\n";
	}
	std::cout << "ALL OK\n";
	return 0;
}
