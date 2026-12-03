#ifndef ABILITY_SET_H_
#define ABILITY_SET_H_

#include <memory>
#include <vector>

#include "Ability.h"

// Способности одного робота, не больше одной каждого типа.
// Слот - номер способности в порядке получения (с нуля).
class AbilitySet {
 public:
	void Add(std::unique_ptr<Ability> ability);
	bool Has(AbilityType type) const;
	int GetCount() const;
	bool HasSlot(int slot) const;
	Ability& Get(int slot);
	const Ability& Get(int slot) const;
	Ability& GetByType(AbilityType type);
	// Хватает ли энергии хотя бы на одну способность
	bool HasAffordable(int energy) const;

 private:
	void CheckSlot(int slot) const;

	std::vector<std::unique_ptr<Ability>> abilities_;
};

#endif  // ABILITY_SET_H_
