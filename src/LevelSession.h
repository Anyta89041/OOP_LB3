#pragma once
#include "GameField.h"
#include "GameRules.h"
#include "ViewMode.h"
#include "TargetSelection.h"
#include "Inventory.h"
#include "RobotFactory.h"
#include "LevelSpec.h"
#include <deque>
#include <random>
class LevelSession {
public:
	enum Modifier { OneAbility = 1, RandomStatus = 2, KeepStatuses = 4, NoUpgrade = 8 };
private:
	friend class SaveSystem;
	const GameRules rules;
	GameField field{rules.fieldWidth, rules.fieldHeight};
	TargetSelection targetSelection;
	Robot player{Team::Player, rules.playerHealth, rules.playerAttack, rules.playerEnergy,
		rules.playerExperienceToRank, rules.playerSpeed};
	std::deque<Robot> enemies;
	std::deque<Robot> friends;
	Inventory inventory;
	RobotFactory factory{rules.factoryX, rules.factoryY, rules.factoryInterval};
	int remainingMovement = rules.playerSpeed;
	int handledRank = 1;
	int level = 1;
	int difficulty = 0;
	int modifiers = 0;
	int abilityUses = 0;
	bool factoryEnabled=false;
	int view=0;
	AbilityValue createAbility(int choice);
	void finishRobotTurn(Robot& robot);
	void moveEnemies();
	void moveFriends();
	void moveTowards(Robot& robot, const Position& target, int movement);
	int distanceBetween(const Position&,const Position&);
	Position stepTowards(const Position& from, const Position& target);
	bool moveOneStep(const Position&,const Position&,int&);
	Robot* findNearestEnemy(const Position&);
	Position findTeleportDestination(const Position&,const Position&);
public:
	LevelSession()=default;
	LevelSession(const LevelSession&)=delete;
	LevelSession& operator=(const LevelSession&)=delete;
	void startLevel(const LevelSpec& spec,int number);
	void setDifficulty(int d);
	bool isVictory() const;
	bool isDefeat() const;
	void makeTurn();
	bool move(int dx,int dy);
	bool useAbility(int index,Position target);
	bool useItem(int index);
	bool chooseAbility(int choice,bool upgrade);
	bool pendingRank() const;
	bool hasModifier(Modifier modifier) const {
		return (modifiers & modifier) != 0;
	}
	std::string getModifierDescription() const;
	int getLevel() const {
		return level;
	}
	int getMovement() const {
		return remainingMovement;
	}
	int getView() const {
		return view;
	}
	void setView(int v){if(v >= static_cast<int>(ViewMode::Normal) && v <= static_cast<int>(ViewMode::Statuses))view=v;}
	const Robot& getPlayer() const {
		return player;
	}
	const GameField& getField() const {
		return field;
	}
	const Inventory& getInventory() const {
		return inventory;
	}
	std::vector<InteractionEvent> takeEvents() {
		return field.takeEvents();
	}
	std::vector<GameEvent> takeActions() {
		return field.takeActions();
	}
	int getModifiers()const {
		return modifiers;
	}
	std::mt19937& random() {
		return field.random();
	}
};
