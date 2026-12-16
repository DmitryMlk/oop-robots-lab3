#ifndef ROBOT_GAME_ATTACK_BOOST_STATUS_H
#define ROBOT_GAME_ATTACK_BOOST_STATUS_H

#include "Status.h"

class AttackBoostStatus : public Status{
public:
	AttackBoostStatus(int turns, int bonus);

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
	int bonus_;
};

#endif
