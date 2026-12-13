#pragma once
#include "StatusBase.h"

class OverloadStatus : public StatusBase {
private:
	friend class SaveSystem;
	bool consumed = false;
public:
	OverloadStatus() = default;
	void onTurn(Robot& robot) override;
	bool isExpired() const override;
	std::string getName() const override;
	bool blockAbility() override;
	bool mergeFrom(const Status& other) override;
};
