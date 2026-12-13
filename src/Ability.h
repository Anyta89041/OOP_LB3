#pragma once
#include <string>

class Robot;

class Ability {
public:
	virtual bool use(Robot& robot) = 0;
	virtual void upgrade() = 0;
	virtual int getEnergyCost() const = 0;
	virtual std::string getName() const = 0;
	virtual ~Ability() = 0;
};
