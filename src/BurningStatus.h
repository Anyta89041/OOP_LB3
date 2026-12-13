#pragma once
#include "StatusBase.h"

class BurningStatus : public StatusBase {
private:
	friend class SaveSystem;
	int damage;
	int remainingTurns;

public:
	BurningStatus(int damage, int duration);
	void onTurn(Robot& robot) override;
	bool isExpired() const override;
	std::string getName() const override;
	bool mergeFrom(const Status& other) override;
};
