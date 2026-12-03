#include "WorldSerializer.h"

#include <algorithm>
#include <stdexcept>
#include <utility>


void WorldSerializer::Write(const GameWorld& world, GameMode mode,
							std::ostream& output) const {
	output << "robots_save " << kFormatVersion << '\n';
	output << "mode " << static_cast<int>(mode) << '\n';
	WriteDifficulty(world.GetDifficulty(), output);
	const WorldProgress& progress = world.GetProgress();
	output << "progress " << progress.level_number << ' ' << progress.turn_number
		   << ' ' << (progress.is_turn_started ? 1 : 0) << ' '
		   << progress.abilities_used_this_turn << '\n';
	const Level& level = world.GetLevel();
	WriteField(level.GetField(), output);
	output << "start ";
	WritePosition(level.GetPlayerStart(), output);
	output << '\n';
	output << "factories " << level.GetFactories().size() << '\n';
	for (const RobotFactory& factory : level.GetFactories()) {
		WriteFactory(factory, output);
	}
	output << "player ";
	WritePosition(world.GetPlayer().GetPosition(), output);
	output << '\n';
	WriteRobot(world.GetPlayer(), output);
	output << "enemies " << level.GetEnemies().size() << '\n';
	for (const std::shared_ptr<Robot>& enemy : level.GetEnemies()) {
		output << "enemy ";
		WritePosition(enemy->GetPosition(), output);
		output << '\n';
		WriteRobot(*enemy, output);
	}
	std::vector<Position> known = world.GetVisibility().GetKnownImpassable();
	output << "known " << known.size();
	for (const Position& position : known) {
		output << ' ';
		WritePosition(position, output);
	}
	output << '\n';
}

LoadedGame WorldSerializer::Read(std::istream& input,
								 GameEventListener& events) const {
	TokenReader reader(input);
	reader.Expect("robots_save");
	reader.ReadInt("версия формата", kFormatVersion, kFormatVersion);
	reader.Expect("mode");
	GameMode mode = static_cast<GameMode>(
		reader.ReadInt("режим", 0, static_cast<int>(GameMode::kEndless)));
	Difficulty difficulty = ReadDifficulty(reader);
	WorldProgress progress = ReadProgress(reader);
	std::vector<Position> factory_cells;
	Field field = ReadField(reader, factory_cells);
	reader.Expect("start");
	Position start = ReadPosition(reader, field);
	std::vector<RobotFactory> factories = ReadFactories(reader, field, factory_cells);
	auto level = std::make_unique<Level>(std::move(field), std::move(factories), start);
	reader.Expect("player");
	Position player_position = ReadPosition(reader, level->GetField());
	std::shared_ptr<Robot> player = ReadRobot(reader, Team::kPlayer);
	reader.Expect("enemies");
	int enemy_count = reader.ReadInt("число врагов", 0, kMaxCount);
	for (int index = 0; index < enemy_count; ++index) {
		reader.Expect("enemy");
		Position position = ReadPosition(reader, level->GetField());
		if (!level->AddEnemy(ReadRobot(reader, Team::kEnemy), position)) {
			throw std::runtime_error("враг стоит на недоступной клетке");
		}
	}
	reader.Expect("known");
	int known_count = reader.ReadInt("число известных стен", 0, kMaxCount);
	std::vector<Position> known;
	for (int index = 0; index < known_count; ++index) {
		known.push_back(ReadPosition(reader, level->GetField()));
	}
	reader.ExpectEnd();
	auto world = std::make_unique<GameWorld>(events, difficulty, player,
											 std::move(level), player_position,
											 progress, known);
	return LoadedGame{mode, std::move(world)};
}

void WorldSerializer::WriteDifficulty(const Difficulty& difficulty,
									  std::ostream& output) const {
	output << "difficulty " << static_cast<int>(difficulty.GetLevel()) << ' '
		   << difficulty.GetModifiers().size();
	for (DifficultyModifier modifier : difficulty.GetModifiers()) {
		output << ' ' << static_cast<int>(modifier);
	}
	output << '\n';
}

