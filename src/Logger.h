#pragma once
#include "LoggerInterface.h"
#include <string>
#include <stdexcept>

template<class Output>
class Logger : public LoggerInterface {
private:
	int mask;
	Output output;

	std::string coordinates(Position p) const {
		return "(" + std::to_string(p.x) + "," + std::to_string(p.y) + ")";
	}

	std::string abilityName(AbilityType ability) const {
		switch (ability) {
			case AbilityType::Heal:
				return "Лечение";
			case AbilityType::Area:
				return "Удар вокруг";
			case AbilityType::Ranged:
				return "Дальний удар";
			case AbilityType::Teleport:
				return "Телепортация";
		}
		return "Неизвестная способность";
	}

	std::string describe(const GameEvent& event) const {
		using Type = GameEvent::Type;
		switch (event.type) {
			case Type::Move:
				return "Перемещение " + coordinates(event.from) + " -> " + coordinates(event.to);
			case Type::Interaction:
				return "Взаимодействие " + coordinates(event.from) + " -> " + coordinates(event.to);
			case Type::AbilityAttack:
				return "Атака способностью " + coordinates(event.from) + " -> " + coordinates(event.to);
			case Type::PlayerAbility:
				return "Игрок применил " + abilityName(event.ability) + "; цель " + coordinates(event.to);
			case Type::RankBonus:
				return "Выбран бонус ранга";
			case Type::EnemySpawn:
				return "Завод создал врага";
			case Type::EnemyHeal:
				return "Враг " + coordinates(event.from) + " применил " + abilityName(AbilityType::Heal);
			case Type::EnemyTeleport:
				return "Враг " + coordinates(event.from) + " применил " + abilityName(AbilityType::Teleport) + "; цель " + coordinates(event.to);
		}
		return "Неизвестное событие";
	}

public:
	explicit Logger(int flags) : mask(flags) {
		const int allFlags = (1 << (static_cast<int>(LogCategory::GameError) + 1)) - 1;
		if (flags < 0 || flags > allFlags) {
			throw std::invalid_argument("Некорректная маска логов");
		}
	}

	bool log(LogCategory category, const std::string& text) const override {
		int index = static_cast<int>(category);
		if (index < 0 || index > static_cast<int>(LogCategory::GameError))
			return false;
		if (!(mask & (1 << index)))
			return true;
		const char* names[] = {"PROGRAM INFO", "GAME INFO", "PROGRAM ERROR", "GAME ERROR"};
		return output.write(category, std::string(names[index]) + ": " + text + '\n');
	}

	bool log(const GameEvent& event) const override {
		return log(LogCategory::GameInfo, describe(event));
	}
};
