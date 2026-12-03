#include "EnergyCell.h"

#include "Robot.h"

ItemType EnergyCell::GetType() const {
	return ItemType::kEnergyCell;
}

std::string EnergyCell::GetName() const {
	return "Энергоячейка";
}

void EnergyCell::Use(Robot& user) const {
	user.RestoreEnergy(kEnergyRestored);
}

std::unique_ptr<Item> EnergyCell::Clone() const {
	return std::make_unique<EnergyCell>(*this);
}
