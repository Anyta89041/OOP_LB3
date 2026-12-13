#pragma once
#include "Item.h"

class HealthPotion : public Item {
private:
	friend class SaveSystem;
	int healAmount;
public:
	explicit HealthPotion(int healAmount);
	bool use(Robot& robot) override;
	std::string getName() const override;
};
