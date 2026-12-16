#ifndef ROBOT_GAME_RANDOM_LEVEL_FACTORY_H
#define ROBOT_GAME_RANDOM_LEVEL_FACTORY_H

#include <memory>

#include "DifficultySettings.h"
#include "GameReporter.h"
#include "GeneratorLevel.h"
#include "Level.h"
#include "LevelBuilder.h"
#include "LevelParameters.h"

class RandomLevelFactory{
public:
	std::unique_ptr<Level> createLevel(int number, const DifficultySettings& difficulty, const GameReporter& reporter);

private:
	LevelParameters getParameters(int levelNumber) const;
	int grow(int base, int step, int levelNumber, int limit) const;

	static constexpr int BaseWidth = 15;
	static constexpr int MaxWidth = 22;
	static constexpr int BaseHeight = 10;
	static constexpr int MaxHeight = 14;
	static constexpr int BaseEnemyCount = 2;
	static constexpr int MaxEnemyCount = 9;
	static constexpr int MaxEnemyRank = 20;
	static constexpr int BaseSingleStatusChance = 20;
	static constexpr int SingleStatusChanceStep = 5;
	static constexpr int MaxSingleStatusChance = 45;
	static constexpr int BaseDoubleStatusChance = 7;
	static constexpr int DoubleStatusChanceStep = 3;
	static constexpr int MaxDoubleStatusChance = 25;

	GeneratorLevel generator_;
	LevelBuilder builder_;
};

#endif
