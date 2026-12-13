#pragma once
#include "LevelSession.h"
#include <memory>
#include <iosfwd>
#include <optional>
#include <utility>

class SaveSystem {
private:
	enum ItemCode { HealthCode = 1, EnergyCode, BoostCode };
	enum StatusCode { NoStatus, SlowCode, OverloadCode, BurningCode, ShieldCode, AttackBoostCode, PickupCode };
	const int formatVersion = 1;
	bool validLevel(int mode, int level) const;
	int number(std::istream& in, int low, int high) const;
	void writeItem(std::ostream& out, const ItemValue& item) const;
	ItemValue readItem(std::istream& in) const;
	void writeStatus(std::ostream& out, const StatusValue& status) const;
	std::optional<StatusValue> readStatus(std::istream& in, LevelSession& state) const;
	void writeAbility(std::ostream& out, const AbilityValue& ability) const;
	AbilityValue readAbility(std::istream& in, LevelSession& state) const;
	void writeRobot(std::ostream& out, const Robot& robot, const GameField& field) const;
	Position readRobot(std::istream& in, Robot& robot, LevelSession& state) const;
	void writeField(std::ostream& out, const GameField& field) const;
	void readField(std::istream& in, LevelSession& state, int factoryX, int factoryY) const;
	void writeGroup(std::ostream& out, const std::deque<Robot>& robots, const GameField& field) const;
	void readGroup(std::istream& in, std::deque<Robot>& robots, Team team, LevelSession& state) const;
	void writeSession(std::ostream& out, int mode, const LevelSession& state) const;
	void readSession(std::istream& in, int mode, LevelSession& state) const;
public:
	void save(const std::string& path, int mode, const LevelSession& state) const;
	std::pair<int, std::unique_ptr<LevelSession>> load(const std::string& path) const;
};
