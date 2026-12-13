#pragma once
#include "GameMode.h"
#include "Game.h"
#include "FixedLevels.h"
#include "RandomLevels.h"
#include "EndlessLevels.h"
#include "SaveSystem.h"
#include "CommandInput.h"
#include "Renderer.h"
#include "LoggerInterface.h"
#include <iostream>
#include <memory>
#include <stdexcept>
#include <utility>

template<class Display>
class Application {
private:
	Display display;
	CommandInput input;
	SaveSystem saves;
	LoggerInterface& logger;
	std::unique_ptr<GameInterface> active;
	int mode = FixedMode;
	bool warnedAboutLog = false;

	void checkLog(bool success) {
		if (!success && !warnedAboutLog) {
			display.show("Не удалось записать лог");
			warnedAboutLog = true;
		}
	}

	void log(LogCategory category, const std::string& message) {
		checkLog(logger.log(category, message));
	}

	void reportError(const std::exception& error) {
		display.show(error.what());
		log(LogCategory::ProgramError, error.what());
	}

	void configure() {
		if (!input.configure("controls.txt")) {
			display.show("Некорректный controls.txt: управление по умолчанию");
			log(LogCategory::ProgramError, "Некорректная конфигурация управления");
		}
		if (!display.configure("display.txt")) {
			display.show("Некорректный display.txt: стандартная визуализация");
			log(LogCategory::ProgramError, "Некорректная конфигурация визуализации");
		}
	}

	void newGame(int chosenMode, int difficulty) {
		std::unique_ptr<GameInterface> next;
		switch (chosenMode) {
			case FixedMode: next = std::make_unique<Game<FixedLevels>>(difficulty); break;
			case RandomMode: next = std::make_unique<Game<RandomLevels<>>>(difficulty); break;
			case EndlessMode: next = std::make_unique<Game<EndlessLevels>>(difficulty); break;
			default:
				throw std::invalid_argument("Неизвестный режим игры");
		}
		active = std::move(next);
		mode = chosenMode;
		log(LogCategory::ProgramInfo, "Новая игра");
	}

	void loadGame() {
		log(LogCategory::ProgramInfo, "Попытка загрузки");
		auto loaded = saves.load("save.txt");
		std::unique_ptr<GameInterface> next;
		switch (loaded.first) {
			case FixedMode: next = std::make_unique<Game<FixedLevels>>(std::move(loaded.second)); break;
			case RandomMode: next = std::make_unique<Game<RandomLevels<>>>(std::move(loaded.second)); break;
			case EndlessMode: next = std::make_unique<Game<EndlessLevels>>(std::move(loaded.second)); break;
			default:
				throw std::runtime_error("Неизвестный режим сохранения");
		}

		active.swap(next);
		mode = loaded.first;
		log(LogCategory::ProgramInfo, "Загрузка успешна");
		display.show("Загружено");
	}

	void saveGame() {
		log(LogCategory::ProgramInfo, "Попытка сохранения");
		saves.save("save.txt", mode, active->session());
		log(LogCategory::ProgramInfo, "Сохранение успешно");
		display.show("Сохранено");
	}

	void showEvents() {
		LevelSession& state = active->session();
		for (const auto& action : state.takeActions()) {
			checkLog(logger.log(action));
		}
		for (const auto& event : state.takeEvents()) {
			if (event.abilityAttack) display.renderAbilityAttack(event);
			else if (event.healing) {
				display.renderHeal(event.fromX, event.fromY, event.toX, event.toY,
					event.healthBefore, event.healthAfter,
					event.otherHealthBefore, event.otherHealthAfter);
			} else {
				display.renderAttack(event.fromX, event.fromY, event.toX, event.toY,
					event.otherHealthBefore, event.otherHealthAfter);
			}
		}
	}

