#include "Healing.h"

#include <memory>

#include "AbilityContext.h"
#include "ShieldStatus.h"

Healing::Healing() : LeveledAbility(kMaxLevel) {}

AbilityType Healing::GetType() const {
	return AbilityType::kHealing;
}

int Healing::GetEnergyCost() const {
	return kEnergyCost;
}

bool Healing::NeedsTarget() const {
	return false;
}

bool Healing::CanApply(const AbilityContext& context,
					   const Position& /*target*/) const {
	return context.GetUser().IsAlive();
}

void Healing::Apply(const AbilityContext& context,
					const Position& /*target*/) const {
	Robot& user = context.GetUser();
	int missing_health = user.GetMaxHealth() - user.GetHealth();
	int heal_amount = GetHealAmount();
	user.RestoreHealth(heal_amount);
	if (heal_amount > missing_health) {
		int overflow = heal_amount - missing_health;
		user.ApplyStatus(std::make_unique<ShieldStatus>(overflow));
	}
}

int Healing::GetHealAmount() const {
	return kBaseHealAmount + GetUpgradeCount() * kHealPerLevel;
}
