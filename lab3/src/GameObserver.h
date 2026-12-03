#ifndef GAME_OBSERVER_H_
#define GAME_OBSERVER_H_

#include <string>
#include <vector>

#include "GameEventListener.h"

class GameWorld;

// Всё, что игра сообщает наружу для отображения
class GameObserver : public GameEventListener {
 public:
	// Состояние мира изменилось и игрок сейчас будет вводить команду
	virtual void OnWorldChanged(const GameWorld& world) = 0;
	// Нужно выбрать один из вариантов (меню, способность, награда)
	virtual void OnChoiceRequested(const std::string& title,
								   const std::vector<std::string>& options) = 0;
	// Нужно ввести клетку-цель способности
	virtual void OnTargetRequested() = 0;
	// Игрок попросил сменить режим отображения
	virtual void OnViewSwitchRequested() = 0;
};

#endif  // GAME_OBSERVER_H_
