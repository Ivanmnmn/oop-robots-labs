#include "Game.h"

#include <iostream>
#include <stdexcept>

#include "LevelBuilder.h"

Game::Game(int row_count, int column_count)
	: field_(row_count, column_count),
	  visibility_tracker_(field_),
	  mover_(field_),
	  enemy_controller_(mover_, field_, random_),
	  player_input_(std::cin),
	  renderer_(std::cout),
	  turn_number_(0) {
	Position player_start(kPlayerStartRow, kPlayerStartColumn);
	LevelBuilder level_builder(random_);
	level_builder.FillTerrain(field_);
	CreatePlayer(player_start);
	factories_ = level_builder.PlaceFactories(field_, kFactoryCount,
											  kFactorySpawnInterval,
											  CreateEnemyConfig(), player_start);
	level_builder.SealUnreachableCells(field_, player_start);
}

void Game::Run() {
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
	config.max_energy = 30;
	config.experience_for_rank = 30;
	config.speed = 3;
	config.vision_radius = 4;
	return config;
}

RobotConfig Game::CreateEnemyConfig() const {
	RobotConfig config;
	config.max_health = 40;
	config.attack = 8;
	config.max_energy = 20;
	config.experience_for_rank = 20;
	config.speed = 2;
	config.vision_radius = 3;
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
	if (enemies_.empty()) {
		return GameStatus::kWon;
	}
	return GameStatus::kRunning;
}

bool Game::ExecutePlayerActions() {
	while (player_robot_->HasMovementPoints()) {
		UpdateVisibility();
		RenderScreen();
		PlayerCommand command = player_input_.ReadCommand();
		switch (command) {
			case PlayerCommand::kQuit:
				return false;
			case PlayerCommand::kEndTurn:
				return true;
			case PlayerCommand::kMove:
				MovePlayer();
				break;
			case PlayerCommand::kUnknown:
				renderer_.RenderUnknownCommand();
				break;
		}
	}
	return true;
}

void Game::MovePlayer() {
	MoveResult result =
		mover_.TryMove(*player_robot_, player_input_.GetChosenDirection());
	RemoveDeadEnemies();
	renderer_.RenderMoveResult(result);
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
		std::shared_ptr<Robot> enemy = factory.SpawnRobot();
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
