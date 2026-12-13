#pragma once
#include "LevelGenerator.h"
#include "GameRules.h"
#include <stdexcept>

template<int Count = GameRules{}.randomLevelCount>
class RandomLevels {
private:
	static_assert(Count > 0, "Количество уровней положительно");
	LevelGenerator generator;
	std::mt19937& rng;
public:
	explicit RandomLevels(std::mt19937& rng) : rng(rng) {}
	bool hasLevel(int number) const {
		return number >= 1 && number <= Count;
	}
	LevelSpec generate(int number) const {
		if (!hasLevel(number))
			throw std::invalid_argument("Нет уровня");
		return generator.randomLevel(number, rng);
	}
};
