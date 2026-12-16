#ifndef ROBOT_GAME_ATTACK_BOOSTER_H
#define ROBOT_GAME_ATTACK_BOOSTER_H

#include "Item.h"

class AttackBooster : public Item{
public:
	ItemKind getKind() const override;
	std::string getName() const override;
	void use(Robot& user) override;
	std::unique_ptr<Item> clone() const override;

private:
	static constexpr int BoostTurns = 3;
	static constexpr int AttackBonus = 15;
};

#endif
