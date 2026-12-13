#pragma once
#include <string>
class Robot;

class Status {
public:
	virtual void onApply(Robot& robot) = 0;
	virtual void onTurn(Robot& robot) = 0;
	virtual bool isExpired() const = 0;
	virtual std::string getName() const = 0;
	virtual bool blocksMovement() const = 0;
	virtual bool blockAbility() = 0;
	virtual int absorbDamage(int damage) = 0;
	virtual int getAttackBonus() const = 0;
	virtual bool canApplyTo(const Robot& robot) const = 0;
	virtual bool mergeFrom(const Status& other) = 0;
	virtual ~Status() = 0;
};
