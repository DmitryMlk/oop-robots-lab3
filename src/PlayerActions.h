#ifndef ROBOT_GAME_PLAYER_ACTIONS_H
#define ROBOT_GAME_PLAYER_ACTIONS_H

#include <cstddef>
#include <optional>

#include "DifficultySettings.h"
#include "Direction.h"
#include "GameReporter.h"
#include "Level.h"
#include "Position.h"
#include "Robot.h"
#include "TurnState.h"

class PlayerActions{
public:
	PlayerActions(const GameReporter& reporter, const DifficultySettings& difficulty);

	void move(Level& level, Direction direction) const;
	void useAbility(Level& level, TurnState& turn, std::size_t index, const std::optional<Position>& target) const;
	void useItem(Level& level, std::size_t index) const;

private:
	Robot& getPlayer(const Level& level) const;

	const GameReporter& reporter_;
	const DifficultySettings& difficulty_;
};

#endif
