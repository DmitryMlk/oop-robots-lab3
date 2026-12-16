#ifndef ROBOT_GAME_ABILITY_PROGRESSION_H
#define ROBOT_GAME_ABILITY_PROGRESSION_H

#include <vector>

#include "AbilityFactory.h"
#include "RankReward.h"
#include "Robot.h"

class AbilityProgression{
public:
	std::vector<RankReward> getAvailableRewards(const Robot& robot, bool upgradesAllowed) const;
	void applyReward(Robot& robot, const RankReward& reward) const;

private:
	AbilityFactory abilityFactory_;
};

#endif
