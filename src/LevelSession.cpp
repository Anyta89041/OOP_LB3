#include "LevelValidator.h"
#include "LevelSession.h"
#include "AbilityChoice.h"
#include "GameLimits.h"
#include "StatusGenerator.h"
#include <algorithm>
#include <stdexcept>
#include <cstdlib>
#include <queue>
#include <limits>

AbilityValue LevelSession::createAbility(int choice) {
	switch (choice) {
		case HealChoice:
			return HealAbility(rules.healAmount, rules.healCost);
		case RangedChoice:
			return RangedAttack(rules.rangedDamage, rules.rangedCost, field, targetSelection);
		case AreaChoice:
			return AreaAttack(rules.areaDamage, rules.areaCost, rules.areaRadius, field);
		case TeleportChoice:
			return TeleportAbility(rules.teleportRadius, rules.teleportCost, field, targetSelection);
		default:
			throw std::invalid_argument("Неизвестная способность");
	}
}
void LevelSession::setDifficulty(int chosenDifficulty) {
	if (chosenDifficulty < 0 || chosenDifficulty > rules.maxDifficulty) {
		throw std::invalid_argument("Некорректная сложность");
	}
	difficulty = chosenDifficulty;
	modifiers = 0;
	std::vector<Modifier> available{OneAbility, RandomStatus, KeepStatuses, NoUpgrade};
	std::shuffle(available.begin(), available.end(), field.random());
	for (int i = 0; i < difficulty; ++i) modifiers |= available[i];
}

std::string LevelSession::getModifierDescription() const {
	std::string description = "Модификаторы: ";
	if (!modifiers)
		return description + "нет";
	if (hasModifier(OneAbility)) description += "одна способность за ход; ";
	if (hasModifier(RandomStatus)) description += "случайный статус каждый ход; ";
	if (hasModifier(KeepStatuses)) description += "сохранение статусов; ";
	if (hasModifier(NoUpgrade)) description += "без улучшений; ";
	return description;
}

void LevelSession::startLevel(const LevelSpec& spec, int number) {
	if (number < 1)
		throw std::invalid_argument("Номер уровня");
	LevelValidator().validate(spec);
	int width = static_cast<int>(spec.rows.front().size());
	int height = static_cast<int>(spec.rows.size());

	field.reset(width, height);
	enemies.clear();
	friends.clear();
	targetSelection.clear();
	factoryEnabled = false;
	level = number;
	player.resetForLevel(hasModifier(KeepStatuses));
	abilityUses = 0;
	const int allyHealth = 70;
	const int allyAttack = 15;
	const int allyEnergy = 20;
	const int allyExperienceToRank = 60;
	const int allySpeed = 2;
	const int healthPotionAmount = 30;
	const int energyPotionAmount = 20;
	const int attackBoostAmount = 10;
	const int attackBoostTurns = 3;
	for (int y = 0; y < height; ++y) {
		for (int x = 0; x < width; ++x) {
			char marker = spec.rows[y][x];
			Cell& cell = field.getCell(x, y);
			switch (marker) {
				case '#': cell.setPassable(false); break;
				case 'Z':
					cell.setFactory(true);
					if (!factoryEnabled) {
						factory = RobotFactory(x, y, rules.factoryInterval);
						factoryEnabled = true;
					}
					break;
				case '2': case '3': cell.setMovementCost(marker - '0'); break;
				case 'P': field.placeRobot(player, x, y); break;
				case 'E':
					factory.createEnemy(field, enemies, targetSelection, {x, y},
						spec.enemyRank + difficulty, field.random());
					break;
				case 'F':
					friends.emplace_back(Team::Player, allyHealth, allyAttack, allyEnergy, allyExperienceToRank, allySpeed);
					field.placeRobot(friends.back(), x, y);
					break;
				case 'S': cell.addStatus(SlowStatus()); break;
				case 'O': cell.addStatus(OverloadStatus()); break;
				case 'T': cell.addStatus(BurningStatus(rules.burningDamage, rules.burningTurns)); break;
				case 'X': cell.addStatus(ShieldStatus(rules.shieldProtection)); break;
				case 'H': cell.addStatus(ItemPickupStatus(HealthPotion(healthPotionAmount), inventory, player)); break;
				case 'B': cell.addStatus(ItemPickupStatus(EnergyPotion(energyPotionAmount), inventory, player)); break;
				case 'A': cell.addStatus(ItemPickupStatus(AttackBoost(attackBoostAmount, attackBoostTurns), inventory, player)); break;
			}
		}
	}
	if (spec.generateStatuses) {
		field.generateStatuses(field.random(), std::min(spec.statusDifficulty, std::numeric_limits<int>::max() - difficulty) + difficulty);
	}
	remainingMovement = player.getSpeed();
}

