#ifndef REPAIR_KIT_H_
#define REPAIR_KIT_H_

#include "Item.h"

// Ремкомплект: восстанавливает здоровье
class RepairKit : public Item {
 public:
	static constexpr int kHealthRestored = 30;

	ItemType GetType() const override;
	std::string GetName() const override;
	void Use(Robot& user) const override;
	std::unique_ptr<Item> Clone() const override;
};

#endif  // REPAIR_KIT_H_
