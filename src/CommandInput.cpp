#include "CommandInput.h"
#include <fstream>
#include <sstream>
#include <set>
#include <iostream>
#include <cctype>
#ifdef _WIN32
#include <conio.h>
#include <io.h>
#else
#include <termios.h>
#include <unistd.h>
#endif

CommandInput::CommandInput() {
	keys = defaults();
}

std::map<char, Action> CommandInput::defaults() const {
	return {{'w', Action::Up}, {'s', Action::Down}, {'a', Action::Left},
		{'d', Action::Right}, {'u', Action::Ability}, {'i', Action::Item},
		{'e', Action::EndTurn}, {'v', Action::View}, {'p', Action::Save},
		{'l', Action::Load}, {'m', Action::Menu}, {'n', Action::NewAbility},
		{'r', Action::Upgrade}, {'q', Action::Quit}};
}

bool CommandInput::configure(const std::string& path) {
	keys = defaults();
	std::ifstream in(path);
	if (!in)
		return false;
	std::map<char, Action> candidate;
	std::set<Action> used;
	std::string action, key;
	const auto base = defaults();
	while (in >> action) {
		if (!(in >> key) || action.size() != 1 || key.size() != 1 ||
			!base.count(action[0]) || !std::isgraph(static_cast<unsigned char>(key[0])) ||
			candidate.count(key[0]) || !used.insert(base.at(action[0])).second) {
			return false;
		}
		candidate.emplace(key[0], base.at(action[0]));
	}
	if (candidate.size() != base.size() || !in.eof())
		return false;
	keys = std::move(candidate);
	return true;
}

bool CommandInput::needsArguments(Action action) const {
	return action == Action::Ability || action == Action::Item ||
		action == Action::View || action == Action::NewAbility || action == Action::Upgrade;
}

Command CommandInput::parse(const std::string& line) const {
	std::istringstream stream(line);
	char key;
	if (!(stream >> key) || !keys.count(key))
		return {};
	Command command;
	command.action = keys.at(key);
	if (needsArguments(command.action)) {
		if (!(stream >> command.index) || command.index <= 0)
			return {};
		if (command.action == Action::Ability) {
			stream >> std::ws;
			if (!stream.eof() && !(stream >> command.target.x >> command.target.y))
				return {};
		}
	}
	stream.clear();
	stream >> std::ws;
	if (!stream.eof())
		return {};
	return command;
}

Command CommandInput::read(std::istream& in) const {
	std::string line;
	if (!std::getline(in, line))
		return {Action::Quit};
	return parse(line);
}

int CommandInput::readKey() const {
#ifdef _WIN32
	int key = _getch();
	const int extendedKeyPrefix = 224;
	if (key == 0 || key == extendedKeyPrefix) {
		_getch();
		return -2;
	}
	return key;
#else
	termios original{};
	if (tcgetattr(STDIN_FILENO, &original) != 0)
		return -1;
	termios temporary = original;
	temporary.c_lflag &= ~(ICANON | ECHO | ISIG);
	temporary.c_cc[VMIN] = 1;
	temporary.c_cc[VTIME] = 0;
	if (tcsetattr(STDIN_FILENO, TCSANOW, &temporary) != 0)
		return -1;
	unsigned char key = 0;
	ssize_t count = ::read(STDIN_FILENO, &key, 1);
	tcsetattr(STDIN_FILENO, TCSANOW, &original);
	return count == 1 ? key : -1;
#endif
}

Command CommandInput::readInteractive() const {
#ifdef _WIN32
	if (!_isatty(_fileno(stdin)))
		return read(std::cin);
#else
	if (!isatty(STDIN_FILENO))
		return read(std::cin);
#endif
	std::cout << "Клавиша: " << std::flush;
	int code;
	do { code = readKey(); } while (code == '\n' || code == '\r');
	const int interruptKey = 3;
	const int endOfInputKey = 4;
	if (code == -1 || code == interruptKey || code == endOfInputKey)
		return {Action::Quit};
	if (code < 0 || !keys.count(static_cast<char>(code))) {
		std::cout << '\n';
		return {};
	}
	char key = static_cast<char>(code);
	std::cout << key << '\n';
	Action action = keys.at(key);
	if (!needsArguments(action))
		return {action};
	std::cout << (action == Action::Ability ? "Номер способности [x y]: " : "Номер: ") << std::flush;
	std::string arguments;
	if (!std::getline(std::cin, arguments))
		return {Action::Quit};
	return parse(std::string(1, key) + " " + arguments);
}

int CommandInput::readChoice(std::istream& in) const {
	std::string line;
	if (!std::getline(in, line))
		return -1;
	std::istringstream stream(line);
	int choice;
	std::string rest;
	if (!(stream >> choice) || (stream >> rest))
		return -2;
	return choice;
}

std::string CommandInput::describe(Action action) const {
	switch (action) {
		case Action::Up:
			return "вверх";
		case Action::Down:
			return "вниз";
		case Action::Left:
			return "влево";
		case Action::Right:
			return "вправо";
		case Action::Ability:
			return "способность N [x y]";
		case Action::Item:
			return "предмет N";
		case Action::EndTurn:
			return "конец хода";
		case Action::View:
			return "режим N (1–4)";
		case Action::Save:
			return "сохранить";
		case Action::Load:
			return "загрузить";
		case Action::Menu:
			return "меню";
		case Action::NewAbility:
			return "новая способность N";
		case Action::Upgrade:
			return "улучшить N";
		case Action::Quit:
			return "выход";
		default:
			return "некорректная команда";
	}
}

std::string CommandInput::help() const {
	std::string result;
	for (const auto& entry : keys) {
		result += entry.first;
		result += " — " + describe(entry.second) + "; ";
	}
	return result;
}
