#include "RangedAttack.h"
#include "GameRules.h"
#include "GameLimits.h"
#include <algorithm>
#include "Robot.h"
#include "GameField.h"
#include "TargetSelection.h"
#include <stdexcept>
#include <cstdlib>
#include "BurningStatus.h"
#include <memory>

RangedAttack::RangedAttack(int damage, int energyCost, GameField& field, TargetSelection& targetSelection)
	: field(&field), targetSelection(&targetSelection) {
	const GameLimits limits;
	if (damage <= 0 || damage > limits.MaxValue || energyCost <= 0 || energyCost > limits.MaxValue){
		throw std::invalid_argument("Значение должно быть положительным");
	}
	this->damage = damage;
	this->energyCost = energyCost;
}

int RangedAttack::getEnergyCost() const {
	return energyCost;
}

std::string RangedAttack::getName() const {
	return "Дальний удар";
}

void RangedAttack::upgrade() {
	const GameLimits limits;
	const int damageIncrease = 10;
	damage += std::min(damageIncrease, limits.MaxValue - damage);
}

bool RangedAttack::use(Robot& robot) {
	const GameRules rules;
	auto target = targetSelection->getTarget();
	if (!target || !field->isValidPosition(*target)) {
		return false;
	}
	Position robotPosition = field->findRobot(robot);
	if (!field->isValidPosition(robotPosition)) {
		return false;
	}
	int distance = std::abs(robotPosition.x - target->x)
				 + std::abs(robotPosition.y - target->y);
	if (distance == 0 || distance > rules.rangedRadius) {
		return false;
	}
	return field->attackRobot(robot, *target, damage, energyCost,
							 BurningStatus(rules.burningDamage, rules.burningTurns));
}
