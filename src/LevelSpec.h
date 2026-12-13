#pragma once
#include <vector>
#include <string>

struct LevelSpec {
	std::vector<std::string> rows;
	int enemyRank = 1;
	int statusDifficulty = 0;
	bool generateStatuses = true;

};
