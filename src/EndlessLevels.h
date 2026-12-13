#pragma once
#include "LevelGenerator.h"

class EndlessLevels {
private:
	LevelGenerator generator;
	std::mt19937& rng;
public:
	explicit EndlessLevels(std::mt19937& rng) : rng(rng) {}
	bool hasLevel(int number) const {
		return number >= 1;
	}
	LevelSpec generate(int number) const {
		return generator.randomLevel(number, rng);
	}
};
