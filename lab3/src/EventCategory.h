#ifndef EVENT_CATEGORY_H_
#define EVENT_CATEGORY_H_

// Уровни событий (они же уровни логирования)
enum class EventCategory {
	// Загрузка, сохранение, новая игра, выход в меню
	kProgramInfo,
	// Ходы роботов, способности, повышение ранга, смена уровня
	kGameInfo,
	// Невозможность загрузиться, ошибки файлов настроек
	kProgramError,
	// Непроходимая клетка, неподходящая цель, выход за границу поля
	kGameError
};

#endif  // EVENT_CATEGORY_H_
