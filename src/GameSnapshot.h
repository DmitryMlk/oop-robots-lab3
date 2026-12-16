#ifndef ROBOT_GAME_GAME_SNAPSHOT_H
#define ROBOT_GAME_GAME_SNAPSHOT_H

#include <vector>

#include "DifficultySettings.h"
#include "GameMode.h"
#include "PlacedRobotState.h"
#include "PlayingField.h"
#include "TurnState.h"

struct GameSnapshot{
	GameMode mode;
	DifficultySettings difficulty;
	int levelNumber;
	TurnState turn;
	PlayingField field;
	std::vector<PlacedRobotState> robots;
};

#endif
