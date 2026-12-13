#pragma once
#include <deque>
#include <random>
#include "Robot.h"
#include "Position.h"
class GameField;
class TargetSelection;

class RobotFactory {
private:
	friend class SaveSystem;
	int x;
	int y;
	int spawnInterval;
	int turnCounter;
public:
	RobotFactory(int x, int y, int spawnInterval);
	bool createEnemy(GameField& field, std::deque<Robot>& enemies,
		TargetSelection& targetSelection, Position position, int rank, std::mt19937& generator) const;
	void makeTurn(GameField& field, std::deque<Robot>& enemies, TargetSelection& targetSelection, int rank, std::mt19937& generator);
};
