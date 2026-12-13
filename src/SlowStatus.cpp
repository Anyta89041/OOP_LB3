#include "SlowStatus.h"
#include "GameLimits.h"

void SlowStatus::onTurn(Robot&) {
	if (remainingTurns > 0) {
		--remainingTurns;
	}
}

bool SlowStatus::isExpired() const {
	return remainingTurns == 0;
}

std::string SlowStatus::getName() const {
	return "Замедление";
}

bool SlowStatus::blocksMovement() const {
	return !isExpired();
}

bool SlowStatus::mergeFrom(const Status& other) {
	const GameLimits limits;
	const auto* slow = dynamic_cast<const SlowStatus*>(&other);
	if (!slow) {
		return false;
	}
	remainingTurns += std::min(slow->remainingTurns, limits.MaxValue - remainingTurns);
	return true;
}
