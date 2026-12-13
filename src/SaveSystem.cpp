#include "LevelValidator.h"
#include "SaveSystem.h"
#include "AbilityChoice.h"
#include "GameMode.h"
#include "GameRules.h"
#include "GameLimits.h"
#include "FixedLevels.h"
#include <fstream>
#include <stdexcept>
#include <filesystem>
#include <limits>

int SaveSystem::number(std::istream& in, int low, int high) const {
	int value;
	if (!(in >> value) || value < low || value > high) {
		throw std::runtime_error("Некорректное число в сохранении");
	}
	return value;
}

void SaveSystem::writeItem(std::ostream& out, const ItemValue& value) const {
	if (const auto* item = std::get_if<HealthPotion>(&value)) {
		out << HealthCode << ' ' << item->healAmount << ' ';
	} else if (const auto* item = std::get_if<EnergyPotion>(&value)) {
		out << EnergyCode << ' ' << item->energyAmount << ' ';
	} else if (const auto* item = std::get_if<AttackBoost>(&value)) {
		out << BoostCode << ' ' << item->attackBonus << ' ' << item->duration << ' ';
	} else {
		throw std::runtime_error("Неизвестный тип предмета");
	}
}

ItemValue SaveSystem::readItem(std::istream& in) const {
	const GameLimits limits;
	int type = number(in, HealthCode, BoostCode);
	int amount = number(in, 1, limits.MaxValue);
	if (type == HealthCode)
		return HealthPotion(amount);
	if (type == EnergyCode)
		return EnergyPotion(amount);
	return AttackBoost(amount, number(in, 1, limits.MaxValue));
}

void SaveSystem::writeStatus(std::ostream& out, const StatusValue& value) const {
	if (const auto* status = std::get_if<SlowStatus>(&value)) {
		out << SlowCode << ' ' << status->remainingTurns << ' ';
	} else if (const auto* status = std::get_if<OverloadStatus>(&value)) {
		out << OverloadCode << ' ' << status->consumed << ' ';
	} else if (const auto* status = std::get_if<BurningStatus>(&value)) {
		out << BurningCode << ' ' << status->damage << ' ' << status->remainingTurns << ' ';
	} else if (const auto* status = std::get_if<ShieldStatus>(&value)) {
		out << ShieldCode << ' ' << status->protection << ' ';
	} else if (const auto* status = std::get_if<AttackBoostStatus>(&value)) {
		out << AttackBoostCode << ' ' << status->attackBonus << ' ' << status->remainingTurns << ' ';
	} else if (const auto* status = std::get_if<ItemPickupStatus>(&value)) {
		out << PickupCode << ' ';
		writeItem(out, status->item);
	} else {
		throw std::runtime_error("Неизвестный тип статуса");
	}
}

std::optional<StatusValue> SaveSystem::readStatus(std::istream& in, LevelSession& state) const {
	const GameLimits limits;
	int type = number(in, NoStatus, PickupCode);
	if (type == NoStatus)
		return std::nullopt;
	if (type == PickupCode) {
		return ItemPickupStatus(readItem(in), state.inventory, state.player);
	}
	if (type == OverloadCode) {
		if (number(in, 0, 1) != 0)
			throw std::runtime_error("Истёкшая перегрузка в сохранении");
		return OverloadStatus();
	}
	int amount = number(in, 1, limits.MaxValue);
	if (type == SlowCode) {
		SlowStatus status;
		status.remainingTurns = amount;
		return status;
	}
	if (type == BurningCode)
		return BurningStatus(amount, number(in, 1, limits.MaxValue));
	if (type == ShieldCode)
		return ShieldStatus(amount);
	return AttackBoostStatus(amount, number(in, 1, limits.MaxValue));
}

void SaveSystem::writeAbility(std::ostream& out, const AbilityValue& value) const {
	if (const auto* ability = std::get_if<HealAbility>(&value)) {
		out << HealChoice << ' ' << ability->healAmount << ' ' << ability->energyCost << ' ';
	} else if (const auto* ability = std::get_if<RangedAttack>(&value)) {
		out << RangedChoice << ' ' << ability->damage << ' ' << ability->energyCost << ' ';
	} else if (const auto* ability = std::get_if<AreaAttack>(&value)) {
		out << AreaChoice << ' ' << ability->damage << ' ' << ability->energyCost << ' ' << ability->radius << ' ';
	} else if (const auto* ability = std::get_if<TeleportAbility>(&value)) {
		out << TeleportChoice << ' ' << ability->radius << ' ' << ability->energyCost << ' ';
	} else {
		throw std::runtime_error("Неизвестный тип способности");
	}
}

