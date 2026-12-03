#ifndef MOVE_RESULT_H_
#define MOVE_RESULT_H_

enum class MoveResult {
	kMoved,
	kInteracted,
	kBlocked,
	kNotEnoughMovementPoints,
	kSlowed,
	kNotEnoughEnergy
};

#endif  // MOVE_RESULT_H_
