#pragma once
#include <string>
class Robot;

class Item {
public:
	virtual bool use(Robot& robot) = 0;
	virtual std::string getName() const = 0;
	virtual ~Item() = 0;
};
