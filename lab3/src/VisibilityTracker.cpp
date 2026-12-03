#include "VisibilityTracker.h"

#include <stdexcept>

VisibilityTracker::VisibilityTracker(const Field& field)
	: field_(field),
	  viewer_position_(),
	  vision_radius_(-1),
	  known_impassable_(field.GetRowCount(),
						std::vector<bool>(field.GetColumnCount(), false)) {}

void VisibilityTracker::Update(const Position& viewer_position,
							   int vision_radius) {
	viewer_position_ = viewer_position;
	vision_radius_ = vision_radius;
	for (int row = viewer_position.GetRow() - vision_radius;
		 row <= viewer_position.GetRow() + vision_radius; ++row) {
		for (int column = viewer_position.GetColumn() - vision_radius;
			 column <= viewer_position.GetColumn() + vision_radius; ++column) {
			Position position(row, column);
			if (field_.IsInside(position) &&
				!field_.GetCell(position).IsPassable()) {
				known_impassable_[row][column] = true;
			}
		}
	}
}

bool VisibilityTracker::IsVisible(const Position& position) const {
	return vision_radius_ >= 0 &&
		   position.GetChebyshevDistanceTo(viewer_position_) <= vision_radius_;
}

std::vector<Position> VisibilityTracker::GetKnownImpassable() const {
	std::vector<Position> positions;
	for (int row = 0; row < field_.GetRowCount(); ++row) {
		for (int column = 0; column < field_.GetColumnCount(); ++column) {
			if (known_impassable_[row][column]) {
				positions.emplace_back(row, column);
			}
		}
	}
	return positions;
}

void VisibilityTracker::MarkKnownImpassable(const Position& position) {
	if (!field_.IsInside(position) || field_.GetCell(position).IsPassable()) {
		throw std::invalid_argument("Клетка не может быть известной стеной");
	}
	known_impassable_[position.GetRow()][position.GetColumn()] = true;
}

bool VisibilityTracker::IsKnownImpassable(const Position& position) const {
	return field_.IsInside(position) &&
		   known_impassable_[position.GetRow()][position.GetColumn()];
}
