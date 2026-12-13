#include "Inventory.h"
#include "Robot.h"
#include <stdexcept>

void Inventory::addItem(ItemValue item) {
	items.push_back(std::move(item));
}

bool Inventory::useItem(int index, Robot& robot) {
	if (index < 0 || index >= static_cast<int>(items.size())) {
		return false;
	}
	bool used = std::visit([&robot](Item& item) {
		return item.use(robot);
	}, items[index]);
	if (!used) {
		return false;
	}
	items.erase(items.begin() + index);

	return true;
}

int Inventory::getItemCount() const {
	return static_cast<int>(items.size());
}

std::string Inventory::getItemName(int index) const {
	if (index < 0 || index >= static_cast<int>(items.size())) {
		throw std::out_of_range("Неверный индекс предмета");
	}
	return std::visit([](const Item& item) {
		return item.getName();
	}, items[index]);
}
