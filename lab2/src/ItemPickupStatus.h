#ifndef ITEM_PICKUP_STATUS_H_
#define ITEM_PICKUP_STATUS_H_

#include <memory>

#include "Item.h"
#include "StatusBase.h"

// Получение предмета. Срабатывает сразу при наложении и только на робота
// с инвентарём (то есть на робота игрока), на врагов не действует.
class ItemPickupStatus : public StatusBase {
 public:
	explicit ItemPickupStatus(std::unique_ptr<Item> item);

	StatusType GetType() const override;
	std::string GetName() const override;
	int GetAmount() const override;
	std::unique_ptr<Status> Clone() const override;
	void StackWith(const Status& same_status) override;
	bool IsExpired() const override;
	void OnApplied(Robot& robot) override;

	ItemType GetItemType() const;

 private:
	// Образец предмета: игрок получает его копию
	std::unique_ptr<Item> item_;
};

#endif  // ITEM_PICKUP_STATUS_H_
