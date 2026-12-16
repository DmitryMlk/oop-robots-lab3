#ifndef ROBOT_GAME_ABILITY_AUTO_USE_H
#define ROBOT_GAME_ABILITY_AUTO_USE_H

#include <optional>

#include "Position.h"

struct AbilityAutoUse{
	std::optional<Position> target;
};

#endif
