#pragma once
#include "GameField.h"
#include <map>
#include <string>
#include "ViewMode.h"

class Renderer {
protected:
	std::map<std::pair<int,std::string>,std::string> symbols;
	std::map<std::pair<int,std::string>,std::string> colors;
private:
	ViewMode mode = ViewMode::Normal;
public:
	bool configure(const std::string&) {
		return true;
	}
	void render(const GameField& field, const Robot& player) const;
	void renderRobotInfo(const Robot& robot) const;
	void renderAttack(int fromX, int fromY, int toX, int toY, int healthBefore, int healthAfter);
	void renderHeal(int fromX, int fromY, int toX, int toY, int healthBefore, int healthAfter, int otherHealthBefore, int otherHealthAfter);
	void renderSelfHeal(const Position& position, int healthBefore, int healthAfter) const;
	void renderAbilityAttack(const InteractionEvent& event);
	void show(const std::string& message) const;
	void setViewMode(ViewMode newMode);
};
