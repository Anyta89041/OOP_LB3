#pragma once
#include "Command.h"
#include <map>
#include <string>
#include <istream>

class CommandInput {
private:
	std::map<char, Action> keys;
	std::map<char, Action> defaults() const;
	Command parse(const std::string& line) const;
	bool needsArguments(Action action) const;
	int readKey() const;
public:
	CommandInput();
	bool configure(const std::string& path);
	Command read(std::istream& in) const;
	Command readInteractive() const;
	int readChoice(std::istream& in) const;
	std::string describe(Action action) const;
	std::string help() const;
};
