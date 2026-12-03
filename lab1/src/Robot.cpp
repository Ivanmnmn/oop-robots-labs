#include "Robot.h"

#include <algorithm>
#include <stdexcept>

Robot::Robot(Team team, const RobotConfig& config)
	: team_(team),
	  max_health_(config.max_health),
	  health_(config.max_health),
	  attack_(config.attack),
	  max_energy_(config.max_energy),
	  energy_(config.max_energy),
	  experience_(0),
	  experience_for_rank_(config.experience_for_rank),
	  rank_(1),
	  speed_(config.speed),
	  vision_radius_(config.vision_radius),
	  movement_points_left_(0) {
	if (max_health_ <= 0 || attack_ < 0 || max_energy_ < 0 ||
		experience_for_rank_ <= 0 || speed_ <= 0 || vision_radius_ < 0) {
		throw std::invalid_argument("Некорректные характеристики робота");
	}
}

Team Robot::GetTeam() const {
	return team_;
}

bool Robot::IsEnemyOf(const Robot& other) const {
	return team_ != other.team_;
}

bool Robot::IsAlive() const {
	return health_ > 0;
}

int Robot::GetHealth() const {
	return health_;
}

int Robot::GetMaxHealth() const {
	return max_health_;
}

int Robot::GetAttack() const {
	return attack_;
}

int Robot::GetEnergy() const {
	return energy_;
}

int Robot::GetMaxEnergy() const {
	return max_energy_;
}

int Robot::GetExperience() const {
	return experience_;
}

int Robot::GetExperienceForRank() const {
	return experience_for_rank_;
}

int Robot::GetRank() const {
	return rank_;
}

int Robot::GetSpeed() const {
	return speed_;
}

int Robot::GetVisionRadius() const {
	return vision_radius_;
}

int Robot::GetMovementPointsLeft() const {
	return movement_points_left_;
}

bool Robot::HasMovementPoints() const {
	return movement_points_left_ > 0;
}

void Robot::TakeDamage(int amount) {
	CheckAmount(amount);
	health_ = std::max(0, health_ - amount);
}

void Robot::RestoreHealth(int amount) {
	CheckAmount(amount);
	if (!IsAlive()) {
		return;
	}
	health_ = std::min(max_health_, health_ + amount);
}

bool Robot::SpendEnergy(int amount) {
	CheckAmount(amount);
	if (amount > energy_) {
		return false;
	}
	energy_ -= amount;
	return true;
}

void Robot::RestoreEnergy(int amount) {
	CheckAmount(amount);
	energy_ = std::min(max_energy_, energy_ + amount);
}

void Robot::AddExperience(int amount) {
	CheckAmount(amount);
	experience_ += amount;
	while (experience_ >= experience_for_rank_) {
		experience_ -= experience_for_rank_;
		RankUp();
	}
}

void Robot::StartTurn() {
	movement_points_left_ = speed_;
}

bool Robot::SpendMovementPoints(int amount) {
	CheckAmount(amount);
	if (amount > movement_points_left_) {
		return false;
	}
	movement_points_left_ -= amount;
	return true;
}

void Robot::FinishMovement() {
	movement_points_left_ = 0;
}

void Robot::EndTurn() {
	RestoreEnergy(kEnergyRegenPerTurn);
	FinishMovement();
}

bool Robot::InteractWith(Robot& other) {
	if (!SpendEnergy(kInteractionEnergyCost)) {
		return false;
	}
	if (IsEnemyOf(other)) {
		other.TakeDamage(attack_);
		AddExperience(other.IsAlive() ? kExperiencePerHit : kExperiencePerKill);
	} else {
		other.RestoreHealth(kHealAmount);
	}
	return true;
}

void Robot::CheckAmount(int amount) const {
	if (amount < 0) {
		throw std::invalid_argument("Значение не может быть отрицательным");
	}
}

void Robot::RankUp() {
	++rank_;
	max_health_ += kHealthPerRank;
	health_ = std::min(max_health_, health_ + kHealthPerRank);
	attack_ += kAttackPerRank;
	max_energy_ += kEnergyPerRank;
	experience_for_rank_ += experience_for_rank_ / 2;
}
