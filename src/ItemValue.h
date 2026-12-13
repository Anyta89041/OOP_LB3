#pragma once
#include <variant>
#include "HealthPotion.h"
#include "EnergyPotion.h"
#include "AttackBoost.h"

using ItemValue = std::variant<
	HealthPotion,
	EnergyPotion,
	AttackBoost
>;
