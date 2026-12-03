#ifndef STATUS_CONTAINER_H_
#define STATUS_CONTAINER_H_

#include <memory>
#include <vector>

#include "Status.h"

// Статусы, наложенные на одного робота. На роботе не бывает двух статусов
// одного типа: повторный статус складывается с уже имеющимся.
class StatusContainer {
 public:
	void Add(std::unique_ptr<Status> status);
	bool BlocksMovement() const;
	// Если есть статус, запрещающий способности, снимает его и возвращает true
	bool TryConsumeAbilityBlock();
	// Пропускает урон через статусы (щит), возвращает урон по здоровью
	int AbsorbDamage(int damage);
	int GetAttackBonus() const;
	// Отсчитывает ход у всех статусов, снимает истёкшие.
	// Возвращает урон, который статусы нанесли за ход.
	int ProcessTurnEnd();
	const std::vector<std::unique_ptr<Status>>& GetAll() const;

 private:
	void RemoveExpired();

	std::vector<std::unique_ptr<Status>> statuses_;
};

#endif  // STATUS_CONTAINER_H_
