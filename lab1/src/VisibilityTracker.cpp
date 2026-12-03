#include "VisibilityTracker.h"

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

bool VisibilityTracker::IsKnownImpassable(const Position& position) const {
	return field_.IsInside(position) &&
		   known_impassable_[position.GetRow()][position.GetColumn()];
}
