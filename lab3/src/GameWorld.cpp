#include "GameWorld.h"

#include <stdexcept>
#include <utility>

GameWorld::GameWorld(GameEventListener& events, const Difficulty& difficulty,
					 std::unique_ptr<Level> first_level)
	: events_(events),
	  difficulty_(difficulty),
	  player_(std::make_shared<Robot>(Team::kPlayer, CreatePlayerConfig())),
	  level_(std::move(first_level)),
	  progress_{1, 0, false, 0} {
	if (level_ == nullptr) {
		throw std::invalid_argument("Игра не может начаться без уровня");
	}
	if (!level_->GetField().PlaceRobot(player_, level_->GetPlayerStart())) {
		throw std::runtime_error("Не удалось поставить робота игрока на старт");
	}
	AttachToLevel();
}

GameWorld::GameWorld(GameEventListener& events, const Difficulty& difficulty,
					 std::shared_ptr<Robot> player, std::unique_ptr<Level> level,
					 const Position& player_position, const WorldProgress& progress,
					 const std::vector<Position>& known_impassable)
	: events_(events),
	  difficulty_(difficulty),
	  player_(std::move(player)),
	  level_(std::move(level)),
	  progress_(progress) {
	if (player_ == nullptr || player_->GetTeam() != Team::kPlayer ||
		level_ == nullptr) {
		throw std::invalid_argument("Неполное состояние игры");
	}
	if (progress_.level_number < 1 || progress_.turn_number < 0 ||
		progress_.abilities_used_this_turn < 0) {
		throw std::invalid_argument("Некорректный номер уровня или хода");
	}
	if (!level_->GetField().PlaceRobot(player_, player_position)) {
		throw std::invalid_argument("Робот игрока стоит на недоступной клетке");
	}
	AttachToLevel();
	for (const Position& position : known_impassable) {
		visibility_->MarkKnownImpassable(position);
	}
}

Robot& GameWorld::GetPlayer() {
	return *player_;
}

const Robot& GameWorld::GetPlayer() const {
	return *player_;
}

const Level& GameWorld::GetLevel() const {
	return *level_;
}

const VisibilityTracker& GameWorld::GetVisibility() const {
	return *visibility_;
}

const Difficulty& GameWorld::GetDifficulty() const {
	return difficulty_;
}

const WorldProgress& GameWorld::GetProgress() const {
	return progress_;
}

RobotMover& GameWorld::GetMover() {
	return *mover_;
}

AbilityCaster& GameWorld::GetCaster() {
	return *caster_;
}

const AbilityFactory& GameWorld::GetAbilityFactory() const {
	return ability_factory_;
}

GameEventListener& GameWorld::GetEvents() {
	return events_;
}

void GameWorld::BeginTurnIfNeeded() {
	if (progress_.is_turn_started) {
		return;
	}
	++progress_.turn_number;
	progress_.is_turn_started = true;
	progress_.abilities_used_this_turn = 0;
	player_->StartTurn();
	if (difficulty_.HasModifier(DifficultyModifier::kRandomStatusEachTurn)) {
		ApplyRandomStatusToPlayer();
	}
}

void GameWorld::Refresh() {
	RemoveDestroyedEnemies();
	visibility_->Update(player_->GetPosition(), player_->GetVisionRadius());
}

bool GameWorld::CanUseAbilityThisTurn() const {
	return !difficulty_.HasModifier(DifficultyModifier::kSingleAbilityPerTurn) ||
		   progress_.abilities_used_this_turn < kMaxAbilitiesWithModifier;
}

void GameWorld::RegisterAbilityUse() {
	++progress_.abilities_used_this_turn;
}

