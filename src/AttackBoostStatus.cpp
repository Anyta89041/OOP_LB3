#include "AttackBoostStatus.h"
#include "GameLimits.h"
#include <stdexcept>

AttackBoostStatus::AttackBoostStatus(int attackBonus, int duration) {
	const GameLimits limits;
	if (attackBonus <= 0 || attackBonus > limits.MaxValue || duration <= 0 || duration > limits.MaxValue) {
		throw std::invalid_argument("Значение должно быть положительным");
	}
	this->attackBonus = attackBonus;
	this->remainingTurns = duration;
}

void AttackBoostStatus::onTurn(Robot&) {
	if (remainingTurns > 0) {
		remainingTurns --;
	}
}

bool AttackBoostStatus::isExpired() const {
	return remainingTurns <= 0;
}

std::string AttackBoostStatus::getName() const {
	return "Усиление атаки";
}

int AttackBoostStatus::getAttackBonus() const {
	if (isExpired()) {
		return 0;
	}
	return attackBonus;
}
