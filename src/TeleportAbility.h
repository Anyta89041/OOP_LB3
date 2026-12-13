#pragma once
#include "Ability.h"

class GameField;
class TargetSelection;

class TeleportAbility: public Ability {
private:
	friend class SaveSystem;
	int radius;
	int energyCost;
	GameField* field;
	TargetSelection* targetSelection;
public:
	TeleportAbility(int radius, int energyCost, GameField& field, TargetSelection& targetSelection);
	bool use(Robot& robot) override;
	void upgrade() override;
	int getEnergyCost() const override;
	std::string getName() const override;
};
