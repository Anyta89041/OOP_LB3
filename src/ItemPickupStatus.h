#pragma once
#include "StatusBase.h"
#include "ItemValue.h"
#include "Inventory.h"
#include <memory>
class Robot;

class ItemPickupStatus : public StatusBase {
private:
	friend class SaveSystem;
	ItemValue item;
	Inventory* inventory;
	Robot* player;
	bool collected;

public:
	ItemPickupStatus(ItemValue item, Inventory& inventory, Robot& player);
	void onApply(Robot& robot) override;
	void onTurn(Robot& robot) override;
	bool isExpired() const override;
	std::string getName() const override;
	bool canApplyTo(const Robot& robot) const override;
};
