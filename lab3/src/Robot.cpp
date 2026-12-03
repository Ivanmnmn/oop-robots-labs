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
	  movement_points_left_(0),
	  pending_rank_rewards_(0) {
	if (max_health_ <= 0 || attack_ < 0 || max_energy_ < 0 ||
		experience_for_rank_ <= 0 || speed_ <= 0 || vision_radius_ < 0 ||
		config.inventory_capacity < 0) {
		throw std::invalid_argument("Некорректные характеристики робота");
	}
	if (config.starting_rank < 1 || config.starting_rank > kMaxStartingRank) {
		throw std::invalid_argument("Некорректный начальный ранг робота");
	}
	if (config.inventory_capacity > 0) {
		inventory_.emplace(config.inventory_capacity);
	}
	while (rank_ < config.starting_rank) {
		RankUp();
	}
	// Начальный ранг - это не повышение в игре: наград за него нет,
	// и робот появляется с полным здоровьем
	pending_rank_rewards_ = 0;
	health_ = max_health_;
}

Robot::Robot(Team team, const RobotStats& stats, int inventory_capacity)
	: team_(team),
	  max_health_(stats.max_health),
	  health_(stats.health),
	  attack_(stats.attack),
	  max_energy_(stats.max_energy),
	  energy_(stats.energy),
	  experience_(stats.experience),
	  experience_for_rank_(stats.experience_for_rank),
	  rank_(stats.rank),
	  speed_(stats.speed),
	  vision_radius_(stats.vision_radius),
	  movement_points_left_(stats.movement_points_left),
	  pending_rank_rewards_(stats.pending_rank_rewards) {
	CheckStats();
	if (inventory_capacity < 0) {
		throw std::invalid_argument("Некорректная вместимость инвентаря");
	}
	if (inventory_capacity > 0) {
		inventory_.emplace(inventory_capacity);
	}
}

RobotStats Robot::GetStats() const {
	return RobotStats{max_health_, health_,     attack_,
					  max_energy_, energy_,     experience_,
					  experience_for_rank_,     rank_,
					  speed_,      vision_radius_,
					  movement_points_left_,    pending_rank_rewards_};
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
	return attack_ + statuses_.GetAttackBonus();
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

bool Robot::IsOnField() const {
	return position_.has_value();
}

const Position& Robot::GetPosition() const {
	if (!position_.has_value()) {
		throw std::logic_error("Робот не стоит на поле");
	}
	return *position_;
}

void Robot::TakeDamage(int amount) {
	CheckAmount(amount);
	int health_damage = statuses_.AbsorbDamage(amount);
	health_ = std::max(0, health_ - health_damage);
}

void Robot::RestoreHealth(int amount) {
	CheckAmount(amount);
	if (!IsAlive()) {
		return;
	}
	health_ = std::min(max_health_, health_ + amount);
}

void Robot::IncreaseMaxHealth(int amount) {
	CheckAmount(amount);
	max_health_ += amount;
}

void Robot::IncreaseAttack(int amount) {
	CheckAmount(amount);
	attack_ += amount;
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

void Robot::IncreaseMaxEnergy(int amount) {
	CheckAmount(amount);
	max_energy_ += amount;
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
	TakeDamage(statuses_.ProcessTurnEnd());
	RestoreEnergy(kEnergyRegenPerTurn);
	FinishMovement();
}

bool Robot::InteractWith(Robot& other) {
	if (!SpendEnergy(kInteractionEnergyCost)) {
		return false;
	}
	if (IsEnemyOf(other)) {
		Strike(other, GetAttack());
	} else {
		other.RestoreHealth(kHealAmount);
	}
	return true;
}

void Robot::Strike(Robot& target, int damage) {
	if (!target.IsAlive()) {
		return;
	}
	target.TakeDamage(damage);
	AddExperience(target.IsAlive() ? kExperiencePerHit : kExperiencePerKill);
}

void Robot::PrepareForNewLevel(bool keep_statuses) {
	energy_ = max_energy_;
	movement_points_left_ = 0;
	if (!keep_statuses) {
		statuses_.Clear();
	}
}

void Robot::ApplyStatus(std::unique_ptr<Status> status) {
	if (status == nullptr) {
		throw std::invalid_argument("Пустой статус");
	}
	status->OnApplied(*this);
	statuses_.Add(std::move(status));
}

const StatusContainer& Robot::GetStatuses() const {
	return statuses_;
}

bool Robot::CanMove() const {
	return !statuses_.BlocksMovement();
}

bool Robot::TryConsumeAbilityBlock() {
	return statuses_.TryConsumeAbilityBlock();
}

AbilitySet& Robot::GetAbilities() {
	return abilities_;
}

const AbilitySet& Robot::GetAbilities() const {
	return abilities_;
}

bool Robot::HasInventory() const {
	return inventory_.has_value();
}

Inventory& Robot::GetInventory() {
	CheckInventory();
	return *inventory_;
}

const Inventory& Robot::GetInventory() const {
	CheckInventory();
	return *inventory_;
}

bool Robot::TakeRankReward() {
	if (pending_rank_rewards_ == 0) {
		return false;
	}
	--pending_rank_rewards_;
	return true;
}

void Robot::CheckAmount(int amount) const {
	if (amount < 0) {
		throw std::invalid_argument("Значение не может быть отрицательным");
	}
}

void Robot::CheckStats() const {
	bool is_valid =
		max_health_ > 0 && health_ > 0 && health_ <= max_health_ &&
		attack_ >= 0 && max_energy_ >= 0 && energy_ >= 0 &&
		energy_ <= max_energy_ && experience_for_rank_ > 0 && experience_ >= 0 &&
		experience_ < experience_for_rank_ && rank_ >= 1 && speed_ > 0 &&
		vision_radius_ >= 0 && movement_points_left_ >= 0 &&
		movement_points_left_ <= speed_ && pending_rank_rewards_ >= 0 &&
		pending_rank_rewards_ < rank_;
	if (!is_valid) {
		throw std::invalid_argument("Некорректные характеристики робота");
	}
}

void Robot::CheckInventory() const {
	if (!HasInventory()) {
		throw std::logic_error("У этого робота нет инвентаря");
	}
}

void Robot::SetPosition(const Position& position) {
	position_ = position;
}

void Robot::ClearPosition() {
	position_.reset();
}

void Robot::RankUp() {
	++rank_;
	IncreaseMaxHealth(kHealthPerRank);
	RestoreHealth(kHealthPerRank);
	IncreaseAttack(kAttackPerRank);
	IncreaseMaxEnergy(kEnergyPerRank);
	experience_for_rank_ += experience_for_rank_ / 2;
	++pending_rank_rewards_;
}