bool LevelSession::move(int dx, int dy) {
	if (pendingRank() || isDefeat() || isVictory() || player.getAbilityCount() == 0 || dx < -1 || dx > 1 || dy < -1 || dy > 1 ||
		std::abs(dx) + std::abs(dy) != 1)
		return false;
	Position from = field.findRobot(player);
	if (!field.isValidPosition(from))
		return false;
	Position to{from.x + dx, from.y + dy};
	if (!field.isValidPosition(to))
		return false;
	int cost = field.getCell(to.x, to.y).getMovementCost();
	if (cost > remainingMovement || !field.moveRobot(from.x, from.y, to.x, to.y))
		return false;
	remainingMovement -= cost;
	return true;
}

bool LevelSession::useAbility(int index, Position target) {
	const GameLimits limits;
	if (pendingRank() || isDefeat() || isVictory() || (hasModifier(OneAbility) && abilityUses > 0))
		return false;
	targetSelection.setTarget(target);
	bool success = player.useAbility(index);
	targetSelection.clear();
	if (success) {
		field.recordAction({GameEvent::Type::PlayerAbility, {}, target, player.getAbilityType(index)});
		if (abilityUses < limits.MaxRank) ++abilityUses;
	}
	return success;
}

bool LevelSession::useItem(int index) {
	if (pendingRank() || isDefeat() || isVictory() || player.getAbilityCount() == 0)
		return false;
	return inventory.useItem(index, player);
}

bool LevelSession::pendingRank() const {
	return handledRank < player.getRank() && !(hasModifier(NoUpgrade) && player.getAbilityCount() == static_cast<int>(std::variant_size_v<AbilityValue>));
}

bool LevelSession::chooseAbility(int choice, bool upgrade) {
	if (!player.isAlive())
		return false;
	bool hadPendingRank = pendingRank();
	if (!hadPendingRank && player.getAbilityCount() != 0) {
		return false;
	}
	if (upgrade) {
		if (choice <= 0 || hasModifier(NoUpgrade) || !player.upgradeAbility(choice - 1)) {
			return false;
		}
	} else {
		if (choice < HealChoice || choice > TeleportChoice) {
			return false;
		}
		if (!player.addAbility(createAbility(choice)))
			return false;
	}
	if (hadPendingRank) {
		++handledRank;
		field.recordAction({GameEvent::Type::RankBonus});
	}
	if (hasModifier(NoUpgrade) && player.getAbilityCount() == static_cast<int>(std::variant_size_v<AbilityValue>)) handledRank = player.getRank();
	return true;
}
bool LevelSession::isVictory() const {
	for (const Robot& enemy: enemies) {
		if (enemy.isAlive()) {
			return false;
		}
	}
	return true;
}

void LevelSession::finishRobotTurn(Robot& robot) {
	if (robot.isAlive()) {
		robot.restoreEnergy(rules.energyPerTurn);
		robot.updateStatuses();
	}
	Position position = field.findRobot(robot);
	if (field.isValidPosition(position)) field.removeDeadRobot(position.x, position.y);
}

bool LevelSession::isDefeat() const {
	return !player.isAlive();
}

void LevelSession::makeTurn() {
	if (isDefeat() || isVictory() || pendingRank() || player.getAbilityCount() == 0)
		return;
	auto count = enemies.size();
	if (factoryEnabled) {
		int spawnRank = enemies.front().getRank();
		for (const Robot& enemy : enemies) spawnRank = std::min(spawnRank, enemy.getRank());
		factory.makeTurn(field, enemies, targetSelection, spawnRank, field.random());
	}
	if (enemies.size() != count) field.recordAction({GameEvent::Type::EnemySpawn});
	moveFriends();
	moveEnemies();
	finishRobotTurn(player);
	for (Robot& enemy : enemies) finishRobotTurn(enemy);
	for (Robot& ally : friends) finishRobotTurn(ally);
	if (hasModifier(RandomStatus) && player.isAlive()) {
		StatusGenerator generator;
		player.addStatus(generator.generate(field.random()));
	}

	remainingMovement = player.getSpeed();
	abilityUses = 0;
}

int LevelSession::distanceBetween(const Position& first, const Position& second) {
	return std::abs(first.x - second.x) + std::abs(first.y - second.y);
}

