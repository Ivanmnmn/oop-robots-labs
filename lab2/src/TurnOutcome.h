#ifndef TURN_OUTCOME_H_
#define TURN_OUTCOME_H_

// Чем закончился ход робота
enum class TurnOutcome {
	kFinished,
	// Игрок решил выйти из игры
	kQuit
};

#endif  // TURN_OUTCOME_H_
