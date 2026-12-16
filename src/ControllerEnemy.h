#ifndef ROBOT_GAME_CONTROLLER_ENEMY_H
#define ROBOT_GAME_CONTROLLER_ENEMY_H

#include <vector>

#include "AbilityHandler.h"
#include "Direction.h"
#include "MovementHandler.h"
#include "Position.h"
#include "RegistryRobot.h"
#include "Robot.h"

class ControllerEnemy{
public:
	ControllerEnemy(RegistryRobot& registry, MovementHandler& movementSystem, AbilityHandler& abilitySystem);

	void makeMoves();

private:
	void useAbilities(Robot& enemy, const Robot& target);
	void chase(Robot& enemy, const Robot& target);
	std::vector<Direction> getDirectionsTowards(const Position& from, const Position& to) const;

	RegistryRobot& registry_;
	MovementHandler& movementSystem_;
	AbilityHandler& abilitySystem_;
};

#endif
