#include "AbilityContext.h"

AbilityContext::AbilityContext(RegistryRobot& registry, MovementHandler& movementSystem)
	: registry_(registry), movementSystem_(movementSystem){}

RegistryRobot& AbilityContext::getRegistry() const{
	return registry_;
}

MovementHandler& AbilityContext::getMovementSystem() const{
	return movementSystem_;
}