AbilityValue SaveSystem::readAbility(std::istream& in, LevelSession& state) const {
	const GameLimits limits;
	int type = number(in, HealChoice, TeleportChoice);
	int amount = number(in, 1, limits.MaxValue);
	int cost = number(in, 1, limits.MaxValue);
	switch (type) {
		case HealChoice:
			return HealAbility(amount, cost);
		case RangedChoice:
			return RangedAttack(amount, cost, state.field, state.targetSelection);
		case AreaChoice:
			return AreaAttack(amount, cost, number(in, 1, limits.MaxAreaRadius), state.field);
		case TeleportChoice:
			return TeleportAbility(amount, cost, state.field, state.targetSelection);
		default:
			throw std::runtime_error("Неизвестная способность");
	}
}

void SaveSystem::writeRobot(std::ostream& out, const Robot& robot, const GameField& field) const {
	Position position = field.findRobot(robot);
	out << static_cast<int>(robot.team) << ' ' << robot.health << ' ' << robot.maxHealth << ' '
		<< robot.attack << ' ' << robot.energy << ' ' << robot.maxEnergy << ' '
		<< robot.experience << ' ' << robot.experienceToNextRank << ' ' << robot.rank << ' '
		<< robot.speed << ' ' << position.x << ' ' << position.y << ' ' << robot.abilities.size() << ' ';
	for (const auto& ability : robot.abilities) writeAbility(out, ability);
	out << robot.getStatusCount() << ' ';
	for (const auto& status : robot.statuses) {
		if (!std::visit([](const Status& effect) {
			return effect.isExpired();
		}, status)) {
			writeStatus(out, status);
		}
	}
	out << '\n';
}

Position SaveSystem::readRobot(std::istream& in, Robot& robot, LevelSession& state) const {
	const GameLimits limits;
	if (number(in, 0, 1) != static_cast<int>(robot.team)) {
		throw std::runtime_error("Неверная команда робота");
	}
	robot.health = number(in, 0, limits.MaxValue);
	robot.maxHealth = number(in, 1, limits.MaxValue);
	robot.attack = number(in, 1, limits.MaxValue);
	robot.energy = number(in, 0, limits.MaxValue);
	robot.maxEnergy = number(in, 1, limits.MaxValue);
	robot.experience = number(in, 0, limits.MaxValue);
	robot.experienceToNextRank = number(in, 1, limits.MaxValue);
	robot.rank = number(in, 1, limits.MaxRank);
	robot.speed = number(in, 1, limits.MaxSpeed);
	if (robot.health > robot.maxHealth || robot.energy > robot.maxEnergy ||
		robot.experience >= robot.experienceToNextRank) {
		throw std::runtime_error("Нарушен инвариант характеристик робота");
	}
	Position position{number(in, -1, state.field.getWidth() - 1),
		number(in, -1, state.field.getHeight() - 1)};
	int abilityCount = number(in, 0, static_cast<int>(std::variant_size_v<AbilityValue>));
	for (int i = 0; i < abilityCount; ++i) {

		if (!robot.addAbility(readAbility(in, state)))
			throw std::runtime_error("Повтор способности");
	}

	int statusCount = number(in, 0, std::numeric_limits<int>::max());
	for (int i = 0; i < statusCount; ++i) {
		auto status = readStatus(in, state);
		if (!status || std::holds_alternative<ItemPickupStatus>(*status)) {
			throw std::runtime_error("Некорректный статус робота");
		}
		for (const auto& current : robot.statuses) {
			if (current.index() == status->index() && !std::holds_alternative<AttackBoostStatus>(*status)) {
				throw std::runtime_error("Повтор объединяемого статуса");
			}
		}

		robot.statuses.push_back(std::move(*status));
	}
	if (robot.isAlive() != state.field.isValidPosition(position) ||
		(!robot.isAlive() && (position.x != -1 || position.y != -1))) {
		throw std::runtime_error("Некорректная позиция робота");
	}
	return position;
}

void SaveSystem::writeField(std::ostream& out, const GameField& field) const {
	out << field.getWidth() << ' ' << field.getHeight() << '\n';
	for (int y = 0; y < field.getHeight(); ++y) {
		for (int x = 0; x < field.getWidth(); ++x) {
			const Cell& cell = field.getCell(x, y);
			out << cell.passable << ' ' << cell.factory << ' ' << cell.movementCost << ' ';
			if (cell.firstStatus) writeStatus(out, *cell.firstStatus);
			else out << NoStatus << ' ';
			if (cell.secondStatus) writeStatus(out, *cell.secondStatus);
			else out << NoStatus << ' ';
			out << '\n';
		}
	}
}

