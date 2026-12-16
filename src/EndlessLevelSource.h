#ifndef ROBOT_GAME_ENDLESS_LEVEL_SOURCE_H
#define ROBOT_GAME_ENDLESS_LEVEL_SOURCE_H

#include <memory>
#include <optional>

#include "DifficultySettings.h"
#include "GameMode.h"
#include "GameReporter.h"
#include "Level.h"
#include "RandomLevelFactory.h"

class EndlessLevelSource{
public:
	GameMode getMode() const;
	std::optional<int> getLevelCount() const;
	bool hasLevel(int number) const;
	std::unique_ptr<Level> createLevel(int number, const DifficultySettings& difficulty, const GameReporter& reporter);

private:
	RandomLevelFactory levelFactory_;
};

#endif
