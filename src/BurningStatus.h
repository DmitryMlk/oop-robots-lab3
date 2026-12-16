#ifndef ROBOT_GAME_BURNING_STATUS_H
#define ROBOT_GAME_BURNING_STATUS_H

#include "Status.h"

class BurningStatus : public Status{
public:
	BurningStatus(int turns, int damagePerTurn);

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
	int turnsLeft_;
	int damagePerTurn_;
};

#endif
