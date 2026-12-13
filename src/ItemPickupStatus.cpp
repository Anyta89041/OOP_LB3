#include "ItemPickupStatus.h"

#include "Robot.h"
#include <stdexcept>
#include <utility>

ItemPickupStatus::ItemPickupStatus(ItemValue item, Inventory& inventory, Robot& player)
	: item(std::move(item)), inventory(&inventory), player(&player),
	  collected(false) {}

void ItemPickupStatus::onApply(Robot& robot) {
	if (collected || !robot.isAlive()) {
		return;
	}
	if (&robot != player) {
		return;
	}
	inventory->addItem(std::move(item));
	collected = true;
}

void ItemPickupStatus::onTurn(Robot&) {}

bool ItemPickupStatus::isExpired() const {
	return collected;
}

std::string ItemPickupStatus::getName() const {
	return "Получение предмета";
}

bool ItemPickupStatus::canApplyTo(const Robot& robot) const {
	return &robot == player;
}
