#ifndef ITEM_H_
#define ITEM_H_

#include <memory>
#include <string>

#include "ItemType.h"

class Robot;

// Интерфейс предмета из инвентаря. Предмет одноразовый: после Use
// инвентарь его выбрасывает.
class Item {
 public:
	virtual ~Item() = default;

	virtual ItemType GetType() const = 0;
	virtual std::string GetName() const = 0;
	virtual void Use(Robot& user) const = 0;
	virtual std::unique_ptr<Item> Clone() const = 0;
};

#endif  // ITEM_H_
