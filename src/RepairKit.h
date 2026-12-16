#ifndef ROBOT_GAME_REPAIR_KIT_H
#define ROBOT_GAME_REPAIR_KIT_H

#include "Item.h"

class RepairKit : public Item{
public:
	ItemKind getKind() const override;
	std::string getName() const override;
	void use(Robot& user) override;
	std::unique_ptr<Item> clone() const override;

private:
	static constexpr int HealthAmount = 30;
};

#endif
