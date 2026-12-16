#ifndef ROBOT_GAME_ITEM_PICKUP_STATUS_H
#define ROBOT_GAME_ITEM_PICKUP_STATUS_H

#include "Item.h"
#include "Status.h"

class ItemPickupStatus : public Status{
public:
	explicit ItemPickupStatus(std::unique_ptr<Item> item);
	ItemPickupStatus(const ItemPickupStatus& other);

	StatusKind getKind() const override;
	std::string getName() const override;
	int getStrength() const override;
	bool isExpired() const override;

	void stackWith(const Status& other) override;
	void onAttach(Robot& owner) override;
	bool interceptAction(RobotAction action) override;
	int absorbDamage(int damage) override;
	int getAttackBonus() const override;
	void onTurnEnd(Robot& owner) override;

	std::unique_ptr<Status> clone() const override;
	StatusRecord toRecord() const override;

private:
	std::unique_ptr<Item> item_;
};

#endif
