#pragma once
#include "StatusBase.h"

class ShieldStatus : public StatusBase {
private:
	friend class SaveSystem;
	int protection;
public:
	explicit ShieldStatus(int protection);
	void onTurn(Robot& robot) override;
	bool isExpired() const override;
	std::string getName() const override;
	int absorbDamage(int damage) override;
	bool mergeFrom(const Status& other) override;
};
