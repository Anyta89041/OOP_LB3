#pragma once
#include "ItemValue.h"
#include <vector>
#include <memory>
#include <string>
class Robot;

class Inventory {
private:
	friend class SaveSystem;
	std::vector<ItemValue> items;

public:
	void addItem(ItemValue item);
	bool useItem(int index, Robot& robot);
	int getItemCount() const;
	std::string getItemName(int index) const;
};
