#pragma once

struct GameRules {
	const int randomLevelCount = 3;
	const int fieldWidth = 10;
	const int fieldHeight = 10;
	const int factoryX = 4;
	const int factoryY = 3;
	const int factorySize = 2;
	const int factoryInterval = 7;
	const int maxMovementCost = 3;
	const int maxDifficulty = 2;
	const int healAmount = 20;
	const int healCost = 10;
	const int rangedDamage = 30;
	const int rangedCost = 15;
	const int rangedRadius = 3;
	const int areaDamage = 20;
	const int areaCost = 15;
	const int areaRadius = 1;
	const int teleportRadius = 5;
	const int teleportCost = 20;
	const int burningDamage = 5;
	const int burningTurns = 3;
	const int shieldProtection = 5;
	const int energyPerTurn = 20;
	const int playerHealth = 100;
	const int playerAttack = 25;
	const int playerEnergy = 60;
	const int playerExperienceToRank = 100;
	const int playerSpeed = 3;
};
