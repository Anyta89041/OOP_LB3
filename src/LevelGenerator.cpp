#include "LevelValidator.h"
#include "LevelGenerator.h"
#include "GameRules.h"
#include "GameLimits.h"
#include "Position.h"
#include <algorithm>
#include <stdexcept>

LevelSpec LevelGenerator::randomLevel(int level, std::mt19937& generator) const {
	const GameRules rules;
	const GameLimits limits;
	if (level < 1)
		throw std::invalid_argument("Некорректный номер уровня");
	LevelSpec spec;
	spec.rows.assign(rules.fieldHeight, std::string(rules.fieldWidth, '.'));

	for (int y = rules.factoryY; y < rules.factoryY + rules.factorySize; ++y) {
		for (int x = rules.factoryX; x < rules.factoryX + rules.factorySize; ++x) spec.rows[y][x] = 'Z';
	}
	std::vector<Position> freeCells;
	for (int y = 0; y < rules.fieldHeight; ++y) {
		for (int x = 0; x < rules.fieldWidth; ++x) {
			if (spec.rows[y][x] == '.') freeCells.push_back({x, y});
		}
	}
	std::shuffle(freeCells.begin(), freeCells.end(), generator);

	const int enemyCount = 3;
	const int allyCount = 2;
	const int moderateTerrainCount = 3;
	const int difficultTerrainCount = 3;
	const std::string markers = "P" + std::string(enemyCount, 'E') +
		std::string(allyCount, 'F') + "HBA" +
		std::string(moderateTerrainCount, '2') + std::string(difficultTerrainCount, '3');
	for (char marker : markers) {
		Position position = freeCells.back();
		freeCells.pop_back();
		spec.rows[position.y][position.x] = marker;
	}
	const int obstacleCount = 5;
	int obstacles = 0;
	const LevelValidator validator;
	for (const Position& position : freeCells) {
		spec.rows[position.y][position.x] = '#';
		if (!validator.isConnected(spec)) {
			spec.rows[position.y][position.x] = '.';
		} else if (++obstacles == obstacleCount) {
			break;
		}
	}
	spec.enemyRank = std::min(level, limits.MaxInitialEnemyRank);
	spec.statusDifficulty = level - 1;
	return spec;
}