void SaveSystem::readField(std::istream& in, LevelSession& state, int factoryX, int factoryY) const {
	const GameRules rules;
	const GameLimits limits;
	int width = number(in, limits.MinFieldSize, limits.MaxFieldSize);
	int height = number(in, limits.MinFieldSize, limits.MaxFieldSize);
	state.field.reset(width, height);
	int factoryCells = 0;
	for (int y = 0; y < height; ++y) {
		for (int x = 0; x < width; ++x) {
			Cell& cell = state.field.getCell(x, y);
			bool passable = number(in, 0, 1) != 0;
			bool factory = number(in, 0, 1) != 0;
			cell.setPassable(passable);
			cell.setMovementCost(number(in, 1, rules.maxMovementCost));
			cell.firstStatus = readStatus(in, state);
			cell.secondStatus = readStatus(in, state);
			if (!passable && cell.hasStatuses())
				throw std::runtime_error("Статус на препятствии");
			if (factory) {
				if (passable || x < factoryX || x > factoryX + 1 || y < factoryY || y > factoryY + 1) {
					throw std::runtime_error("Некорректная клетка завода");
				}
				cell.setFactory(true);
				++factoryCells;
			}
		}
	}
	if (factoryCells != (state.factoryEnabled ? rules.factorySize * rules.factorySize : 0))
		throw std::runtime_error("Некорректный завод");
}

void SaveSystem::writeGroup(std::ostream& out, const std::deque<Robot>& robots, const GameField& field) const {
	out << robots.size() << '\n';
	for (const Robot& robot : robots) writeRobot(out, robot, field);
}

void SaveSystem::readGroup(std::istream& in, std::deque<Robot>& robots, Team team, LevelSession& state) const {
	const GameLimits limits;
	int count = number(in, team == Team::Enemy ? 1 : 0, limits.MaxStoredObjects);
	for (int i = 0; i < count; ++i) {
		robots.emplace_back(team, 1, 1, 1, 1, 1);
		Robot& robot = robots.back();
		Position position = readRobot(in, robot, state);
		if (team == Team::Enemy) {
			if (robot.abilities.size() != 1 ||
				(!std::holds_alternative<HealAbility>(robot.abilities.front()) &&
				 !std::holds_alternative<TeleportAbility>(robot.abilities.front()))) {
				throw std::runtime_error("Некорректные способности врага");
			}
		} else if (!robot.abilities.empty()) {
			throw std::runtime_error("Некорректные способности союзника");
		}
		if (robot.isAlive() && !state.field.placeRobot(robot, position.x, position.y)) {
			throw std::runtime_error("Некорректная или занятая клетка робота");
		}
	}
}

void SaveSystem::writeSession(std::ostream& out, int mode, const LevelSession& state) const {
	out << "ROBOT3 " << formatVersion << '\n' << mode << ' ' << state.level << ' ' << state.difficulty << ' '
		<< state.modifiers << ' ' << state.remainingMovement << ' ' << state.handledRank << ' '
		<< state.abilityUses << ' ' << state.view << ' ' << state.factoryEnabled << ' '
		<< state.factory.x << ' ' << state.factory.y << ' ' << state.factory.spawnInterval << ' '
		<< state.factory.turnCounter << '\n' << state.field.random() << '\n';
	writeField(out, state.field);
	writeRobot(out, state.player, state.field);
	writeGroup(out, state.enemies, state.field);
	writeGroup(out, state.friends, state.field);
	out << state.inventory.items.size() << '\n';
	for (const auto& item : state.inventory.items) writeItem(out, item);
	out << "END\n";
}

bool SaveSystem::validLevel(int mode, int level) const {
	if (level < 1)
		return false;
	const GameRules rules;
	switch (mode) {
		case FixedMode:
			return FixedLevels().hasLevel(level);
		case RandomMode:
			return level <= rules.randomLevelCount;
		case EndlessMode:
			return true;
		default:
			return false;
	}
}

