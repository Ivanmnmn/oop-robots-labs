#ifndef ROBOT_H_
#define ROBOT_H_

#include <memory>
#include <optional>

#include "AbilitySet.h"
#include "Inventory.h"
#include "Position.h"
#include "RobotConfig.h"
#include "RobotStats.h"
#include "Status.h"
#include "StatusContainer.h"
#include "Team.h"

class Robot {
 public:
	Robot(Team team, const RobotConfig& config);
	// Восстановление сохранённого робота
	Robot(Team team, const RobotStats& stats, int inventory_capacity);

	RobotStats GetStats() const;

	Team GetTeam() const;
	bool IsEnemyOf(const Robot& other) const;
	bool IsAlive() const;

	int GetHealth() const;
	int GetMaxHealth() const;
	// Атака с учётом временных бонусов от статусов
	int GetAttack() const;
	int GetEnergy() const;
	int GetMaxEnergy() const;
	int GetExperience() const;
	int GetExperienceForRank() const;
	int GetRank() const;
	int GetSpeed() const;
	int GetVisionRadius() const;
	int GetMovementPointsLeft() const;
	bool HasMovementPoints() const;

	// Клетка, на которой стоит робот
	bool IsOnField() const;
	const Position& GetPosition() const;

	// Урон сначала поглощают статусы (щит), остаток идёт по здоровью
	void TakeDamage(int amount);
	void RestoreHealth(int amount);
	void IncreaseMaxHealth(int amount);
	void IncreaseAttack(int amount);
	bool SpendEnergy(int amount);
	void RestoreEnergy(int amount);
	void IncreaseMaxEnergy(int amount);
	void AddExperience(int amount);

	void StartTurn();
	// false, если очков хода меньше, чем нужно (аналогично SpendEnergy).
	bool SpendMovementPoints(int amount);
	void FinishMovement();
	// Конец хода: статусы отсчитывают ход и наносят свой урон,
	// восстанавливается часть энергии
	void EndTurn();

	// Враг получает урон, союзник лечится
	bool InteractWith(Robot& other);
	// Нанести урон другому роботу и получить за это опыт
	void Strike(Robot& target, int damage);

	// Переход на новый уровень: энергия восстанавливается полностью,
	// статусы снимаются (если не сказано их оставить)
	void PrepareForNewLevel(bool keep_statuses);

	void ApplyStatus(std::unique_ptr<Status> status);
	const StatusContainer& GetStatuses() const;
	bool CanMove() const;
	// Попытка применить способность снимает перегрузку
	bool TryConsumeAbilityBlock();

	AbilitySet& GetAbilities();
	const AbilitySet& GetAbilities() const;

	bool HasInventory() const;
	Inventory& GetInventory();
	const Inventory& GetInventory() const;

	// Каждое повышение ранга даёт награду (новая способность или улучшение),
	// которую выбирают снаружи
	bool TakeRankReward();

 private:
	friend class Field;

	static constexpr int kInteractionEnergyCost = 10;
	static constexpr int kHealAmount = 10;
	static constexpr int kEnergyRegenPerTurn = 5;
	static constexpr int kExperiencePerHit = 5;
	static constexpr int kExperiencePerKill = 15;
	static constexpr int kHealthPerRank = 10;
	static constexpr int kAttackPerRank = 2;
	static constexpr int kEnergyPerRank = 5;

	static constexpr int kMaxStartingRank = 50;

	void CheckAmount(int amount) const;
	void CheckStats() const;
	void CheckInventory() const;
	void RankUp();
	void SetPosition(const Position& position);
	void ClearPosition();

	Team team_;
	int max_health_;
	int health_;
	int attack_;
	int max_energy_;
	int energy_;
	int experience_;
	int experience_for_rank_;
	int rank_;
	int speed_;
	int vision_radius_;
	int movement_points_left_;
	int pending_rank_rewards_;
	StatusContainer statuses_;
	AbilitySet abilities_;
	std::optional<Inventory> inventory_;
	std::optional<Position> position_;
};

#endif  // ROBOT_H_
