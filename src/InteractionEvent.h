#pragma once
#include <string>
struct InteractionEvent {
	bool healing;
	int fromX, fromY;
	int toX, toY;
	int healthBefore, healthAfter;
	int otherHealthBefore, otherHealthAfter;
	bool abilityAttack = false;
	int energyBefore = 0, energyAfter = 0;
	std::string statusName;
};
