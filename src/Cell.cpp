#include "Cell.h"
#include "GameRules.h"
#include <stdexcept>
#include <utility>
#include <random>

Cell::Cell(bool passable) {
	this->passable = passable;
	this->factory = false;
	this->robot = nullptr;
	this->movementCost = 1;
}

bool Cell::isPassable() const {
	return passable;
}

void Cell::setPassable(bool passable) {
	if (!passable && (isOccupied() || hasStatuses())) {
		throw std::invalid_argument("Нельзя закрыть занятую клетку или клетку со статусами");
	}
	if (passable && factory)
		throw std::invalid_argument("Завод непроходим");
	this->passable = passable;
}

bool Cell::isOccupied() const {
	return robot != nullptr;
}

Robot* Cell::getRobot() {
	return robot;
}

const Robot* Cell::getRobot() const {
	return robot;
}

void Cell::setRobot(Robot* robot){
	if (robot && (!passable || !robot->isAlive() || (this->robot && this->robot != robot))) {
		throw std::invalid_argument("Нельзя разместить робота в клетке");
	}
	this->robot = robot;
}

bool Cell::isFactory() const {
	return factory;
}

void Cell::setFactory(bool factory) {
	if (factory) setPassable(false);
	this->factory = factory;
}

int Cell::getMovementCost() const {
	return movementCost;
}

void Cell::setMovementCost(int movementCost) {
	const GameRules rules;
	if (movementCost < 1 || movementCost > rules.maxMovementCost) {
		throw std::invalid_argument("Стоимость перемещения должна быть от 1 до 3");
	}
	this->movementCost = movementCost;
}

bool Cell::addStatus(StatusValue status) {
	if (!passable || std::visit([](const Status& effect) {
		return effect.isExpired();
	}, status))
		return false;
	if (!firstStatus) {
		firstStatus = std::move(status);
		return true;
	}
	if (!secondStatus) {
		secondStatus = std::move(status);
		return true;
	}
	return false;
}
std::optional<StatusValue> Cell::takeRandomStatus(const Robot& robot) {
	std::mt19937 generator(std::random_device{}());
	return takeRandomStatus(robot, generator);
}

std::optional<StatusValue> Cell::takeRandomStatus(const Robot& robot, std::mt19937& generator) {
	auto canApply = [&robot](const Status& status) {
		return status.canApplyTo(robot);
	};
	bool first = firstStatus && std::visit(canApply, *firstStatus);
	bool second = secondStatus && std::visit(canApply, *secondStatus);
	if (!first && !second) {
		return std::nullopt;
	}
	std::uniform_int_distribution<int> distribution(0, 1);
	auto& slot = first && (!second || distribution(generator) == 0)
		? firstStatus : secondStatus;
	StatusValue result = std::move(*slot);
	slot.reset();
	return result;
}

bool Cell::hasStatuses() const {
	return firstStatus.has_value() || secondStatus.has_value();
}
