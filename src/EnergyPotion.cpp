#include "EnergyPotion.h"
#include "GameLimits.h"
#include "Robot.h"
#include <stdexcept>

EnergyPotion::EnergyPotion(int energyAmount) {
	const GameLimits limits;
	if (energyAmount <= 0 || energyAmount > limits.MaxValue) {
		throw std::invalid_argument("Значение должно быть положительным");
	}
	this->energyAmount = energyAmount;
}

bool EnergyPotion::use(Robot& robot) {
	if (!robot.isAlive()) {
		return false;
	}
	if (robot.getEnergy() == robot.getMaxEnergy()) {
		return false;
	}
	robot.restoreEnergy(energyAmount);
	return true;
}

std::string EnergyPotion::getName() const {
	return "Батарейка";
}
