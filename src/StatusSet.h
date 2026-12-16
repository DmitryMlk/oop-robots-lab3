#ifndef ROBOT_GAME_STATUS_SET_H
#define ROBOT_GAME_STATUS_SET_H

#include <memory>
#include <vector>

#include "Status.h"

class StatusSet{
public:
	void add(std::unique_ptr<Status> status, Robot& owner);
	bool interceptAction(RobotAction action);
	int absorbDamage(int damage);
	int getAttackBonus() const;
	void processTurnEnd(Robot& owner);
	void clear();

	std::vector<const Status*> getActiveStatuses() const;

private:
	Status* findActive(StatusKind kind) const;
	void removeExpired();

	std::vector<std::unique_ptr<Status>> statuses_;
};

#endif
