#ifndef ROBOT_GAME_ROBOT_STATS_H
#define ROBOT_GAME_ROBOT_STATS_H

struct RobotStats{
	int health;
	int maxHealth;
	int energy;
	int maxEnergy;
	int movementPoints;
	int speed;
	int attackPower;
	int experience;
	int experienceForNextRank;
	int rank;
	int pendingRankRewards;
};

#endif
