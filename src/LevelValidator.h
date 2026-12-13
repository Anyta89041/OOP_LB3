#pragma once
#include "LevelSpec.h"

class LevelValidator {
public:
	void validate(const LevelSpec& spec) const;
	bool isConnected(const LevelSpec& spec) const;
};
