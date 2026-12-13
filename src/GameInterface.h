#pragma once
#include "Command.h"
#include <functional>

class LevelSession;

class GameInterface {
public:
	virtual LevelSession& session() = 0;
	virtual const LevelSession& session() const = 0;
	virtual bool finished() const = 0;
	virtual bool victory() const = 0;
	virtual bool advance() = 0;
	virtual bool execute(const Command& command) = 0;
	virtual void run(const std::function<void()>& beforeAdvance,
		const std::function<bool(bool)>& onStep) = 0;
	virtual ~GameInterface() = 0;
};
