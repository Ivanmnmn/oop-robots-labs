#ifndef VISIBILITY_TRACKER_H_
#define VISIBILITY_TRACKER_H_

#include <vector>

#include "Field.h"
#include "Position.h"

class VisibilityTracker {
 public:
	explicit VisibilityTracker(const Field& field);

	void Update(const Position& viewer_position, int vision_radius);
	bool IsVisible(const Position& position) const;
	bool IsKnownImpassable(const Position& position) const;
	// Для сохранения и загрузки: какие непроходимые клетки игрок уже видел
	std::vector<Position> GetKnownImpassable() const;
	void MarkKnownImpassable(const Position& position);

 private:
	const Field& field_;
	Position viewer_position_;
	int vision_radius_;
	// known_impassable_[row][column] - видел ли игрок, что клетка непроходима
	std::vector<std::vector<bool>> known_impassable_;
};

#endif  // VISIBILITY_TRACKER_H_