	void showGame() {
		const LevelSession& state = active->session();
		const Robot& player = state.getPlayer();
		display.setViewMode(static_cast<ViewMode>(state.getView()));
		display.show("Уровень " + std::to_string(state.getLevel()) +
			"; движение: " + std::to_string(state.getMovement()));
		display.show(state.getModifierDescription());
		display.render(state.getField(), player);
		display.renderRobotInfo(player);
		for (int i = 0; i < player.getAbilityCount(); ++i) {
			display.show("Способность " + std::to_string(i + 1) + ": " + player.getAbilityName(i));
		}
		const Inventory& inventory = state.getInventory();
		for (int i = 0; i < inventory.getItemCount(); ++i) {
			display.show("Предмет " + std::to_string(i + 1) + ": " + inventory.getItemName(i));
		}
		if (state.pendingRank() || player.getAbilityCount() == 0) {
			display.show("Новая способность: 1 лечение, 2 дальний удар, 3 удар вокруг, 4 телепортация");
			if (state.pendingRank() && !state.hasModifier(LevelSession::NoUpgrade)) {
				display.show("Или улучшение имеющейся способности по её номеру");
			}
		}
	}

	void execute(const Command& command) {
		int oldRank = active->session().getPlayer().getRank();
		bool success = active->execute(command);
		int newRank = active->session().getPlayer().getRank();
		if (oldRank != newRank) {
			log(LogCategory::GameInfo, "Ранг игрока: " + std::to_string(newRank));
		}
		std::string description = input.describe(command.action) +
			"; номер=" + std::to_string(command.index) +
			"; цель=" + std::to_string(command.target.x) + "," + std::to_string(command.target.y);
		log(success ? LogCategory::GameInfo : LogCategory::GameError, description);
		if (!success) display.show("Действие невозможно");
	}

	Action playStep(bool advanced) {
		if (advanced) log(LogCategory::GameInfo, "Завершение уровня");
		showGame();
		if (active->finished()) {
			display.show(active->victory() ? "Победа!" : "Поражение!");
			log(LogCategory::GameInfo, active->victory() ? "Победа" : "Поражение");
			return Action::Menu;
		}
		display.show(input.help());
		Command command = input.readInteractive();
		if (command.action == Action::Quit || command.action == Action::Menu ||
			command.action == Action::Load)
			return command.action;
		try {
			if (command.action == Action::Save) saveGame();
			else execute(command);
		} catch (const std::exception& error) {
			reportError(error);
		}
		return Action::Invalid;
	}

	bool play() {
		while (active) {
			Action request = Action::Invalid;
			try {
				active->run([this]() { showEvents(); },
					[this, &request](bool advanced) {
						request = playStep(advanced);
						return request == Action::Invalid;
					});
			} catch (const std::exception& error) {
				reportError(error);
				return true;
			}
			if (active->finished()) {
				active.reset();
				return true;
			}
			if (request == Action::Load) {
				try { loadGame(); }
				catch (const std::exception& error) { reportError(error); }
				continue;
			}
			if (request == Action::Quit)
				return false;
			log(LogCategory::ProgramInfo, "Выход в меню");
			return true;
		}
		return true;
	}

	bool selectGame(int choice) {
		const GameRules rules;
		if (choice >= FixedMode && choice <= EndlessMode) {
			display.show("Сложность: 0 обычная, 1 сложная, 2 высокая");
			int difficulty = input.readChoice(std::cin);
			if (difficulty < 0 || difficulty > rules.maxDifficulty) {
				display.show("Некорректная сложность");
				return false;
			}
			newGame(choice, difficulty);
			return true;
		}
		if (choice == LoadMode) {
			loadGame();
			return true;
		}
		if (choice == ContinueMode && active)
			return true;
		display.show("Выбери доступный пункт меню");
		return false;
	}

public:
	explicit Application(LoggerInterface& logger) : logger(logger) {}

	void run() {
		configure();
		log(LogCategory::ProgramInfo, "Запуск приложения");
		while (true) {
			display.show("1 фиксированные уровни; 2 случайные; 3 бесконечные; 4 загрузить; 5 продолжить; 0 выход");
			int choice = input.readChoice(std::cin);
			if (choice == 0 || choice == -1) break;
			try {
				if (selectGame(choice) && !play()) break;
			} catch (const std::exception& error) {
				reportError(error);
			}
		}
		log(LogCategory::ProgramInfo, "Выход из приложения");
	}
};
