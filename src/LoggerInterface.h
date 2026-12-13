#pragma once
#include "LogCategory.h"
#include "GameEvent.h"
#include <string>

class LoggerInterface {
public:
	virtual bool log(LogCategory category, const std::string& text) const = 0;
	virtual bool log(const GameEvent& event) const = 0;
	virtual ~LoggerInterface() = 0;
};
