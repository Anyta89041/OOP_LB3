#pragma once
#include "StatusBase.h"

class AttackBoostStatus : public StatusBase {
private:
	friend class SaveSystem;
	int attackBonus;
	int remainingTurns;

public:
	AttackBoostStatus(int attackBonus, int duration);
	void onTurn(Robot& robot) override;
	bool isExpired() const override;
	std::string getName() const override;
	int getAttackBonus() const override;
};
