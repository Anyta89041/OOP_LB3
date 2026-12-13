#pragma once
#include "StatusValue.h"
#include <random>

class StatusGenerator {
public:
	StatusValue generate(std::mt19937& generator) const;
};
