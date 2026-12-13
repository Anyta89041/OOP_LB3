#pragma once
#include "Robot.h"
#include "StatusValue.h"
#include <optional>
#include <random>

class Cell {
private:
	friend class SaveSystem;
	friend class GameField;
	bool passable;
	bool factory;
	int movementCost;
	Robot* robot;
	std::optional<StatusValue> firstStatus;
	std::optional<StatusValue> secondStatus;
	void setRobot(Robot* robot);

public:
	Cell(bool passable);
	bool isPassable() const;
	void setPassable(bool passable);
	bool isOccupied() const;
	Robot* getRobot();
	const Robot* getRobot() const;
	bool isFactory() const;
	void setFactory(bool factory);
	int getMovementCost() const;
	void setMovementCost(int movementCost);
	bool addStatus(StatusValue status);
	std::optional<StatusValue> takeRandomStatus(const Robot& robot);
	std::optional<StatusValue> takeRandomStatus(const Robot& robot, std::mt19937& generator);
	bool hasStatuses() const;
};
