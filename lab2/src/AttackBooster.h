#ifndef ATTACK_BOOSTER_H_
#define ATTACK_BOOSTER_H_

#include "Item.h"

// Усилитель атаки: на несколько ходов накладывает статус повышения атаки
class AttackBooster : public Item {
 public:
	static constexpr int kBoostTurns = 3;

	ItemType GetType() const override;
	std::string GetName() const override;
	void Use(Robot& user) const override;
	std::unique_ptr<Item> Clone() const override;
};

#endif  // ATTACK_BOOSTER_H_
