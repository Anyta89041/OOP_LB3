#pragma once
#include <optional>
#include "Position.h"

class TargetSelection {
private:
	std::optional<Position> target;
public:
	void setTarget(Position position) { target = position; }
	void clear() { target.reset(); }
	std::optional<Position> getTarget() const {
		return target;
	}
};
