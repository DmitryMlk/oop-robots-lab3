#ifndef ROBOT_GAME_LEVEL_BUILDER_H
#define ROBOT_GAME_LEVEL_BUILDER_H

#include <memory>

#include "DifficultySettings.h"
#include "GameReporter.h"
#include "Level.h"
#include "LevelLayout.h"
#include "RobotFactory.h"

class LevelBuilder{
public:
	std::unique_ptr<Level> build(int number, const LevelLayout& layout, const DifficultySettings& difficulty, const GameReporter& reporter);

private:
	RobotFactory robotFactory_;
};

#endif
