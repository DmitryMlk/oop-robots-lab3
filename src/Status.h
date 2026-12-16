#ifndef ROBOT_GAME_STATUS_H
#define ROBOT_GAME_STATUS_H

#include <memory>
#include <string>

#include "StatusKind.h"
#include "StatusRecord.h"

enum class RobotAction{
	Move,
	UseAbility
};

class Robot;

class Status{
public:
	virtual ~Status() = default;

	virtual StatusKind getKind() const = 0;
	virtual std::string getName() const = 0;
	virtual int getStrength() const = 0;
	virtual bool isExpired() const = 0;

	virtual void stackWith(const Status& other) = 0;
	virtual void onAttach(Robot& owner) = 0;
	virtual bool interceptAction(RobotAction action) = 0;
	virtual int absorbDamage(int damage) = 0;
	virtual int getAttackBonus() const = 0;
	virtual void onTurnEnd(Robot& owner) = 0;

	virtual std::unique_ptr<Status> clone() const = 0;
	virtual StatusRecord toRecord() const = 0;
};

#endif
