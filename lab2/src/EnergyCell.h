#ifndef ENERGY_CELL_H_
#define ENERGY_CELL_H_

#include "Item.h"

// Энергоячейка: восстанавливает энергию
class EnergyCell : public Item {
 public:
	static constexpr int kEnergyRestored = 20;

	ItemType GetType() const override;
	std::string GetName() const override;
	void Use(Robot& user) const override;
	std::unique_ptr<Item> Clone() const override;
};

#endif  // ENERGY_CELL_H_
