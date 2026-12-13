#include "LevelValidator.h"
#include "GameRules.h"
#include "GameLimits.h"
#include "Position.h"
#include <queue>
#include <stdexcept>

bool LevelValidator::isConnected(const LevelSpec& spec) const {
	const auto& rows = spec.rows;
	if (rows.empty() || rows.front().empty())
		return false;
	int height = static_cast<int>(rows.size());
	int width = static_cast<int>(rows.front().size());
	Position start{-1, -1};
	int openCells = 0;
	for (int y = 0; y < height; ++y) {
		if (static_cast<int>(rows[y].size()) != width)
			return false;
		for (int x = 0; x < width; ++x) {
			if (rows[y][x] == '#' || rows[y][x] == 'Z') continue;
			++openCells;
			if (rows[y][x] == 'P') start = {x, y};
		}
	}
	if (start.x == -1)
		return false;
	std::vector<std::vector<bool>> visited(height, std::vector<bool>(width, false));
	std::queue<Position> queue;
	queue.push(start);
	visited[start.y][start.x] = true;
	const Position directions[] = {{1, 0}, {-1, 0}, {0, 1}, {0, -1}};
	int reachable = 0;
	while (!queue.empty()) {
		Position current = queue.front();
		queue.pop();
		++reachable;
		for (const Position& direction : directions) {
			Position next{current.x + direction.x, current.y + direction.y};
			if (next.x < 0 || next.x >= width || next.y < 0 || next.y >= height) continue;
			if (visited[next.y][next.x] || rows[next.y][next.x] == '#' || rows[next.y][next.x] == 'Z') continue;
			visited[next.y][next.x] = true;
			queue.push(next);
		}
	}
	return reachable == openCells;
}

void LevelValidator::validate(const LevelSpec& spec) const {
	const auto& rows = spec.rows;
	const GameRules rules;
	const GameLimits limits;
	const auto minSize = static_cast<std::size_t>(limits.MinFieldSize);
	const auto maxSize = static_cast<std::size_t>(limits.MaxFieldSize);
	if (rows.size() < minSize || rows.size() > maxSize ||
		rows.front().size() < minSize || rows.front().size() > maxSize ||
		spec.enemyRank < 1 || spec.enemyRank > limits.MaxInitialEnemyRank || spec.statusDifficulty < 0) {
		throw std::invalid_argument("Некорректный размер уровня или ранг");
	}
	int width = static_cast<int>(rows.front().size());
	int height = static_cast<int>(rows.size());
	int players = 0, enemies = 0, factoryCells = 0;
	Position factory{-1, -1};
	for (int y = 0; y < height; ++y) {
		if (static_cast<int>(rows[y].size()) != width)
			throw std::invalid_argument("Некорректная длина строки уровня");
		for (int x = 0; x < width; ++x) {
			char symbol = rows[y][x];
			if (std::string(".PEFZ#23HBASOTX").find(symbol) == std::string::npos) {
				throw std::invalid_argument("Неизвестный символ уровня");
			}
			if (symbol == 'P') ++players;
			if (symbol == 'E') ++enemies;
			if (symbol == 'Z') {
				if (factoryCells == 0) factory = {x, y};
				++factoryCells;
			}
		}
	}
	if (players != 1 || enemies == 0)
		throw std::invalid_argument("Должен быть один игрок и хотя бы один враг");
	if (factoryCells != 0 && (factoryCells != rules.factorySize * rules.factorySize || factory.x + 1 >= width || factory.y + 1 >= height ||
		rows[factory.y][factory.x + 1] != 'Z' || rows[factory.y + 1][factory.x] != 'Z' ||
		rows[factory.y + 1][factory.x + 1] != 'Z')) {
		throw std::invalid_argument("Завод должен занимать квадрат 2x2");
	}
	if (!isConnected(spec))
		throw std::invalid_argument("На уровне есть недоступные клетки");
}
