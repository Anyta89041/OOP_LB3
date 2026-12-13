#include "RobotFactory.h"
#include "GameRules.h"
#include "GameLimits.h"
#include "HealAbility.h"
#include "TeleportAbility.h"
#include "GameField.h"
#include <algorithm>
#include <stdexcept>

RobotFactory::RobotFactory(int x, int y, int spawnInterval)
	: x(x), y(y), spawnInterval(spawnInterval), turnCounter(0) {
	const GameLimits limits;
	if (x < 0 || x >= limits.MaxFieldSize || y < 0 || y >= limits.MaxFieldSize ||
		spawnInterval <= 0 || spawnInterval > limits.MaxFactoryInterval) {
		throw std::invalid_argument("Некорректные параметры завода");
	}
}

bool RobotFactory::createEnemy(GameField& field, std::deque<Robot>& enemies,
	TargetSelection& targetSelection, Position position, int rank, std::mt19937& generator) const {
	const GameRules rules;
	const GameLimits limits;
	if (!field.isValidPosition(position))
		return false;
	const Cell& cell = field.getCell(position.x, position.y);
	if (!cell.isPassable() || cell.isOccupied())
		return false;
	if (enemies.size() >= static_cast<std::size_t>(limits.MaxStoredObjects))
		return false;
	const int enemyHealth = 80;
	const int enemyAttack = 20;
	const int enemyEnergy = 60;
	const int enemyExperienceToRank = 80;
	const int enemySpeed = 2;
	enemies.emplace_back(Team::Enemy, enemyHealth, enemyAttack, enemyEnergy, enemyExperienceToRank, enemySpeed);
	Robot& enemy = enemies.back();
	try {
		enemy.addExperience(enemyExperienceToRank * (std::clamp(rank, 1, limits.MaxRank) - 1));
		std::uniform_int_distribution<int> distribution(0, 1);
		if (distribution(generator) == 0) enemy.addAbility(HealAbility(rules.healAmount, rules.healCost));
		else enemy.addAbility(TeleportAbility(rules.teleportRadius, rules.teleportCost, field, targetSelection));
		if (field.placeRobot(enemy, position.x, position.y))
			return true;
	} catch (...) {
		enemies.pop_back();
		throw;
	}
	enemies.pop_back();
	return false;
}

void RobotFactory::makeTurn(GameField& field, std::deque<Robot>& enemies,
	TargetSelection& targetSelection, int rank, std::mt19937& generator) {
	const GameRules rules;
	if (++turnCounter < spawnInterval)
		return;
	turnCounter = 0;
	const Position neighbors[] = {
		{x, y - 1}, {x + 1, y - 1}, {x + rules.factorySize, y}, {x + rules.factorySize, y + 1},
		{x, y + rules.factorySize}, {x + 1, y + rules.factorySize}, {x - 1, y}, {x - 1, y + 1}
	};
	for (const Position& position : neighbors) {
		if (createEnemy(field, enemies, targetSelection, position, rank, generator)) break;
	}
}
