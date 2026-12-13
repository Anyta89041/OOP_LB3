#pragma once
#include "Position.h"
#include "AbilityType.h"

struct GameEvent {
	enum class Type { Move, Interaction, AbilityAttack, PlayerAbility,
		RankBonus, EnemySpawn, EnemyHeal, EnemyTeleport };
	Type type;
	Position from{};
	Position to{};
	AbilityType ability = AbilityType::Heal;
};
