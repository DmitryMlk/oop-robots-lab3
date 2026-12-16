#ifndef ROBOT_GAME_RANDOM_LEVEL_SOURCE_H
#define ROBOT_GAME_RANDOM_LEVEL_SOURCE_H

#include <memory>
#include <optional>

#include "DifficultySettings.h"
#include "GameMode.h"
#include "GameReporter.h"
#include "Level.h"
#include "RandomLevelFactory.h"

template<int LevelCount>
class RandomLevelSource{
	static_assert(LevelCount > 0, "Количество случайных уровней должно быть положительным");

public:
	GameMode getMode() const{
		return GameMode::Random;
	}

	std::optional<int> getLevelCount() const{
		return LevelCount;
	}

	bool hasLevel(int number) const{
		return number >= 1 && number <= LevelCount;
	}

	std::unique_ptr<Level> createLevel(int number, const DifficultySettings& difficulty, const GameReporter& reporter){
		return levelFactory_.createLevel(number, difficulty, reporter);
	}

private:
	RandomLevelFactory levelFactory_;
};

#endif
