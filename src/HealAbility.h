#pragma once
#include "Ability.h"

class HealAbility : public Ability {
	private:
	friend class SaveSystem;
		int healAmount;
		int energyCost;
	public:
		HealAbility(int healAmount, int energyCost);
		bool use(Robot& robot) override;
		void upgrade() override;
		int getEnergyCost() const override;
		std::string getName() const override;
};
