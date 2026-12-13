#pragma once
#include "LevelSpec.h"
#include <random>

class LevelGenerator {
public:
	LevelSpec randomLevel(int level, std::mt19937& generator) const;
};
