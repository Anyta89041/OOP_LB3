#pragma once
#include "GameInterface.h"
#include "LevelSession.h"
#include <memory>
#include <limits>
#include <stdexcept>
#include <utility>
#include <type_traits>

template<class Levels>
class Game : public GameInterface {
private:
	std::unique_ptr<LevelSession> state;
	Levels levels;
	bool won = false;

	Levels makeLevels() {
		if (!state)
			throw std::invalid_argument("Нет игровой сессии");
		if constexpr (std::is_constructible_v<Levels, std::mt19937&>) {
			return Levels(state->random());
		} else {
			return Levels();
		}
	}

public:
	explicit Game(int difficulty)
		: state(std::make_unique<LevelSession>()), levels(makeLevels()) {
		state->setDifficulty(difficulty);
		state->startLevel(levels.generate(1), 1);
	}

	explicit Game(std::unique_ptr<LevelSession> savedState)
		: state(std::move(savedState)), levels(makeLevels()) {

		if (!levels.hasLevel(state->getLevel())) {
			throw std::invalid_argument("Уровень не принадлежит выбранной стратегии");
		}
	}

	LevelSession& session() override {
		return *state;
	}
	const LevelSession& session() const override {
		return *state;
	}
	bool finished() const override {
		return won || state->isDefeat();
	}
	bool victory() const override {
		return won;
	}

	void run(const std::function<void()>& beforeAdvance,
		const std::function<bool(bool)>& onStep) override {
		while (true) {
			beforeAdvance();
			bool advanced = advance();
			bool ended = finished();
			if (!onStep(advanced) || ended)
				return;
		}
	}

	bool advance() override {
		if (finished() || !state->isVictory() || state->pendingRank()) {
			return false;
		}
		if (state->getLevel() == std::numeric_limits<int>::max()) {
			throw std::overflow_error("Достигнут предел номера уровня");
		}
		int next = state->getLevel() + 1;
		if (!levels.hasLevel(next)) {
			won = true;
			return true;
		}
		state->startLevel(levels.generate(next), next);
		return true;
	}

	bool execute(const Command& command) override {
		if (finished())
			return false;
		if (command.action == Action::View) {
			if (command.index < 1 || command.index > static_cast<int>(ViewMode::Statuses) + 1)
				return false;
			state->setView(command.index - 1);
			return true;
		}
		if (state->getPlayer().getAbilityCount() == 0 &&
			command.action != Action::NewAbility)
			return false;
		if (state->pendingRank() && command.action != Action::NewAbility &&
			command.action != Action::Upgrade)
			return false;

		if (state->isVictory() && command.action != Action::NewAbility &&
			command.action != Action::Upgrade)
			return false;
		switch (command.action) {
			case Action::Up:
				return state->move(0, -1);
			case Action::Down:
				return state->move(0, 1);
			case Action::Left:
				return state->move(-1, 0);
			case Action::Right:
				return state->move(1, 0);
			case Action::Ability:
				return command.index > 0 && state->useAbility(command.index - 1, command.target);
			case Action::Item:
				return command.index > 0 && state->useItem(command.index - 1);
			case Action::EndTurn:
				state->makeTurn();
				return true;
			case Action::NewAbility:
				return state->chooseAbility(command.index, false);
			case Action::Upgrade:
				return command.index > 0 && state->chooseAbility(command.index, true);
			default:
				return false;
		}
	}
};
