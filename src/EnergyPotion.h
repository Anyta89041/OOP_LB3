#pragma once
#include "Item.h"

class EnergyPotion : public Item {
private:
	friend class SaveSystem;
	int energyAmount;

public:
	explicit EnergyPotion(int energyAmount);
	bool use(Robot& robot) override;
	std::string getName() const override;
};
