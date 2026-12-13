#include "BurningStatus.h"
#include "GameLimits.h"
#include <algorithm>
#include <stdexcept>
#include "Robot.h"

BurningStatus::BurningStatus(int damage, int duration) {
	const GameLimits limits;
	if (damage <= 0 || damage > limits.MaxValue || duration <= 0 || duration > limits.MaxValue) {
		throw std::invalid_argument("Значение должно быть положительным");
	}
	this->damage = damage;
	this->remainingTurns = duration;
}

void BurningStatus::onTurn(Robot& robot) {
	if(remainingTurns > 0 && robot.isAlive()) {
		robot.takeDamage(damage);
		remainingTurns --;
	}
}

bool BurningStatus::isExpired() const {
	return remainingTurns <= 0;
}

std::string BurningStatus::getName() const {
	return "Горение";
}

bool BurningStatus::mergeFrom(const Status& other) {
	const GameLimits limits;
	const auto* burning = dynamic_cast<const BurningStatus*>(&other);
	if (!burning) {
		return false;
	}

	remainingTurns += std::min(burning->remainingTurns, limits.MaxValue - remainingTurns);
	return true;
}
