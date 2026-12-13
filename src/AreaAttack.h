#pragma once
#include "Ability.h"

class GameField;

class AreaAttack: public Ability {
private:
	friend class SaveSystem;
	int damage;
	int energyCost;
	int radius;
	GameField* field;
public:
	AreaAttack(int damage, int energyCost, int radius, GameField& field);
	bool use(Robot& robot) override;
	void upgrade() override;
	int getEnergyCost() const override;
	std::string getName() const override;
};
