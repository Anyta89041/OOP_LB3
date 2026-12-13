#pragma once
#include "StatusBase.h"

class SlowStatus : public StatusBase {
private:
	friend class SaveSystem;
	int remainingTurns = 1;
public:
	SlowStatus() = default;
	void onTurn(Robot& robot) override;
	bool isExpired() const override;
	std::string getName() const override;
	bool blocksMovement() const override;
	bool mergeFrom(const Status& other) override;
};
