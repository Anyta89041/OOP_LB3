#pragma once
#include "Ability.h"

class GameField;
class TargetSelection;

class RangedAttack: public Ability {
private:
	friend class SaveSystem;
	int damage;
	int energyCost;
	GameField* field;
	TargetSelection* targetSelection;
public:
	RangedAttack(int damage, int energyCost, GameField& field, TargetSelection& targetSelection);
	bool use(Robot& robot) override;
	void upgrade() override;
	int getEnergyCost() const override;
	std::string getName() const override;
};
