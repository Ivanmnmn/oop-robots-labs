#ifndef GAME_MODE_H_
#define GAME_MODE_H_

// Вариант запуска игры (какой генератор уровней подставлен в шаблон игры)
enum class GameMode {
	kFixedLevels,
	kRandomLevels,
	kEndless
};

#endif  // GAME_MODE_H_
