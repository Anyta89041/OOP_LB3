#pragma once
#include <variant>
#include "SlowStatus.h"
#include "OverloadStatus.h"
#include "BurningStatus.h"
#include "ShieldStatus.h"
#include "AttackBoostStatus.h"
#include "ItemPickupStatus.h"

using StatusValue = std::variant<
	SlowStatus,
	OverloadStatus,
	BurningStatus,
	ShieldStatus,
	AttackBoostStatus,
	ItemPickupStatus
>;
