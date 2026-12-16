#ifndef ROBOT_GAME_RANK_REWARD_H
#define ROBOT_GAME_RANK_REWARD_H

#include <string>

#include "AbilityKind.h"

struct RankReward{
	AbilityKind ability;
	bool isUpgrade;
	std::string abilityName;
};

#endif
