#pragma once
#include "AbilityValue.h"
#include <vector>
#include <string>
#include "StatusValue.h"

enum class Team {
	Player,
	Enemy
};

class Robot {
private:
	friend class SaveSystem;
	Team team;
	int health;
	int maxHealth;
	int attack;
	int energy;
	int maxEnergy;
	int experience;
	int experienceToNextRank;
	int rank;
	int speed;

	void rankUp(int count);
	void removeExpiredStatuses();
	bool attackRobot(Robot& robot);
	bool healRobot(Robot& robot);

	std::vector<AbilityValue> abilities;
	std::vector<StatusValue> statuses;

public:
	Robot(Team team, int maxHealth, int attack, int maxEnergy, int experienceToNextRank, int speed);
	Robot(const Robot&) = delete;
	Robot& operator=(const Robot&) = delete;
	Team getTeam() const;
	int getHealth() const;
	int getMaxHealth() const;
	int getAttack() const;
	int getEnergy() const;
	int getMaxEnergy() const;
	int getExperience() const;
	int getExperienceToNextRank() const;
	int getRank() const;
	int getSpeed() const;
	void takeDamage(int damage);
	void heal(int cure);
	bool spendEnergy(int amount);
	void restoreEnergy(int amount);
	void addExperience(int amount);
	bool dealDamage(Robot& target, int damage, int energyCost = 0);
	bool interact(Robot& robot);
	bool isAlive() const;
	bool addAbility(AbilityValue ability);
	AbilityType getAbilityType(int index) const;
	bool useAbility(int index);
	bool upgradeAbility(int index);
	int getAbilityCount() const;
	std::string getAbilityName(int index) const;
	void addStatus(StatusValue status);
	void updateStatuses();
	void resetForLevel(bool keepStatuses);
	int getStatusCount() const;
	std::string getStatusName(int index) const;
};
