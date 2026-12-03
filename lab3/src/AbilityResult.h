#ifndef ABILITY_RESULT_H_
#define ABILITY_RESULT_H_

enum class AbilityResult {
	kUsed,
	kNoSuchAbility,
	kNotEnoughEnergy,
	kInvalidTarget,
	kBlockedByOverload
};

#endif  // ABILITY_RESULT_H_
