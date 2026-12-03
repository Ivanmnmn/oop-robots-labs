#ifndef SHIELD_STATUS_H_
#define SHIELD_STATUS_H_

#include "StatusBase.h"

// Щит: поглощает урон, пока не кончится запас. Если урон больше щита,
// щит спадает, а разница проходит по здоровью. Щиты складываются.
class ShieldStatus : public StatusBase {
 public:
	explicit ShieldStatus(int amount);

	StatusType GetType() const override;
	std::string GetName() const override;
	int GetAmount() const override;
	std::unique_ptr<Status> Clone() const override;
	void StackWith(const Status& same_status) override;
	bool IsExpired() const override;
	int AbsorbDamage(int damage) override;

 private:
	int amount_;
};

#endif  // SHIELD_STATUS_H_
