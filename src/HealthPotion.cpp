#include "HealthPotion.h"
#include "GameLimits.h"
#include "Robot.h"
#include <stdexcept>
#include <iostream>

HealthPotion::HealthPotion(int healAmount) {
	const GameLimits limits;
	if (healAmount <= 0 || healAmount > limits.MaxValue) {
		throw std::invalid_argument("Значение должно быть положительным");
	}
	this->healAmount = healAmount;
}

bool HealthPotion::use(Robot& robot) {
	if (!robot.isAlive()) {
		return false;
	}
	if (robot.getHealth() == robot.getMaxHealth()) {
		return false;
	}
	robot.heal(healAmount);
	return true;
}

std::string HealthPotion::getName() const {
	return "Аптечка";
}
