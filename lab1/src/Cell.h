#ifndef CELL_H_
#define CELL_H_

#include <memory>

class Robot;

class Cell {
 public:
	static constexpr int kMaxMoveCost = 9;

	Cell();

	bool IsPassable() const;
	int GetMoveCost() const;
	bool HasFactory() const;
	bool IsOccupied() const;
	std::shared_ptr<Robot> GetOccupant() const;

	void SetPassable(bool is_passable);
	void SetMoveCost(int move_cost);
	void PlaceFactory();
	void SetOccupant(const std::shared_ptr<Robot>& robot);
	void ClearOccupant();

 private:
	bool is_passable_;
	int move_cost_;
	bool has_factory_;
	// Клетка не владеет роботом (владелец - Game), поэтому хранит weak_ptr:
	// если робот будет уничтожен, ссылка на него не станет висячей.
	std::weak_ptr<Robot> occupant_;
};

#endif  // CELL_H_
