#include "ShieldStatus.h"
#include "GameLimits.h"
#include <algorithm>
#include <stdexcept>

ShieldStatus::ShieldStatus(int protection) : protection(protection) {
	const GameLimits limits;
	if (protection <= 0 || protection > limits.MaxValue) {
		throw std::invalid_argument("Защита должна быть положительной");
	}
}

void ShieldStatus::onTurn(Robot&) {

}

bool ShieldStatus::isExpired() const {
	return protection == 0;
}

std::string ShieldStatus::getName() const {
	return "Щит";
}

int ShieldStatus::absorbDamage(int damage) {
	if (damage <= protection) {
		return 0;
	}
	int remainingDamage = damage - protection;
	protection = 0;
	return remainingDamage;
}

bool ShieldStatus::mergeFrom(const Status& other) {
	const GameLimits limits;
	const auto* shield = dynamic_cast<const ShieldStatus*>(&other);
	if (!shield) {
		return false;
	}
	protection += std::min(shield->protection, limits.MaxValue - protection);
	return true;
}
