#ifndef ROBOT_H_
#define ROBOT_H_

#include "RobotConfig.h"
#include "Team.h"

class Robot {
 public:
	Robot(Team team, const RobotConfig& config);

	Team GetTeam() const;
	bool IsEnemyOf(const Robot& other) const;
	bool IsAlive() const;

	int GetHealth() const;
	int GetMaxHealth() const;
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

	void TakeDamage(int amount);
	void RestoreHealth(int amount);
	bool SpendEnergy(int amount);
	void RestoreEnergy(int amount);
	void AddExperience(int amount);

	void StartTurn();
	// false, если очков хода меньше, чем нужно (аналогично SpendEnergy).
	bool SpendMovementPoints(int amount);
	void FinishMovement();
	void EndTurn();

	// Враг получает урон, союзник лечится. false, если не хватило энергии.
	bool InteractWith(Robot& other);

 private:
	static constexpr int kInteractionEnergyCost = 10;
	static constexpr int kHealAmount = 10;
	static constexpr int kEnergyRegenPerTurn = 5;
	static constexpr int kExperiencePerHit = 5;
	static constexpr int kExperiencePerKill = 15;
	static constexpr int kHealthPerRank = 10;
	static constexpr int kAttackPerRank = 2;
	static constexpr int kEnergyPerRank = 5;

	void CheckAmount(int amount) const;
	void RankUp();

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
};

#endif  // ROBOT_H_
