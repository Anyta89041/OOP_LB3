#include "TeleportAbility.h"
#include "GameLimits.h"
#include "Robot.h"
#include "GameField.h"
#include "TargetSelection.h"
#include <stdexcept>
#include <cstdlib>
#include <algorithm>

TeleportAbility::TeleportAbility(int radius, int energyCost, GameField& field, TargetSelection& targetSelection)
	: field(&field), targetSelection(&targetSelection) {
	const GameLimits limits;
	if (radius <= 0 || radius > limits.MaxValue || energyCost <= 0 || energyCost > limits.MaxValue){
		throw std::invalid_argument("Значение должно быть положительным");
	}
	this->radius = radius;
	this->energyCost = energyCost;
}

int TeleportAbility::getEnergyCost() const {
	return energyCost;
}

std::string TeleportAbility::getName() const {
	return "Телепортация";
}

void TeleportAbility::upgrade() {
	const int minEnergyCost = 5;
	const int energyCostDecrease = 5;
	if (energyCost > minEnergyCost) {
		energyCost = std::max(minEnergyCost, energyCost - energyCostDecrease);
	}
}

bool TeleportAbility::use(Robot& robot) {
	auto target = targetSelection->getTarget();
	if (!target || !field->isValidPosition(*target)) {
		return false;
	}
	Position robotPosition = field->findRobot(robot);
	if (!field->isValidPosition(robotPosition)) {
		return false;
	}
	int distance = std::abs(target->x - robotPosition.x)
				 + std::abs(target->y - robotPosition.y);
	if (distance == 0 || distance > radius || robot.getEnergy() < energyCost) {
		return false;
	}
	if (!field->moveRobot(robotPosition.x, robotPosition.y, target->x, target->y,
						 GameField::MovementMode::Teleport)) {
		return false;
	}
	return robot.spendEnergy(energyCost);
}
