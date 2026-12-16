#ifndef ROBOT_GAME_LEVEL_TRANSITION_H
#define ROBOT_GAME_LEVEL_TRANSITION_H

#include "DifficultySettings.h"
#include "GameReporter.h"
#include "Level.h"

class LevelTransition{
public:
	LevelTransition(const GameReporter& reporter, const DifficultySettings& difficulty);

	void movePlayer(Level& from, Level& to) const;

private:
	const GameReporter& reporter_;
	const DifficultySettings& difficulty_;
};

#endif
