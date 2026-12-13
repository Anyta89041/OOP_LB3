#pragma once
#include "Cell.h"
#include <vector>
#include <random>
#include "Position.h"
#include "InteractionEvent.h"
#include "GameEvent.h"

class GameField {
private:
	friend class SaveSystem;
	int width;
	int height;
	std::vector<std::vector<Cell>> cells;
	std::vector<InteractionEvent> events;
	std::vector<GameEvent> actions;
	std::mt19937 randomGenerator{std::random_device{}()};

public:
	GameField(int width, int height);
	GameField(const GameField&) = delete;
	GameField& operator=(const GameField&) = delete;
	void reset(int width, int height);
	std::mt19937& random() {
		return randomGenerator;
	}
	const std::mt19937& random() const {
		return randomGenerator;
	}
	Cell& getCell(int x, int y);
	const Cell& getCell(int x, int y) const;
	void generateStatuses(std::mt19937& generator, int difficulty = 0);
	int getWidth() const;
	int getHeight() const;
	bool placeRobot(Robot& robot, int x, int y);
	enum class MovementMode { Step, Teleport };
	bool moveRobot(int fromX, int fromY, int toX, int toY,
				   MovementMode mode = MovementMode::Step);
	bool attackRobot(Robot& attacker, const Position& target, int damage,
					 int energyCost, StatusValue status);
	Position findRobot(const Robot& robot) const;
	void setCellPassable(int x, int y, bool passable);
	bool isInside(int x, int y) const;
	bool isValidPosition(const Position& position) const;
	std::vector<InteractionEvent> takeEvents();
	void recordAction(const GameEvent& action) { actions.push_back(action); }
	std::vector<GameEvent> takeActions();
	void removeDeadRobot(int x, int y);

};
