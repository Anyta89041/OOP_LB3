#include "Launcher.h"
#include "Application.h"
#include "ConfiguredRenderer.h"
#include "Logger.h"
#include "SingleLogFile.h"
#include "SplitLogFiles.h"
#include <memory>

void Launcher::run() {
	Renderer screen;
	CommandInput input;
	screen.show("Визуализация: 1 стандартная, 2 из файла");
	int view = input.readChoice(std::cin);
	if (view == -1)
		return;
	screen.show("Логи: 0–15 (1 программа, 2 игра, 4 ошибки программы, 8 ошибки игры; сложи нужные)");
	int mask = input.readChoice(std::cin);
	if (mask == -1)
		return;
	const int allFlags = (1 << (static_cast<int>(LogCategory::GameError) + 1)) - 1;
	if (mask < 0 || mask > allFlags) mask = 0;
	screen.show("Логи: 1 один файл, 2 два файла");
	int split = input.readChoice(std::cin);
	if (split == -1)
		return;
	const int configuredView = 2;
	const int separateLogs = 2;
	std::unique_ptr<LoggerInterface> logger;
	if (split == separateLogs) logger = std::make_unique<Logger<SplitLogFiles>>(mask);
	else logger = std::make_unique<Logger<SingleLogFile>>(mask);
	if (view == configuredView) Application<ConfiguredRenderer>(*logger).run();
	else Application<Renderer>(*logger).run();
}