Position LevelSession::stepTowards(const Position& from, const Position& target) {

	if (!field.isValidPosition(from) || !field.isValidPosition(target))
		return from;
	std::vector<std::vector<Position>> nextStep(field.getHeight(),
		std::vector<Position>(field.getWidth(), Position{-1, -1}));
	std::queue<Position> queue;
	queue.push(target);
	nextStep[target.y][target.x] = target;
	const Position directions[] = {{1, 0}, {-1, 0}, {0, 1}, {0, -1}};
	while (!queue.empty()) {
		Position current = queue.front();
		queue.pop();
		if (current.x == from.x && current.y == from.y)
			return nextStep[from.y][from.x];
		for (const Position& direction : directions) {
			Position next{current.x + direction.x, current.y + direction.y};
			if (!field.isValidPosition(next) || field.isValidPosition(nextStep[next.y][next.x])) continue;
			const Cell& cell = field.getCell(next.x, next.y);
			bool isStart = next.x == from.x && next.y == from.y;
			if (!cell.isPassable() || (cell.isOccupied() && !isStart)) continue;
			nextStep[next.y][next.x] = current;
			queue.push(next);
		}
	}
	return from;
}

bool LevelSession::moveOneStep(const Position& from,
				 const Position& to, int& remainingMovement) {
	if (!field.isInside(to.x, to.y)) {
		return false;
	}

	Cell& cell = field.getCell(to.x, to.y);
	const int cost = cell.getMovementCost();
	if (cost > remainingMovement) {
		return false;
	}

	const bool occupied = cell.isOccupied();
	if (!field.moveRobot(from.x, from.y, to.x, to.y)) {
		return false;
	}

	remainingMovement -= cost;
	return !occupied;
}

Robot* LevelSession::findNearestEnemy(const Position& friendPosition) {
	int minDistance = std::numeric_limits<int>::max();
	Robot* nearest = nullptr;

	for (Robot& enemy : enemies) {
		if (!enemy.isAlive()) {
			continue;
		}
		Position position = field.findRobot(enemy);
		if (!field.isValidPosition(position)) {
			continue;
		}
		const int distance = distanceBetween(friendPosition, position);
		if (distance < minDistance) {
			minDistance = distance;
			nearest = &enemy;
		}
	}
	return nearest;
}

Position LevelSession::findTeleportDestination(const Position& from,
								 const Position& playerPosition) {
	const int radius = rules.teleportRadius;
	int bestDistance = distanceBetween(from, playerPosition);
	Position bestPosition = from;

	for (int x = from.x - radius; x <= from.x + radius; ++x) {
		for (int y = from.y - radius; y <= from.y + radius; ++y) {
			if (!field.isInside(x, y)) {
				continue;
			}
			const Position candidate{x, y};
			const int distance = distanceBetween(from, candidate);
			if (distance == 0 || distance > radius) {
				continue;
			}
			Cell& cell = field.getCell(x, y);
			if (!cell.isPassable() || cell.isOccupied()) {
				continue;
			}
			const int newDistance = distanceBetween(candidate, playerPosition);
			if (newDistance < bestDistance) {
				bestDistance = newDistance;
				bestPosition = candidate;
			}
		}
	}
	return bestPosition;
}

void LevelSession::moveTowards(Robot& robot, const Position& target, int movement) {
	while (movement > 0 && robot.isAlive() && robot.getSpeed() > 0) {
		Position from = field.findRobot(robot);
		if (!field.isValidPosition(from)) break;
		Position next = stepTowards(from, target);
		if (!moveOneStep(from, next, movement)) break;
	}
}

void LevelSession::moveEnemies() {
	const Position playerPosition = field.findRobot(player);
	if (!field.isValidPosition(playerPosition))
		return;
	for (Robot& enemy : enemies) {
		if (!player.isAlive()) break;
		if (!enemy.isAlive()) continue;
		int movement = enemy.getSpeed();
		Position position = field.findRobot(enemy);
		if (!field.isValidPosition(position)) continue;
		if (enemy.getAbilityCount() > 0) {
			if (enemy.getAbilityType(0) == AbilityType::Heal && enemy.getHealth() < enemy.getMaxHealth()) {
				if (enemy.useAbility(0)) field.recordAction({GameEvent::Type::EnemyHeal, position});
			} else if (enemy.getAbilityType(0) == AbilityType::Teleport) {
				Position best = findTeleportDestination(position, playerPosition);
				if (best.x != position.x || best.y != position.y) {
					targetSelection.setTarget(best);
					if (enemy.useAbility(0)) field.recordAction({GameEvent::Type::EnemyTeleport, position, best});
					targetSelection.clear();
				}
			}
		}
		moveTowards(enemy, playerPosition, movement);
	}
}

void LevelSession::moveFriends() {
	for (Robot& ally : friends) {
		if (!ally.isAlive()) continue;
		Position position = field.findRobot(ally);
		if (!field.isValidPosition(position)) continue;
		Robot* nearest = findNearestEnemy(position);
		if (nearest) moveTowards(ally, field.findRobot(*nearest), ally.getSpeed());
	}
}