void WorldSerializer::WriteField(const Field& field, std::ostream& output) const {
	output << "field " << field.GetRowCount() << ' ' << field.GetColumnCount()
		   << '\n';
	for (int row = 0; row < field.GetRowCount(); ++row) {
		for (int column = 0; column < field.GetColumnCount(); ++column) {
			const Cell& cell = field.GetCell(Position(row, column));
			int kind = kFloorCell;
			if (cell.HasFactory()) {
				kind = kFactoryCell;
			} else if (!cell.IsPassable()) {
				kind = kWallCell;
			}
			output << kind << ' ' << cell.GetMoveCost() << ' ';
			WriteStatuses(cell.GetStatuses(), output);
			output << '\n';
		}
	}
}

void WorldSerializer::WriteStatuses(
	const std::vector<std::unique_ptr<Status>>& statuses,
	std::ostream& output) const {
	output << statuses.size();
	for (const std::unique_ptr<Status>& status : statuses) {
		output << ' ' << static_cast<int>(status->GetType()) << ' '
			   << status->GetAmount();
	}
}

void WorldSerializer::WriteFactory(const RobotFactory& factory,
								   std::ostream& output) const {
	const RobotConfig& config = factory.GetEnemyConfig();
	output << "factory ";
	WritePosition(factory.GetTopLeft(), output);
	output << ' ' << factory.GetSpawnInterval() << ' '
		   << factory.GetTurnsUntilSpawn() << ' ' << config.max_health << ' '
		   << config.attack << ' ' << config.max_energy << ' '
		   << config.experience_for_rank << ' ' << config.speed << ' '
		   << config.vision_radius << ' ' << config.inventory_capacity << ' '
		   << config.starting_rank << '\n';
}

void WorldSerializer::WriteRobot(const Robot& robot, std::ostream& output) const {
	RobotStats stats = robot.GetStats();
	output << "stats " << stats.max_health << ' ' << stats.health << ' '
		   << stats.attack << ' ' << stats.max_energy << ' ' << stats.energy << ' '
		   << stats.experience << ' ' << stats.experience_for_rank << ' '
		   << stats.rank << ' ' << stats.speed << ' ' << stats.vision_radius << ' '
		   << stats.movement_points_left << ' ' << stats.pending_rank_rewards
		   << '\n';
	const AbilitySet& abilities = robot.GetAbilities();
	output << "abilities " << abilities.GetCount();
	for (int slot = 0; slot < abilities.GetCount(); ++slot) {
		output << ' ' << static_cast<int>(abilities.Get(slot).GetType()) << ' '
			   << abilities.Get(slot).GetLevel();
	}
	output << "\nstatuses ";
	WriteStatuses(robot.GetStatuses().GetAll(), output);
	int capacity = robot.HasInventory() ? robot.GetInventory().GetCapacity() : 0;
	int item_count = robot.HasInventory() ? robot.GetInventory().GetItemCount() : 0;
	output << "\ninventory " << capacity << ' ' << item_count;
	for (int slot = 0; slot < item_count; ++slot) {
		output << ' ' << static_cast<int>(robot.GetInventory().GetItem(slot).GetType());
	}
	output << '\n';
}

void WorldSerializer::WritePosition(const Position& position,
									std::ostream& output) const {
	output << position.GetRow() << ' ' << position.GetColumn();
}

Difficulty WorldSerializer::ReadDifficulty(TokenReader& reader) const {
	reader.Expect("difficulty");
	DifficultyLevel level = static_cast<DifficultyLevel>(
		reader.ReadInt("сложность", 0, static_cast<int>(DifficultyLevel::kHard)));
	int modifier_count = reader.ReadInt("число модификаторов", 0, 4);
	std::vector<DifficultyModifier> modifiers;
	for (int index = 0; index < modifier_count; ++index) {
		modifiers.push_back(static_cast<DifficultyModifier>(reader.ReadInt(
			"модификатор", 0, static_cast<int>(DifficultyModifier::kNoUpgrades))));
	}
	return Difficulty(level, modifiers);
}

