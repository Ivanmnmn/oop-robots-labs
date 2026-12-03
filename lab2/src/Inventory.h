#ifndef INVENTORY_H_
#define INVENTORY_H_

#include <memory>
#include <vector>

#include "Item.h"

// Инвентарь с ограниченной вместимостью. Есть только у робота игрока.
class Inventory {
 public:
	explicit Inventory(int capacity);

	// false, если инвентарь полон
	bool AddItem(std::unique_ptr<Item> item);
	bool HasItemAt(int slot) const;
	// Достаёт предмет из инвентаря (предмет из него удаляется)
	std::unique_ptr<Item> TakeItem(int slot);
	const Item& GetItem(int slot) const;
	int GetItemCount() const;
	int GetCapacity() const;
	bool IsEmpty() const;

 private:
	void CheckSlot(int slot) const;

	int capacity_;
	std::vector<std::unique_ptr<Item>> items_;
};

#endif  // INVENTORY_H_