void GameWorld::FinishRound() {
	RemoveDestroyedEnemies();
	const std::vector<std::shared_ptr<Robot>>& enemies = level_->GetEnemies();
	for (std::size_t index = 0; index < enemies.size() && player_->IsAlive();
		 ++index) {
		enemies[index]->StartTurn();
		enemy_controller_->TakeTurn(*enemies[index]);
	}
	if (player_->IsAlive()) {
		player_->EndTurn();
		for (const std::shared_ptr<Robot>& enemy : level_->GetEnemies()) {
			enemy->EndTurn();
		}
		RemoveDestroyedEnemies();
		int spawned_count = level_->AdvanceFactories(enemy_creator_, random_);
		if (spawned_count > 0) {
			ReportGameInfo("Заводы создали новых врагов: " +
						   std::to_string(spawned_count));
		}
	}
	progress_.is_turn_started = false;
}

WorldStatus GameWorld::GetStatus() const {
	if (!player_->IsAlive()) {
		return WorldStatus::kPlayerDestroyed;
	}
	if (level_->GetEnemies().empty()) {
		return WorldStatus::kLevelCleared;
	}
	return WorldStatus::kRunning;
}

void GameWorld::EnterLevel(std::unique_ptr<Level> next_level) {
	if (next_level == nullptr) {
		throw std::invalid_argument("Пустой уровень");
	}
	// Проверка до любых изменений: если старт занят, мир остаётся прежним
	if (!next_level->GetField().CanStandAt(next_level->GetPlayerStart())) {
		throw std::runtime_error("Стартовая клетка нового уровня недоступна");
	}
	level_->GetField().RemoveRobot(*player_);
	player_->PrepareForNewLevel(
		difficulty_.HasModifier(DifficultyModifier::kStatusesPersist));
	// Старый уровень живёт до конца метода: mover_, caster_ и контроллер
	// врагов ссылаются на его поле, пока AttachToLevel не создаст новые
	std::unique_ptr<Level> previous_level = std::move(level_);
	level_ = std::move(next_level);
	level_->GetField().PlaceRobot(player_, level_->GetPlayerStart());
	AttachToLevel();
	++progress_.level_number;
	progress_.is_turn_started = false;
	ReportGameInfo("Переход на уровень " + std::to_string(progress_.level_number) +
				   ": энергия восстановлена, статусы " +
				   (difficulty_.HasModifier(DifficultyModifier::kStatusesPersist)
						? "сохранены"
						: "сняты"));
}

RobotConfig GameWorld::CreatePlayerConfig() const {
	RobotConfig config;
	config.max_health = 100;
	config.attack = 15;
	config.max_energy = 40;
	config.experience_for_rank = 30;
	config.speed = 3;
	config.vision_radius = 4;
	config.inventory_capacity = 5;
	config.starting_rank = 1;
	return config;
}

void GameWorld::AttachToLevel() {
	Field& field = level_->GetField();
	enemy_controller_.reset();
	caster_.reset();
	mover_.reset();
	visibility_ = std::make_unique<VisibilityTracker>(field);
	mover_ = std::make_unique<RobotMover>(field, random_);
	caster_ = std::make_unique<AbilityCaster>(field, *mover_);
	enemy_controller_ = std::make_unique<EnemyController>(*mover_, *caster_, field,
														  random_, events_);
	visibility_->Update(player_->GetPosition(), player_->GetVisionRadius());
}

void GameWorld::ApplyRandomStatusToPlayer() {
	std::vector<StatusType> types = status_factory_.GetRandomizableTypes();
	StatusType type =
		types[static_cast<std::size_t>(random_.GetNumber(0, static_cast<int>(types.size()) - 1))];
	std::unique_ptr<Status> status =
		status_factory_.Create(type, status_factory_.GetDefaultAmount(type));
	ReportGameInfo("Модификатор сложности: на игрока наложен статус \"" +
				   status->GetName() + "\"");
	player_->ApplyStatus(std::move(status));
}

void GameWorld::RemoveDestroyedEnemies() {
	int removed_count = level_->RemoveDestroyedEnemies();
	if (removed_count > 0) {
		ReportGameInfo("Уничтожено врагов: " + std::to_string(removed_count));
	}
}

void GameWorld::ReportGameInfo(const std::string& message) {
	events_.OnEvent(GameEvent(EventCategory::kGameInfo, message));
}
