#ifndef ROBOT_GAME_ABILITY_HANDLER_H
#define ROBOT_GAME_ABILITY_HANDLER_H

#include <optional>

#include "Ability.h"
#include "AbilityContext.h"
#include "GameReporter.h"
#include "MovementHandler.h"
#include "Position.h"
#include "RegistryRobot.h"
#include "Robot.h"

enum class AbilityResult{
	Used,
	Overloaded,
	InvalidTarget,
	NotEnoughEnergy
};

class AbilityHandler{
public:
	AbilityHandler(RegistryRobot& registry, MovementHandler& movementSystem, const GameReporter& reporter);

	AbilityResult useAbility(Robot& user, Ability& ability, const std::optional<Position>& target);
	bool useAutomatically(Robot& user, Ability& ability, const Robot& opponent);
	bool isValidTarget(const Robot& user, const Ability& ability, const std::optional<Position>& target) const;

private:
	AbilityContext context_;
	const GameReporter& reporter_;
};

#endif
