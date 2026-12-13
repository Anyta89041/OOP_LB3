#include "Robot.h"
#include "GameLimits.h"
#include <stdexcept>
#include <utility>
#include <algorithm>
#include <limits>

Robot::Robot(Team team, int maxHealth, int attack, int maxEnergy, int experienceToNextRank, int speed) {
	const GameLimits limits;

	if (maxHealth <= 0 || maxHealth > limits.MaxValue || attack <= 0 || attack > limits.MaxValue ||
		maxEnergy <= 0 || maxEnergy > limits.MaxValue || experienceToNextRank <= 0 ||
		experienceToNextRank > limits.MaxValue || speed <= 0 || speed > limits.MaxSpeed) {
		throw std::invalid_argument("Некорректные характеристики робота");
	}
	this->team = team;
	this->maxHealth = maxHealth;
	this->attack = attack;
	this->maxEnergy = maxEnergy;
	this->experienceToNextRank = experienceToNextRank;
	this->health = maxHealth;
	this->energy = maxEnergy;
	this->experience = 0;
	this->rank = 1;
	this->speed = speed;
}

Team Robot::getTeam() const {
	return team;
}

int Robot::getHealth() const {
	return health;
}

int Robot::getMaxHealth() const {
	return maxHealth;
}

int Robot::getAttack() const {
	const GameLimits limits;
	long long totalBonus = 0;
	for (const auto& status : statuses) {
		totalBonus += std::visit([](const Status& effect) {
			return effect.isExpired() ? 0 : effect.getAttackBonus();
		}, status);
	}
	return static_cast<int>(std::min(static_cast<long long>(limits.MaxValue), attack + totalBonus));
}

int Robot::getEnergy() const {
	return energy;
}

int Robot::getMaxEnergy() const {
	return maxEnergy;
}

int Robot::getExperience() const {
	return experience;
}

int Robot::getExperienceToNextRank() const {
	return experienceToNextRank;
}

int Robot::getRank() const {
	return rank;
}

int Robot::getSpeed() const {
	for (const auto& status : statuses) {
		bool blocked = std::visit([](const Status& effect) {
			return !effect.isExpired() && effect.blocksMovement();
		}, status);
		if (blocked) {
			return 0;
		}
	}
	return speed;
}

void Robot::takeDamage(int damage) {
	if (damage < 0) {
		throw std::invalid_argument("Значение не должно быть отрицательным");
	}
	int actualDamage = damage;
	for (auto& status : statuses) {
		actualDamage = std::visit([actualDamage](Status& effect) {
			return effect.isExpired() ? actualDamage : effect.absorbDamage(actualDamage);
		}, status);
	}

	if (actualDamage < health) {
		health -= actualDamage;
	}
	else {
		health = 0;
	}
}

void Robot::heal(int cure) {
	if (cure < 0) {
		throw std::invalid_argument("Значение не должно быть отрицательным");
	}
	if (isAlive()) health += std::min(cure, maxHealth - health);
}

bool Robot::spendEnergy(int amount) {
	if (amount < 0){
		throw std::invalid_argument("Значение не должно быть отрицательным");
	}
	if (!isAlive()) {
		return false;
	}
	if (amount <= energy) {
		energy-=amount;
		return true;
	}
	else {
		return false;
	}
}

void Robot::restoreEnergy(int amount) {
	if (amount < 0){
		throw std::invalid_argument("Значение не должно быть отрицательным");
	}
	energy += std::min(amount, maxEnergy - energy);
}

void Robot::addExperience(int amount) {
	const GameLimits limits;
	if (amount < 0){
		throw std::invalid_argument("Значение не должно быть отрицательным");
	}
	if (!isAlive())
		return;
	long long total = static_cast<long long>(experience) + amount;
	long long rankCount = total / experienceToNextRank;
	experience = static_cast<int>(total % experienceToNextRank);

	int increase = static_cast<int>(std::min(rankCount, static_cast<long long>(limits.MaxRank) - rank));
	if (increase > 0) rankUp(increase);
}

void Robot::rankUp(int count) {
	const GameLimits limits;
	const long long attackIncrease = 5;
	const long long healthIncrease = 20;
	const long long energyIncrease = 10;
	rank += count;
	attack = std::min(static_cast<long long>(limits.MaxValue), static_cast<long long>(attack) + attackIncrease * count);
	maxHealth = std::min(static_cast<long long>(limits.MaxValue), static_cast<long long>(maxHealth) + healthIncrease * count);
	maxEnergy = std::min(static_cast<long long>(limits.MaxValue), static_cast<long long>(maxEnergy) + energyIncrease * count);
	health = maxHealth;
	energy = maxEnergy;
}

