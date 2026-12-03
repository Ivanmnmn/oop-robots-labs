#ifndef ITEM_FACTORY_H_
#define ITEM_FACTORY_H_

#include <memory>
#include <vector>

#include "Item.h"
#include "ItemType.h"

// Создаёт предметы по типу
class ItemFactory {
 public:
	std::unique_ptr<Item> Create(ItemType type) const;
	std::vector<ItemType> GetAllTypes() const;
};

#endif  // ITEM_FACTORY_H_
