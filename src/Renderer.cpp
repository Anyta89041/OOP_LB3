#include "Renderer.h"
#include <iostream>
#include <iomanip>
#include <string>
#include <utility>

void Renderer::render(const GameField& field, const Robot& player) const {
	std::cout << "    ";
	for (int i = 0; i < field.getWidth(); i++) {
		std::cout << std::left << std::setw(3) << i;
	}
	std::cout << "\n";
	std::cout << "    ";
	for (int i = 0; i < field.getWidth(); i++) {
		std::cout << "---";
	}
	std::cout << "\n";
	for (int y = 0; y < field.getHeight(); y++) {
		std::cout << std::right << std::setw(2) << y << "| ";
		for (int x = 0; x < field.getWidth(); x++) {
			const Cell& cell = field.getCell(x, y);
			std::string symbol;
			if (cell.isFactory()) {
				symbol = "Z";
			}
			else if (!cell.isPassable()) {
				symbol = "#";
			}
			else if (!cell.isOccupied()) {
				if (cell.getMovementCost() == 1) {
					symbol = ".";
				}
				else {
					symbol = std::to_string(cell.getMovementCost());
				}
			}
			else {
				const Robot* robot = cell.getRobot();
				if (robot == &player) {
					symbol = "P";
				}
				else if (robot->getTeam() == Team::Player) {
					symbol = "F";
				}
				else {
					symbol = "E";
				}
			}
			const auto key = std::make_pair(
				int(mode),
				mode == ViewMode::Statuses && cell.hasStatuses()
					? std::string("S") : symbol
			);

			auto it = symbols.find(key);
			if (it != symbols.end()) {
				symbol = it->second;
			}

			auto custom = colors.find(key);
			if (custom != colors.end()) {
				if (!custom->second.empty()) {
					std::cout << custom->second << symbol << "\033[0m";
				}
				else {
					std::cout << symbol;
				}
			}
			else if (mode == ViewMode::Enemies && cell.isOccupied() &&
					 cell.getRobot()->getTeam() == Team::Enemy) {
				std::cout << "\033[31m" << symbol << "\033[0m";
			}
			else if (mode == ViewMode::Obstacles && !cell.isPassable()) {
				std::cout << "\033[33m" << symbol << "\033[0m";
			}
			else if (mode == ViewMode::Statuses && cell.hasStatuses()) {
				std::cout << "\033[36m" << symbol << "\033[0m";
			}
			else {
				std::cout << symbol;
			}

			std::cout << "  ";
		}
		std::cout << "\n";
	}
}

void Renderer::renderRobotInfo(const Robot& robot) const {
	std::cout << "HP: " << robot.getHealth() << "/" << robot.getMaxHealth() << std::endl;
	std::cout << "Energy: " << robot.getEnergy() << "/" << robot.getMaxEnergy() << std::endl;
	std::cout << "Attack: " << robot.getAttack() << std::endl;
	std::cout << "Speed: " << robot.getSpeed() << std::endl;
	std::cout << "Rank: " << robot.getRank() << std::endl;
	std::cout << "Experience: " << robot.getExperience() << "/" << robot.getExperienceToNextRank() << std::endl;
	std::cout << "Активные статусы:" << std::endl;
	if (robot.getStatusCount() == 0) {
		std::cout << "Нет активных статусов" << std::endl;
	}
	else {
		for (int i = 0; i < robot.getStatusCount(); i++) {
			std::cout << i + 1 << ". "
					  << robot.getStatusName(i) << std::endl;
		}
	}
}

void Renderer::renderAttack(int fromX, int fromY, int toX, int toY, int healthBefore, int healthAfter) {
	std::cout << "Робот" << "(" << fromX << "," << fromY << ")" << " атаковал робота" << "(" << toX << "," << toY << ")" << std::endl;
	std::cout << "HP атакованного робота: " << healthBefore << " -> " << healthAfter << std::endl;
}

void Renderer::renderHeal(int fromX, int fromY, int toX, int toY, int healthBefore, int healthAfter, int otherHealthBefore, int otherHealthAfter) {
	std::cout << "Союзник " << "(" << fromX << "," << fromY << ")" << " вылечился: " << healthBefore << " -> " << healthAfter << std::endl;
	std::cout << "Робот " << "(" << toX << "," << toY << ")" << " вылечился: " << otherHealthBefore << " -> " << otherHealthAfter << std::endl;
}

void Renderer::setViewMode(ViewMode newMode) {
	this->mode = newMode;
}

void Renderer::renderAbilityAttack(const InteractionEvent& event) {
	renderAttack(event.fromX, event.fromY, event.toX, event.toY,
				 event.otherHealthBefore, event.otherHealthAfter);
	std::cout << "Энергия цели: " << event.energyBefore
			  << " -> " << event.energyAfter << std::endl;
	if (event.otherHealthAfter == 0) {
		std::cout << "Цель уничтожена!" << std::endl;
	}
	else if (!event.statusName.empty()) {
		std::cout << "На цель наложен статус: " << event.statusName << std::endl;
	}
}

void Renderer::renderSelfHeal(const Position& position, int healthBefore, int healthAfter) const {
	std::cout << "Лечение робота (" << position.x << "," << position.y << "): HP "
			  << healthBefore << " -> " << healthAfter << std::endl;
}

void Renderer::show(const std::string& message) const {
	std::cout << message << std::endl;
}