bool Robot::dealDamage(Robot& target, int damage, int energyCost) {
	const int killExperience = 50;
	if (!isAlive() || !target.isAlive() || this == &target ||
		damage <= 0 || !spendEnergy(energyCost)) {
		return false;
	}
	target.takeDamage(damage);
	if (!target.isAlive() && team != target.getTeam()) {
		addExperience(killExperience);
	}
	return true;
}

bool Robot::attackRobot(Robot& robot) {
	const int attackEnergyCost = 10;
	return team != robot.getTeam() && dealDamage(robot, getAttack(), attackEnergyCost);
}

bool Robot::healRobot(Robot& robot) {
	const int healAmount = 20;
	if (this->team == robot.getTeam()) {
		this->heal(healAmount);
		robot.heal(healAmount);
		return true;
	}
	return false;
}

bool Robot::interact(Robot& robot) {
	if (this == &robot){
		return false;
	}
	if (!this->isAlive() || !robot.isAlive()) {
		return false;
	}
	if(this->team == robot.team) {
		return healRobot(robot);
	}
	else {
		return attackRobot(robot);
	}
}

bool Robot::isAlive() const {
	return health > 0;
}

bool Robot::addAbility(AbilityValue ability) {
	for (const auto& current : abilities) {
		if (current.index() == ability.index())
			return false;
	}
	abilities.push_back(std::move(ability));
	return true;
}

AbilityType Robot::getAbilityType(int index) const {
	if (index < 0 || index >= getAbilityCount())
		throw std::out_of_range("Номер способности");
	const AbilityValue& ability = abilities[index];
	if (std::holds_alternative<HealAbility>(ability))
		return AbilityType::Heal;
	if (std::holds_alternative<AreaAttack>(ability))
		return AbilityType::Area;
	if (std::holds_alternative<RangedAttack>(ability))
		return AbilityType::Ranged;
	return AbilityType::Teleport;
}

bool Robot::useAbility(int index) {
	if (!isAlive() || index < 0 ||
		index >= static_cast<int>(abilities.size())) {
		return false;
	}
	removeExpiredStatuses();
	bool blocked = false;
	for (auto& status : statuses) {
		if (std::visit([](Status& effect) {
			return effect.blockAbility();
		}, status)) {
			blocked = true;
			break;
		}
	}
	if (blocked) {
		removeExpiredStatuses();
		return false;
	}
	return std::visit([this](Ability& ability) {
		return ability.use(*this);
	}, abilities[index]);
}

bool Robot::upgradeAbility(int index) {
	if (index < 0 || index >= static_cast<int>(abilities.size())) {
		return false;
	}
	std::visit([](Ability& ability) {
		ability.upgrade();
	}, abilities[index]);
	return true;
}

int Robot::getAbilityCount() const {
	return static_cast<int>(abilities.size());
}

std::string Robot::getAbilityName(int index) const {
	if (index < 0 ||
		index >= static_cast<int>(abilities.size())) {
		return "";
	}
	return std::visit([](const Ability& ability) {
		return ability.getName();
	}, abilities[index]);
}

void Robot::addStatus(StatusValue status) {

	Status& incoming = std::visit([](Status& effect) -> Status& {
		return effect;
	}, status);
	if (!isAlive() || incoming.isExpired() || !incoming.canApplyTo(*this)) {
		return;
	}
	removeExpiredStatuses();
	for (auto& current : statuses) {
		bool merged = std::visit([&incoming](Status& effect) {
			return effect.mergeFrom(incoming);
		}, current);
		if (merged) {
			return;
		}
	}
	incoming.onApply(*this);
	if (!incoming.isExpired()) {
		statuses.push_back(std::move(status));
	}
}

void Robot::removeExpiredStatuses() {
	for (auto it = statuses.begin(); it != statuses.end();) {
		if (std::visit([](const Status& effect) {
			return effect.isExpired();
		}, *it)) {
			it = statuses.erase(it);
		}
		else {
			++it;
		}
	}
}

void Robot::updateStatuses() {

	for (auto& status : statuses) {
		if (!isAlive()) {
			break;
		}
		std::visit([this](Status& effect) {
			if (!effect.isExpired()) {
				effect.onTurn(*this);
			}
		}, status);
	}
	removeExpiredStatuses();
}

int Robot::getStatusCount() const {
	int count = 0;
	for (const auto& status : statuses) {
		if (!std::visit([](const Status& effect) {
			return effect.isExpired();
		}, status)) {
			++count;
		}
	}
	return count;
}

std::string Robot::getStatusName(int index) const {
	if (index < 0) {
		return "";
	}
	for (const auto& status : statuses) {
		const Status& effect = std::visit([](const Status& value) -> const Status& {
			return value;
		}, status);
		if (!effect.isExpired()) {
			if (index == 0) {
				return effect.getName();
			}
			--index;
		}
	}
	return "";
}

void Robot::resetForLevel(bool keepStatuses) {
	energy = maxEnergy;
	if (!keepStatuses) statuses.clear();
}
