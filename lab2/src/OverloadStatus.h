#ifndef OVERLOAD_STATUS_H_
#define OVERLOAD_STATUS_H_

#include "StatusBase.h"

// Перегрузка: запрещает способности. Снимается при первой попытке применить
// способность (способность при этом не срабатывает). Несколько перегрузок
// работают как одна.
class OverloadStatus : public StatusBase {
 public:
	StatusType GetType() const override;
	std::string GetName() const override;
	int GetAmount() const override;
	std::unique_ptr<Status> Clone() const override;
	void StackWith(const Status& same_status) override;
	bool IsExpired() const override;
	bool BlocksAbilities() const override;
};

#endif  // OVERLOAD_STATUS_H_
