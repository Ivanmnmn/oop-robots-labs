#include "Teleportation.h"

#include "AbilityContext.h"

Teleportation::Teleportation() : LeveledAbility(kMaxLevel) {}

AbilityType Teleportation::GetType() const {
	return AbilityType::kTeleportation;
}

std::string Teleportation::GetName() const {
	return "Телепортация";
}

int Teleportation::GetEnergyCost() const {
	return kBaseEnergyCost - GetUpgradeCount() * kCostReductionPerLevel;
}

bool Teleportation::NeedsTarget() const {
	return true;
}

bool Teleportation::CanApply(const AbilityContext& context,
							 const Position& target) const {
	return context.IsInRange(target, kRange) &&
		   context.GetField().CanStandAt(target);
}

void Teleportation::Apply(const AbilityContext& context,
						  const Position& target) const {
	context.GetMover().Teleport(context.GetUser(), target);
}

std::optional<Position> Teleportation::FindAutoTarget(
	const AbilityContext& context, const Position& goal) const {
	std::optional<Position> target;
	if (context.GetUser().GetPosition().GetChebyshevDistanceTo(goal) >=
		kAutoTeleportMinDistance) {
		// Встать вплотную к цели, на первую подходящую соседнюю клетку
		for (const Position& neighbor : goal.GetNeighbors()) {
			if (!target.has_value() && CanApply(context, neighbor)) {
				target = neighbor;
			}
		}
	}
	return target;
}