void SaveSystem::readSession(std::istream& in, int mode, LevelSession& state) const {
	const GameLimits limits;
	state.level = number(in, 1, std::numeric_limits<int>::max());
	if (!validLevel(mode, state.level)) {
		throw std::runtime_error("Нет такого уровня");
	}
	const GameRules rules;
	state.difficulty = number(in, 0, rules.maxDifficulty);
	const int allModifiers = LevelSession::OneAbility | LevelSession::RandomStatus |
		LevelSession::KeepStatuses | LevelSession::NoUpgrade;
	state.modifiers = number(in, 0, allModifiers);
	int modifierCount = 0;
	for (auto modifier : {LevelSession::OneAbility, LevelSession::RandomStatus,
		LevelSession::KeepStatuses, LevelSession::NoUpgrade}) {
		if (state.hasModifier(modifier)) ++modifierCount;
	}
	if (modifierCount != state.difficulty)
		throw std::runtime_error("Некорректные модификаторы сложности");
	state.remainingMovement = number(in, 0, limits.MaxSpeed);
	state.handledRank = number(in, 1, limits.MaxRank);
	state.abilityUses = number(in, 0, limits.MaxRank);
	if (state.hasModifier(LevelSession::OneAbility) && state.abilityUses > 1) {
		throw std::runtime_error("Нарушено ограничение использования способностей");
	}
	state.view = number(in, static_cast<int>(ViewMode::Normal), static_cast<int>(ViewMode::Statuses));
	state.factoryEnabled = number(in, 0, 1) != 0;
	int factoryX = number(in, 0, limits.MaxFieldSize - 1);
	int factoryY = number(in, 0, limits.MaxFieldSize - 1);
	int period = number(in, 1, limits.MaxFactoryInterval);
	state.factory = RobotFactory(factoryX, factoryY, period);
	state.factory.turnCounter = number(in, 0, period - 1);
	if (!(in >> state.field.random()))
		throw std::runtime_error("Генератор случайных чисел повреждён");
	readField(in, state, factoryX, factoryY);
	Position playerPosition = readRobot(in, state.player, state);
	if (!state.player.isAlive() || state.handledRank > state.player.rank ||
		state.remainingMovement > state.player.speed ||
		state.player.getAbilityCount() > state.handledRank ||
		(state.player.getAbilityCount() == 0 &&
			(state.player.rank != 1 || state.player.experience != 0 || state.abilityUses != 0)) ||
		!state.field.placeRobot(state.player, playerPosition.x, playerPosition.y)) {
		throw std::runtime_error("Некорректное состояние игрока");
	}

	LevelSpec layout;
	layout.rows.assign(state.field.getHeight(), std::string(state.field.getWidth(), '.'));
	for (int y = 0; y < state.field.getHeight(); ++y) {
		for (int x = 0; x < state.field.getWidth(); ++x) {
			if (!state.field.getCell(x, y).isPassable()) layout.rows[y][x] = '#';
		}
	}
	layout.rows[playerPosition.y][playerPosition.x] = 'P';
	if (!LevelValidator().isConnected(layout))
		throw std::runtime_error("Недоступные клетки в сохранении");
	readGroup(in, state.enemies, Team::Enemy, state);
	readGroup(in, state.friends, Team::Player, state);
	int itemCount = number(in, 0, std::numeric_limits<int>::max());
	for (int i = 0; i < itemCount; ++i) state.inventory.addItem(readItem(in));
	std::string marker;
	if (!(in >> marker) || marker != "END" || (in >> marker) || !in.eof()) {
		throw std::runtime_error("Некорректный конец файла");
	}
}

void SaveSystem::save(const std::string& path, int mode, const LevelSession& state) const {
	if (!state.player.isAlive() || !validLevel(mode, state.level)) {
		throw std::runtime_error("Нельзя сохранить игру");
	}

	std::string temporary = path + ".tmp";
	try {
		std::ofstream out(temporary);
		if (!out)
			throw std::runtime_error("Не удалось открыть файл для записи");
		writeSession(out, mode, state);
		out.close();
		if (!out)
			throw std::runtime_error("Ошибка записи сохранения");
		std::filesystem::rename(temporary, path);
	} catch (...) {
		std::error_code ignored;
		std::filesystem::remove(temporary, ignored);
		throw;
	}
}

std::pair<int, std::unique_ptr<LevelSession>> SaveSystem::load(const std::string& path) const {
	std::ifstream in(path);
	if (!in)
		throw std::runtime_error("Файл сохранения не найден или недоступен: " + path);
	std::string marker;
	if (!(in >> marker) || marker != "ROBOT3" || number(in, formatVersion, formatVersion) != formatVersion) {
		throw std::runtime_error("Неверный формат сохранения");
	}
	int mode = number(in, FixedMode, EndlessMode);
	auto state = std::make_unique<LevelSession>();
	readSession(in, mode, *state);

	return {mode, std::move(state)};
}
