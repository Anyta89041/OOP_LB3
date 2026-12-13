#include "AreaAttack.h"
#include "GameLimits.h"
#include <algorithm>
#include "Robot.h"
#include "GameField.h"
#include <stdexcept>
#include <cstdlib>
#include "OverloadStatus.h"

AreaAttack::AreaAttack(int damage, int energyCost, int radius, GameField& field)
	: field(&field) {
	const GameLimits limits;
	if (damage <= 0 || damage > limits.MaxValue || energyCost <= 0 || energyCost > limits.MaxValue || radius <= 0 || radius > limits.MaxAreaRadius) {
		throw std::invalid_argument("Значение должно быть положительным");
	}
	this->damage = damage;
	this->energyCost = energyCost;
	this->radius = radius;
}

int AreaAttack::getEnergyCost() const {
	return energyCost;
}

std::string AreaAttack::getName() const {
	return "Удар вокруг";
}

void AreaAttack::upgrade() {
	const GameLimits limits;
	if (radius < limits.MaxAreaRadius) ++radius;

}

bool AreaAttack::use(Robot& robot) {
	Position robotPosition = field->findRobot(robot);
	if (!field->isValidPosition(robotPosition) || !robot.spendEnergy(energyCost)) {
		return false;
	}
	for (int y = std::max(0,robotPosition.y - radius); y <= std::min(field->getHeight()-1,robotPosition.y + radius); y++) {
		for (int x = std::max(0,robotPosition.x - radius); x <= std::min(field->getWidth()-1,robotPosition.x + radius); x++) {
			int distance = std::abs(x - robotPosition.x) + std::abs(y - robotPosition.y);
			if (distance == 0 || distance > radius || !field->isInside(x, y)) {
				continue;
			}
			if (!field->getCell(x, y).isOccupied()) {
				continue;
			}
			field->attackRobot(robot, Position{x, y}, damage, 0,
							  OverloadStatus());
		}
	}
	return true;
}
