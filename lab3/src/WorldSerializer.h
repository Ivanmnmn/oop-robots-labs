#ifndef WORLD_SERIALIZER_H_
#define WORLD_SERIALIZER_H_

#include <istream>
#include <memory>
#include <ostream>
#include <vector>

#include "AbilityFactory.h"
#include "Field.h"
#include "GameEventListener.h"
#include "GameMode.h"
#include "GameWorld.h"
#include "ItemFactory.h"
#include "LoadedGame.h"
#include "RobotFactory.h"
#include "StatusFactory.h"
#include "TokenReader.h"

// Перевод состояния игры в текст и обратно
class WorldSerializer {
 public:
	void Write(const GameWorld& world, GameMode mode, std::ostream& output) const;
	// Бросает исключение с причиной, если данные некорректны
	LoadedGame Read(std::istream& input, GameEventListener& events) const;

 private:
	static constexpr int kFormatVersion = 1;
	static constexpr int kMaxValue = 1000000;
	static constexpr int kMaxCount = 10000;
	static constexpr int kMaxAbilityLevel = 10;
	// Виды клеток в сохранении
	static constexpr int kFloorCell = 0;
	static constexpr int kWallCell = 1;
	static constexpr int kFactoryCell = 2;

	void WriteDifficulty(const Difficulty& difficulty, std::ostream& output) const;
	void WriteField(const Field& field, std::ostream& output) const;
	void WriteStatuses(const std::vector<std::unique_ptr<Status>>& statuses,
					   std::ostream& output) const;
	void WriteFactory(const RobotFactory& factory, std::ostream& output) const;
	void WriteRobot(const Robot& robot, std::ostream& output) const;
	void WritePosition(const Position& position, std::ostream& output) const;

	Difficulty ReadDifficulty(TokenReader& reader) const;
	WorldProgress ReadProgress(TokenReader& reader) const;
	// Клетки заводов отмечаются в factory_cells, сами заводы ставятся позже
	Field ReadField(TokenReader& reader, std::vector<Position>& factory_cells) const;
	void ReadCellStatuses(TokenReader& reader, Field& field,
						  const Position& position) const;
	std::unique_ptr<Status> ReadStatus(TokenReader& reader) const;
	std::vector<RobotFactory> ReadFactories(
		TokenReader& reader, Field& field,
		const std::vector<Position>& factory_cells) const;
	RobotConfig ReadRobotConfig(TokenReader& reader) const;
	std::shared_ptr<Robot> ReadRobot(TokenReader& reader, Team team) const;
	Position ReadPosition(TokenReader& reader, const Field& field) const;

	AbilityFactory ability_factory_;
	StatusFactory status_factory_;
	ItemFactory item_factory_;
};

#endif  // WORLD_SERIALIZER_H_
