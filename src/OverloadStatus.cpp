#include "OverloadStatus.h"

void OverloadStatus::onTurn(Robot&) {

}

bool OverloadStatus::isExpired() const {
	return consumed;
}

std::string OverloadStatus::getName() const {
	return "Перегрузка";
}

bool OverloadStatus::blockAbility() {
	if (consumed) {
		return false;
	}
	consumed = true;
	return true;
}

bool OverloadStatus::mergeFrom(const Status& other) {

	return dynamic_cast<const OverloadStatus*>(&other) != nullptr;
}
