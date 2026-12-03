#ifndef FIELD_H_
#define FIELD_H_

#include <map>
#include <memory>
#include <optional>
#include <vector>

#include "Cell.h"
#include "Position.h"

class Robot;

class Field {
 public:
	static constexpr int kMinSize = 5;
	static constexpr int kMaxSize = 30;

	Field(int row_count, int column_count);

	int GetRowCount() const;
	int GetColumnCount() const;
	bool IsInside(const Position& position) const;
	const Cell& GetCell(const Position& position) const;
	bool CanStandAt(const Position& position) const;

	void SetPassable(const Position& position, bool is_passable);
	void SetMoveCost(const Position& position, int move_cost);
	void AddCellStatus(const Position& position, std::unique_ptr<Status> status);
	void RemoveCellStatus(const Position& position, int index);
	bool PlaceFactory(const Position& top_left, int size);

	bool PlaceRobot(const std::shared_ptr<Robot>& robot,
					const Position& position);
	void MoveRobot(const Robot& robot, const Position& target);
	void RemoveRobot(const Robot& robot);
	std::shared_ptr<Robot> GetRobotAt(const Position& position) const;
	// Роботы на расстоянии от 1 до radius клеток от center
	std::vector<std::shared_ptr<Robot>> GetRobotsAround(const Position& center,
														int radius) const;
	Position FindRobotPosition(const Robot& robot) const;
	std::optional<Position> FindFreeCellAround(const Position& top_left,
											   int area_size) const;

 private:
	int ToCheckedIndex(const Position& position) const;
	Cell& GetMutableCell(const Position& position);
	std::vector<Position> CollectAreaPositions(const Position& top_left,
											   int size) const;

	int row_count_;
	int column_count_;
	std::vector<Cell> cells_;
	// Адрес робота - только ключ для быстрого поиска позиции, через него
	// к роботу не обращаются (робот берётся из клетки через weak_ptr).
	std::map<const Robot*, Position> robot_positions_;
};

#endif  // FIELD_H_
