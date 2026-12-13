#include "LevelValidator.h"
#include "FixedLevels.h"
#include "GameLimits.h"
#include <fstream>
#include <stdexcept>

FixedLevels::FixedLevels() {
	std::ifstream manifest("levels/list.txt");
	if (!manifest)
		throw std::runtime_error("Не удалось открыть список уровней");
	std::string name;
	while (manifest >> name) paths.push_back("levels/" + name);
	if (!manifest.eof() || paths.empty())
		throw std::runtime_error("Некорректный список уровней");
}

bool FixedLevels::hasLevel(int number) const {
	return number >= 1 && static_cast<std::size_t>(number) <= paths.size();
}

LevelSpec FixedLevels::generate(int number) const {
	const GameLimits limits;
	if (!hasLevel(number))
		throw std::invalid_argument("Нет уровня");
	const std::string& path = paths[number - 1];
	std::ifstream in(path);
	if (!in)
		throw std::runtime_error("Не удалось открыть " + path);
	LevelSpec spec;
	spec.generateStatuses = false;
	int width, height;
	if (!(in >> width >> height >> spec.enemyRank >> spec.statusDifficulty) ||
		width < limits.MinFieldSize || width > limits.MaxFieldSize ||
		height < limits.MinFieldSize || height > limits.MaxFieldSize) {
		throw std::runtime_error("Некорректный заголовок " + path);
	}
	for (int y = 0; y < height; ++y) {
		std::string row;
		if (!(in >> row) || static_cast<int>(row.size()) != width) {
			throw std::runtime_error("Некорректная строка " + path);
		}
		spec.rows.push_back(row);
	}
	std::string extra;
	if (in >> extra || !in.eof())
		throw std::runtime_error("Лишние данные " + path);
	LevelValidator().validate(spec);
	return spec;
}
