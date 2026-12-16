#ifndef ROBOT_GAME_ABILITY_CONTEXT_H
#define ROBOT_GAME_ABILITY_CONTEXT_H

#include "MovementHandler.h"
#include "RegistryRobot.h"

class AbilityContext{
public:
	AbilityContext(RegistryRobot& registry, MovementHandler& movementSystem);

	RegistryRobot& getRegistry() const;
	MovementHandler& getMovementSystem() const;

private:
	RegistryRobot& registry_;
	MovementHandler& movementSystem_;
};

#endif
