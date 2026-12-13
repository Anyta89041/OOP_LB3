#include "AttackBoost.h"

#include "GameLimits.h"
#include "AttackBoostStatus.h"
#include "Robot.h"
#include <memory>
#include <stdexcept>

AttackBoost::AttackBoost(int attackBonus, int duration) {
	const GameLimits limits;
	if (attackBonus <= 0 || attackBonus > limits.MaxValue || duration <= 0 || duration > limits.MaxValue) {
		throw std::invalid_argument("Значение должно быть положительным");
	}
	this->attackBonus = attackBonus;
	this->duration = duration;
}

bool AttackBoost::use(Robot& robot) {
	if (!robot.isAlive()) {
		return false;
	}
	robot.addStatus(AttackBoostStatus(attackBonus, duration));
	return true;
}

std::string AttackBoost::getName() const {
	return "Усилитель атаки";
}
