#ifndef ROBOT_GAME_ROBOT_STATE_H
#define ROBOT_GAME_ROBOT_STATE_H

#include <cstddef>
#include <vector>

#include "AbilityRecord.h"
#include "ItemKind.h"
#include "RobotStats.h"
#include "StatusRecord.h"
#include "Team.h"

struct RobotState{
	Team team;
	RobotStats stats;
	std::vector<AbilityRecord> abilities;
	std::vector<StatusRecord> statuses;
	std::size_t inventoryCapacity;
	std::vector<ItemKind> items;
};

#endif
