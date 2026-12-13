#pragma once
#include <variant>
#include "AbilityType.h"
#include "HealAbility.h"
#include "AreaAttack.h"
#include "RangedAttack.h"
#include "TeleportAbility.h"

using AbilityValue = std::variant<
	HealAbility,
	AreaAttack,
	RangedAttack,
	TeleportAbility
>;
