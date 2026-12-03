#ifndef SESSION_RESULT_H_
#define SESSION_RESULT_H_

// Почему игра вернула управление программе
enum class SessionResult {
	kWon,
	kLost,
	kExitToMenu,
	// Игру можно продолжить вызовом Run после сохранения или неудачной загрузки
	kSaveRequested,
	kLoadRequested
};

#endif  // SESSION_RESULT_H_
