#ifndef STATUS_FACTORY_H_
#define STATUS_FACTORY_H_

#include <memory>
#include <vector>

#include "ItemFactory.h"
#include "ItemType.h"
#include "Status.h"
#include "StatusType.h"

// Создаёт статусы по типу и величине (ходы или единицы щита)
class StatusFactory {
 public:
	// Для всех статусов, кроме получения предмета
	std::unique_ptr<Status> Create(StatusType type, int amount) const;
	std::unique_ptr<Status> CreateItemPickup(ItemType item_type) const;
	// Статусы, которые могут лежать на клетках и накладываться случайно
	std::vector<StatusType> GetRandomizableTypes() const;
	// Обычная величина статуса, когда он появляется случайно
	int GetDefaultAmount(StatusType type) const;

 private:
	static constexpr int kDefaultBurningTurns = 2;
	static constexpr int kDefaultShieldAmount = 10;
	static constexpr int kDefaultSlowTurns = 1;

	ItemFactory item_factory_;
};

#endif  // STATUS_FACTORY_H_
