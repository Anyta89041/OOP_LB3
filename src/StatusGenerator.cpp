#include "StatusGenerator.h"
#include "GameRules.h"

StatusValue StatusGenerator::generate(std::mt19937& generator) const {
	const GameRules rules;
	enum StatusChoice { Slow, Overload, Burning, Shield };
	std::uniform_int_distribution<int> distribution(Slow, Shield);
	switch (distribution(generator)) {
		case Slow:
			return SlowStatus();
		case Overload:
			return OverloadStatus();
		case Burning:
			return BurningStatus(rules.burningDamage, rules.burningTurns);
		default:
			return ShieldStatus(rules.shieldProtection);
	}
}
