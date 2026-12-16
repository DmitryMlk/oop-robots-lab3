#ifndef ROBOT_GAME_FIXED_LEVEL_SOURCE_H
#define ROBOT_GAME_FIXED_LEVEL_SOURCE_H

#include <memory>
#include <optional>
#include <string>
#include <vector>

#include "DifficultySettings.h"
#include "GameMode.h"
#include "GameReporter.h"
#include "Level.h"
#include "LevelBuilder.h"
#include "LevelLayout.h"

class FixedLevelSource{
public:
	explicit FixedLevelSource(const std::string& filePath);

	GameMode getMode() const;
	std::optional<int> getLevelCount() const;
	bool hasLevel(int number) const;
	std::unique_ptr<Level> createLevel(int number, const DifficultySettings& difficulty, const GameReporter& reporter);

private:
	std::vector<LevelLayout> layouts_;
	LevelBuilder builder_;
};

#endif