WorldProgress WorldSerializer::ReadProgress(TokenReader& reader) const {
	reader.Expect("progress");
	WorldProgress progress;
	progress.level_number = reader.ReadInt("номер уровня", 1, kMaxValue);
	progress.turn_number = reader.ReadInt("номер хода", 0, kMaxValue);
	progress.is_turn_started = reader.ReadBool("начат ли ход");
	progress.abilities_used_this_turn =
		reader.ReadInt("число способностей за ход", 0, kMaxValue);
	return progress;
}

Field WorldSerializer::ReadField(TokenReader& reader,
								 std::vector<Position>& factory_cells) const {
	reader.Expect("field");
	int row_count = reader.ReadInt("число строк", Field::kMinSize, Field::kMaxSize);
	int column_count =
		reader.ReadInt("число столбцов", Field::kMinSize, Field::kMaxSize);
	Field field(row_count, column_count);
	for (int row = 0; row < row_count; ++row) {
		for (int column = 0; column < column_count; ++column) {
			Position position(row, column);
			int kind = reader.ReadInt("вид клетки", kFloorCell, kFactoryCell);
			field.SetMoveCost(position,
							  reader.ReadInt("сложность клетки", 1, Cell::kMaxMoveCost));
			if (kind == kWallCell) {
				field.SetPassable(position, false);
			} else if (kind == kFactoryCell) {
				factory_cells.push_back(position);
			}
			ReadCellStatuses(reader, field, position);
		}
	}
	return field;
}

void WorldSerializer::ReadCellStatuses(TokenReader& reader, Field& field,
									   const Position& position) const {
	int status_count = reader.ReadInt("число статусов клетки", 0, Cell::kMaxStatuses);
	for (int index = 0; index < status_count; ++index) {
		field.AddCellStatus(position, ReadStatus(reader));
	}
}

std::unique_ptr<Status> WorldSerializer::ReadStatus(TokenReader& reader) const {
	StatusType type = static_cast<StatusType>(
		reader.ReadInt("тип статуса", 0, static_cast<int>(StatusType::kItemPickup)));
	// Допустимость величины проверяют фабрика и конструктор статуса
	return status_factory_.Create(type, reader.ReadInt("величина статуса", 0, kMaxValue));
}

std::vector<RobotFactory> WorldSerializer::ReadFactories(
	TokenReader& reader, Field& field,
	const std::vector<Position>& factory_cells) const {
	reader.Expect("factories");
	int factory_count = reader.ReadInt("число заводов", 0, kMaxCount);
	std::vector<RobotFactory> factories;
	for (int index = 0; index < factory_count; ++index) {
		reader.Expect("factory");
		Position top_left = ReadPosition(reader, field);
		int interval = reader.ReadInt("интервал завода", 1, kMaxValue);
		int turns_until_spawn = reader.ReadInt("отсчёт завода", 0, kMaxValue);
		RobotConfig config = ReadRobotConfig(reader);
		if (!field.PlaceFactory(top_left, RobotFactory::kSize)) {
			throw std::runtime_error("завод нельзя поставить на эти клетки");
		}
		factories.emplace_back(top_left, interval, config, turns_until_spawn);
	}
	// Клетки заводов в поле и в списке заводов должны совпадать
	for (const Position& position : factory_cells) {
		if (!field.GetCell(position).HasFactory()) {
			throw std::runtime_error("клетка завода без завода");
		}
	}
	if (static_cast<int>(factory_cells.size()) !=
		factory_count * RobotFactory::kSize * RobotFactory::kSize) {
		throw std::runtime_error("заводы не совпадают с клетками заводов");
	}
	return factories;
}

