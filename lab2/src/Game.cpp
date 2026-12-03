#include "Game.h"

#include <iostream>
#include <stdexcept>

#include "LevelBuilder.h"

Game::Game(int row_count, int column_count)
	: field_(row_count, column_count),
	  visibility_tracker_(field_),
	  mover_(field_, random_),
	  ability_caster_(field_, mover_),
	  enemy_controller_(mover_, ability_caster_, field_, random_),
	  player_input_(std::cin),
	  renderer_(std::cout),
	  player_controller_(player_input_, renderer_, mover_, ability_caster_,
						 ability_factory_, field_),
	  turn_number_(0) {
	Position player_start(kPlayerStartRow, kPlayerStartColumn);
	LevelBuilder level_builder(random_);
	level_builder.FillTerrain(field_, player_start);
	CreatePlayer(player_start);
	factories_ = level_builder.PlaceFactories(field_, kFactoryCount,
											  kFactorySpawnInterval,
											  CreateEnemyConfig(), player_start);
	level_builder.SealUnreachableCells(field_, player_start);
	level_builder.PlaceCellStatuses(field_, player_start);
}

void Game::Run() {
	player_controller_.ChooseStartingAbility(*player_robot_);
	GameStatus status = GameStatus::kRunning;
	while (status == GameStatus::kRunning) {
		status = PlayTurn();
	}
	renderer_.RenderGameResult(status);
}

void Game::CreatePlayer(const Position& start_position) {
	player_robot_ = std::make_shared<Robot>(Team::kPlayer, CreatePlayerConfig());
	if (!field_.PlaceRobot(player_robot_, start_position)) {
		throw std::runtime_error("Не удалось поставить робота игрока на поле");
	}
}

RobotConfig Game::CreatePlayerConfig() const {
	RobotConfig config;
	config.max_health = 100;
	config.attack = 15;
	config.max_energy = 40;
	config.experience_for_rank = 30;
	config.speed = 3;
	config.vision_radius = 4;
	config.inventory_capacity = 5;
	return config;
}

RobotConfig Game::CreateEnemyConfig() const {
	RobotConfig config;
	config.max_health = 40;
	config.attack = 8;
	config.max_energy = 30;
	config.experience_for_rank = 20;
	config.speed = 2;
	config.vision_radius = 4;
	config.inventory_capacity = 0;
	return config;
}

GameStatus Game::PlayTurn() {
	++turn_number_;
	player_robot_->StartTurn();
	if (!ExecutePlayerActions()) {
		return GameStatus::kQuit;
	}
	ExecuteEnemyActions();
	if (!player_robot_->IsAlive()) {
		return GameStatus::kLost;
	}
	FinishTurn();
	// Статусы (горение) в конце хода тоже могут уничтожить робота игрока
	if (!player_robot_->IsAlive()) {
		return GameStatus::kLost;
	}
	if (enemies_.empty()) {
		return GameStatus::kWon;
	}
	return GameStatus::kRunning;
}

bool Game::ExecutePlayerActions() {
	while (true) {
		UpdateVisibility();
		RenderScreen();
		PlayerTurnResult result = player_controller_.ExecuteCommand(*player_robot_);
		RemoveDeadEnemies();
		player_controller_.OfferRankRewards(*player_robot_);
		if (result == PlayerTurnResult::kQuit) {
			return false;
		}
		if (result == PlayerTurnResult::kEndTurn ||
			!player_controller_.CanContinueTurn(*player_robot_)) {
			return true;
		}
	}
}

void Game::ExecuteEnemyActions() {
	for (const std::shared_ptr<Robot>& enemy : enemies_) {
		enemy->StartTurn();
		enemy_controller_.TakeTurn(*enemy, *player_robot_);
		if (!player_robot_->IsAlive()) {
			return;
		}
	}
}

void Game::FinishTurn() {
	player_robot_->EndTurn();
	for (const std::shared_ptr<Robot>& enemy : enemies_) {
		enemy->EndTurn();
	}
	RemoveDeadEnemies();
	UpdateFactories();
}

void Game::UpdateFactories() {
	for (RobotFactory& factory : factories_) {
		factory.AdvanceTurn();
		if (!factory.IsReadyToSpawn()) {
			continue;
		}
		std::optional<Position> free_position =
			field_.FindFreeCellAround(factory.GetTopLeft(), RobotFactory::kSize);
		if (!free_position.has_value()) {
			continue;
		}
		std::shared_ptr<Robot> enemy =
			factory.SpawnRobot(ability_factory_.CreateRandomEnemyAbility(random_));
		if (field_.PlaceRobot(enemy, free_position.value())) {
			enemies_.push_back(std::move(enemy));
		}
	}
}

void Game::RemoveDeadEnemies() {
	for (std::size_t index = 0; index < enemies_.size();) {
		if (enemies_[index]->IsAlive()) {
			++index;
			continue;
		}
		field_.RemoveRobot(*enemies_[index]);
		enemies_.erase(enemies_.begin() + static_cast<std::ptrdiff_t>(index));
	}
}

void Game::UpdateVisibility() {
	visibility_tracker_.Update(field_.FindRobotPosition(*player_robot_),
							   player_robot_->GetVisionRadius());
}

void Game::RenderScreen() const {
	renderer_.RenderField(field_, visibility_tracker_);
	renderer_.RenderStatus(*player_robot_, turn_number_);
}
