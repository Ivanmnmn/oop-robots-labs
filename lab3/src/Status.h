#ifndef STATUS_H_
#define STATUS_H_

#include <memory>
#include <string>

#include "StatusType.h"

class Robot;

// Интерфейс статуса робота
class Status {
 public:
	virtual ~Status() = default;

	virtual StatusType GetType() const = 0;
	virtual std::string GetName() const = 0;
	// Числовой параметр статуса: оставшиеся ходы, единицы щита, у получения
	// предмета - тип предмета
	virtual int GetAmount() const = 0;
	virtual std::unique_ptr<Status> Clone() const = 0;
	// Повторное наложение того же статуса, правило у каждого статуса своё
	virtual void StackWith(const Status& same_status) = 0;
	virtual bool IsExpired() const = 0;

	virtual void OnApplied(Robot& robot) = 0;
	// Отсчёт хода
	virtual int OnTurnEnd() = 0;
	// Возвращает урон, который прошёл через статус
	virtual int AbsorbDamage(int damage) = 0;
	virtual bool BlocksMovement() const = 0;
	virtual bool BlocksAbilities() const = 0;
	virtual int GetAttackBonus() const = 0;
};

#endif  // STATUS_H_
