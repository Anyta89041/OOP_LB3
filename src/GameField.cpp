#include "GameField.h"
#include "GameLimits.h"
#include "StatusGenerator.h"
#include <stdexcept>
#include <cstdlib>
#include <utility>
#include <algorithm>
#include "SlowStatus.h"
#include "OverloadStatus.h"
#include "BurningStatus.h"
#include "ShieldStatus.h"

GameField::GameField(int width, int height) {
	reset(width, height);
}

void GameField::reset(int width, int height) {
	const GameLimits limits;
	const int minSize = limits.MinFieldSize;
	const int maxSize = limits.MaxFieldSize;
	if (width < minSize || width > maxSize ||
		height < minSize || height > maxSize) {
		throw std::invalid_argument("Неверный диапазон");
	}
	std::vector<std::vector<Cell>> newCells(height);
	for (auto& row : newCells) {
		row.reserve(width);
		for (int x = 0; x < width; x++) {
			row.emplace_back(true);
		}
	}
	cells.swap(newCells);
	this->width = width;
	this->height = height;
	events.clear();
	actions.clear();
}

Cell& GameField::getCell(int x, int y) {
	if (x < 0 || y < 0 || x >=width || y >=height) {
		throw std::out_of_range("Некорректные координаты");
	}
	return cells[y][x];
}

const Cell& GameField::getCell(int x, int y) const {
	if (x < 0 || y < 0 || x >=width || y >=height) {
		throw std::out_of_range("Некорректные координаты");
	}
	return cells[y][x];
}

int GameField::getWidth() const {
	return width;
}

int GameField::getHeight() const {
	return height;
}

bool GameField::placeRobot(Robot& robot, int x, int y) {
	if (!isInside(x, y) || !robot.isAlive() || isValidPosition(findRobot(robot)))
		return false;
	Cell& cell = getCell(x, y);
	if (!cell.isPassable() || cell.isOccupied()) {
		return false;
	}
	cell.setRobot(&robot);
	return true;
}

bool GameField::moveRobot(int fromX, int fromY, int toX, int toY,
						  MovementMode mode) {
	if (fromX == toX && fromY == toY) {
		return false;
	}
	if(!isInside(fromX, fromY) || !isInside(toX, toY)) {
		return false;
	}
	int deltaX = std::abs(toX - fromX);
	int deltaY = std::abs(toY - fromY);
	if (mode == MovementMode::Step && deltaX + deltaY != 1) {
		return false;
	}
	Cell& fromCell = getCell(fromX, fromY);
	Cell& toCell = getCell(toX, toY);
	if (!fromCell.isOccupied() || !fromCell.getRobot()->isAlive()) {
		return false;
	}
	if(!toCell.isPassable()) {
		return false;
	}
	if (mode == MovementMode::Teleport && toCell.isOccupied()) {
		return false;
	}
	Robot* robot = fromCell.getRobot();
	if (robot->getSpeed() == 0) {
		return false;
	}
	if (!toCell.isOccupied()) {
		toCell.setRobot(robot);
		fromCell.setRobot(nullptr);
		auto status = toCell.takeRandomStatus(*robot, randomGenerator);
		if (status) {
			robot->addStatus(std::move(*status));
		}
		recordAction({GameEvent::Type::Move, {fromX, fromY}, {toX, toY}});
		return true;
	}
	Robot* otherRobot = toCell.getRobot();
	InteractionEvent event{};
	event.healing = (robot->getTeam() == otherRobot->getTeam());
	event.fromX = fromX;
	event.fromY = fromY;
	event.toX = toX;
	event.toY = toY;
	event.healthBefore = robot->getHealth();
	event.otherHealthBefore = otherRobot->getHealth();
	bool interactionResult = robot->interact(*otherRobot);
	event.healthAfter = robot->getHealth();
	event.otherHealthAfter = otherRobot->getHealth();
	if(interactionResult) {
		events.push_back(event);
		recordAction({GameEvent::Type::Interaction, {fromX, fromY}, {toX, toY}});
	}
	removeDeadRobot(toX, toY);
	return interactionResult;
}

Position GameField::findRobot(const Robot& robot) const {
	for (int y = 0; y < height; y++) {
		for (int x = 0; x < width; x++) {
			if (cells[y][x].getRobot() == &robot) {
				return {x, y};
			}
		}
	}
	return {-1, -1};
}

void GameField::setCellPassable(int x, int y, bool passable) {
	Cell& cell = getCell(x, y);
	if (!passable && (cell.isOccupied() || cell.hasStatuses())) {
		return;
	}
	cell.setPassable(passable);
}

bool GameField::isInside(int x, int y) const {
	if (x < 0 || y < 0 || x >= width || y >= height) {
		return false;
	}
	return true;
}

bool GameField::isValidPosition(const Position& position) const {
	return isInside(position.x, position.y);
}

std::vector<InteractionEvent> GameField::takeEvents() {
	std::vector<InteractionEvent> result = std::move(events);
	events.clear();
	return result;
}

std::vector<GameEvent> GameField::takeActions() {
	auto result = std::move(actions);
	actions.clear();
	return result;
}

void GameField::removeDeadRobot(int x, int y) {
	Cell& cell = this->getCell(x, y);
	if(cell.isOccupied() && !(cell.getRobot())->isAlive()) {
		cell.setRobot(nullptr);
	}

}

bool GameField::attackRobot(Robot& attacker, const Position& target, int damage,
							int energyCost, StatusValue status) {
	Position from = findRobot(attacker);
	if (!isValidPosition(from) || !isValidPosition(target)) {
		return false;
	}
	Robot* defender = getCell(target.x, target.y).getRobot();
	if (!defender) {
		return false;
	}
	InteractionEvent event{};
	event.abilityAttack = true;
	event.fromX = from.x;
	event.fromY = from.y;
	event.toX = target.x;
	event.toY = target.y;
	event.healthBefore = attacker.getHealth();
	event.otherHealthBefore = defender->getHealth();
	event.energyBefore = defender->getEnergy();
	if (!attacker.dealDamage(*defender, damage, energyCost)) {
		return false;
	}
	event.healthAfter = attacker.getHealth();
	event.otherHealthAfter = defender->getHealth();
	event.energyAfter = defender->getEnergy();
	if (defender->isAlive()) {
		event.statusName = std::visit([](const Status& effect) {
			return effect.getName();
		}, status);
		defender->addStatus(std::move(status));
	}
	removeDeadRobot(target.x, target.y);
	events.push_back(event);
	recordAction({GameEvent::Type::AbilityAttack, from, target});
	return true;
}

void GameField::generateStatuses(std::mt19937& generator, int difficulty) {

	double level = std::max(0, difficulty);
	const double maxExtraWeight = 14.0;
	const double emptyWeight = 70.0;
	const double singleWeight = 25.0;
	const double doubleWeight = 5.0;
	const int increasedWeights = 2;
	double extra = maxExtraWeight * level / (maxExtraWeight + level);
	std::discrete_distribution<int> countDistribution{emptyWeight - increasedWeights * extra, singleWeight + extra, doubleWeight + extra};
	StatusGenerator statusGenerator;
	for (auto& row : cells) {
		for (Cell& cell : row) {
			if (!cell.isPassable() || cell.isOccupied() || cell.hasStatuses()) {
				continue;
			}
			int count = countDistribution(generator);
			for (int i = 0; i < count; ++i) {
				cell.addStatus(statusGenerator.generate(generator));
			}
		}
	}
}
