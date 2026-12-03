#ifndef POSITION_H_
#define POSITION_H_

#include "Direction.h"

class Position {
 public:
	Position();
	Position(int row, int column);

	int GetRow() const;
	int GetColumn() const;
	Position MovedTo(Direction direction) const;
	int GetChebyshevDistanceTo(const Position& other) const;
	bool operator==(const Position& other) const;

 private:
	int row_;
	int column_;
};

#endif  // POSITION_H_
