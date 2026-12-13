#include "HealAbility.h"
#include "GameLimits.h"
#include <stdexcept>
#include "Robot.h"
#include "ShieldStatus.h"
#include <algorithm>

HealAbility::HealAbility(int healAmount, int energyCost) {
	const GameLimits limits;
	if (healAmount <= 0 || healAmount > limits.MaxValue || energyCost <= 0 || energyCost > limits.MaxValue){
		throw std::invalid_argument("Значение должно быть положительным");
	}
	this->healAmount = healAmount;
	this->energyCost = energyCost;
}

int HealAbility::getEnergyCost() const {
	return energyCost;
}

std::string HealAbility::getName() const {
	return "Лечение";
}

void HealAbility::upgrade() {
	const GameLimits limits;
	const int healIncrease = 10;
	healAmount += std::min(healIncrease, limits.MaxValue - healAmount);
}

bool HealAbility::use(Robot& robot) {
	if (!robot.spendEnergy(energyCost)) {
		return false;
	}
	int missingHealth = robot.getMaxHealth() - robot.getHealth();
	int shieldAmount = std::max(0, healAmount - missingHealth);
	robot.heal(healAmount);
	if (shieldAmount > 0) {
		robot.addStatus(ShieldStatus(shieldAmount));
	}
	return true;
}