RobotConfig WorldSerializer::ReadRobotConfig(TokenReader& reader) const {
	RobotConfig config;
	config.max_health = reader.ReadInt("здоровье врага", 1, kMaxValue);
	config.attack = reader.ReadInt("атака врага", 0, kMaxValue);
	config.max_energy = reader.ReadInt("энергия врага", 0, kMaxValue);
	config.experience_for_rank = reader.ReadInt("опыт врага", 1, kMaxValue);
	config.speed = reader.ReadInt("скорость врага", 1, kMaxValue);
	config.vision_radius = reader.ReadInt("обзор врага", 0, kMaxValue);
	config.inventory_capacity = reader.ReadInt("инвентарь врага", 0, 0);
	config.starting_rank = reader.ReadInt("ранг врага", 1, kMaxValue);
	return config;
}

std::shared_ptr<Robot> WorldSerializer::ReadRobot(TokenReader& reader,
												  Team team) const {
	reader.Expect("stats");
	RobotStats stats;
	stats.max_health = reader.ReadInt("макс. здоровье", 1, kMaxValue);
	stats.health = reader.ReadInt("здоровье", 1, kMaxValue);
	stats.attack = reader.ReadInt("атака", 0, kMaxValue);
	stats.max_energy = reader.ReadInt("макс. энергия", 0, kMaxValue);
	stats.energy = reader.ReadInt("энергия", 0, kMaxValue);
	stats.experience = reader.ReadInt("опыт", 0, kMaxValue);
	stats.experience_for_rank = reader.ReadInt("опыт до ранга", 1, kMaxValue);
	stats.rank = reader.ReadInt("ранг", 1, kMaxValue);
	stats.speed = reader.ReadInt("скорость", 1, kMaxValue);
	stats.vision_radius = reader.ReadInt("обзор", 0, kMaxValue);
	stats.movement_points_left = reader.ReadInt("очки хода", 0, kMaxValue);
	stats.pending_rank_rewards = reader.ReadInt("награды за ранг", 0, kMaxValue);
	reader.Expect("abilities");
	int ability_count = reader.ReadInt("число способностей", 0, kMaxCount);
	std::vector<std::pair<AbilityType, int>> abilities;
	for (int index = 0; index < ability_count; ++index) {
		AbilityType type = static_cast<AbilityType>(reader.ReadInt(
			"тип способности", 0, static_cast<int>(AbilityType::kTeleportation)));
		abilities.emplace_back(type,
							   reader.ReadInt("уровень способности", 1, kMaxAbilityLevel));
	}
	reader.Expect("statuses");
	int status_count = reader.ReadInt("число статусов", 0, kMaxCount);
	std::vector<std::unique_ptr<Status>> statuses;
	for (int index = 0; index < status_count; ++index) {
		statuses.push_back(ReadStatus(reader));
	}
	reader.Expect("inventory");
	int capacity = reader.ReadInt("вместимость инвентаря", 0, kMaxCount);
	int item_count = reader.ReadInt("число предметов", 0, capacity);
	auto robot = std::make_shared<Robot>(team, stats, capacity);
	if (team == Team::kPlayer && capacity == 0) {
		throw std::runtime_error("у игрока должен быть инвентарь");
	}
	for (int index = 0; index < item_count; ++index) {
		robot->GetInventory().AddItem(item_factory_.Create(static_cast<ItemType>(
			reader.ReadInt("тип предмета", 0, static_cast<int>(ItemType::kAttackBooster)))));
	}
	for (const std::pair<AbilityType, int>& ability : abilities) {
		robot->GetAbilities().Add(ability_factory_.Create(ability.first));
		Ability& added = robot->GetAbilities().GetByType(ability.first);
		for (int level = 1; level < ability.second; ++level) {
			added.Upgrade();
		}
	}
	for (std::unique_ptr<Status>& status : statuses) {
		if (status->GetType() == StatusType::kItemPickup) {
			throw std::runtime_error("получение предмета не хранится на роботе");
		}
		robot->ApplyStatus(std::move(status));
	}
	return robot;
}

Position WorldSerializer::ReadPosition(TokenReader& reader,
									   const Field& field) const {
	int row = reader.ReadInt("строка", 0, field.GetRowCount() - 1);
	int column = reader.ReadInt("столбец", 0, field.GetColumnCount() - 1);
	return Position(row, column);
}
