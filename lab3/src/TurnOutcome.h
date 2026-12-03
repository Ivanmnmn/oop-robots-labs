#ifndef TURN_OUTCOME_H_
#define TURN_OUTCOME_H_

// Чем закончился ход робота
enum class TurnOutcome {
	kFinished,
	kSaveRequested,
	kLoadRequested,
	kExitToMenu
};

#endif  // TURN_OUTCOME_H_
