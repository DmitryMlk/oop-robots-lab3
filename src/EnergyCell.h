#ifndef ROBOT_GAME_ENERGY_CELL_H
#define ROBOT_GAME_ENERGY_CELL_H

#include "Item.h"

class EnergyCell : public Item{
public:
	ItemKind getKind() const override;
	std::string getName() const override;
	void use(Robot& user) override;
	std::unique_ptr<Item> clone() const override;

private:
	static constexpr int EnergyAmount = 30;
};

#endif
