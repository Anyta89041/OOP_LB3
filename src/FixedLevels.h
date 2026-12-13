#pragma once
#include "LevelSpec.h"
#include <string>
#include <vector>

class FixedLevels {
private:
	std::vector<std::string> paths;
public:
	FixedLevels();
	bool hasLevel(int number) const;
	LevelSpec generate(int number) const;
};
