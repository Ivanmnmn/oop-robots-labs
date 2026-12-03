#include "AbilitySet.h"

#include <algorithm>
#include <stdexcept>

void AbilitySet::Add(std::unique_ptr<Ability> ability) {
	if (ability == nullptr) {
		throw std::invalid_argument("Пустая способность");
	}
	if (Has(ability->GetType())) {
		throw std::logic_error("У робота уже есть такая способность");
	}
	abilities_.push_back(std::move(ability));
}

bool AbilitySet::Has(AbilityType type) const {
	return std::any_of(abilities_.begin(), abilities_.end(),
					   [type](const std::unique_ptr<Ability>& ability) {
						   return ability->GetType() == type;
					   });
}

int AbilitySet::GetCount() const {
	return static_cast<int>(abilities_.size());
}

bool AbilitySet::HasSlot(int slot) const {
	return slot >= 0 && slot < GetCount();
}

Ability& AbilitySet::Get(int slot) {
	CheckSlot(slot);
	return *abilities_[static_cast<std::size_t>(slot)];
}

const Ability& AbilitySet::Get(int slot) const {
	CheckSlot(slot);
	return *abilities_[static_cast<std::size_t>(slot)];
}

Ability& AbilitySet::GetByType(AbilityType type) {
	for (const std::unique_ptr<Ability>& ability : abilities_) {
		if (ability->GetType() == type) {
			return *ability;
		}
	}
	throw std::out_of_range("У робота нет такой способности");
}

bool AbilitySet::HasAffordable(int energy) const {
	return std::any_of(abilities_.begin(), abilities_.end(),
					   [energy](const std::unique_ptr<Ability>& ability) {
						   return ability->GetEnergyCost() <= energy;
					   });
}

void AbilitySet::CheckSlot(int slot) const {
	if (!HasSlot(slot)) {
		throw std::out_of_range("Нет способности в этом слоте");
	}
}
