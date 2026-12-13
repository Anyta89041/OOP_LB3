#pragma once
#include "Item.h"

class AttackBoost : public Item {
private:
	friend class SaveSystem;
	int attackBonus;
	int duration;

public:
	AttackBoost(int attackBonus, int duration);
	bool use(Robot& robot) override;
	std::string getName() const override;
};
