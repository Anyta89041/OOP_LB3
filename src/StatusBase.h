#pragma once
#include "Status.h"

class StatusBase : public Status {
public:
	void onApply(Robot&) override {}
	bool blocksMovement() const override {
		return false;
	}
	bool blockAbility() override {
		return false;
	}
	int absorbDamage(int damage) override {
		return damage;
	}
	int getAttackBonus() const override {
		return 0;
	}
	bool canApplyTo(const Robot&) const override {
		return true;
	}
	bool mergeFrom(const Status&) override {
		return false;
	}
};
