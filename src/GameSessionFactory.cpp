#include "GameSessionFactory.h"

#include <stdexcept>
#include <utility>

#include "EndlessLevelSource.h"
#include "FixedLevelSource.h"
#include "Game.h"
#include "RandomLevelSource.h"

using RandomModeSource = RandomLevelSource<GameSessionFactory::RandomModeLevelCount>;

GameSessionFactory::GameSessionFactory(const GameReporter& reporter, std::string fixedLevelsPath)
	: reporter_(reporter), fixedLevelsPath_(std::move(fixedLevelsPath)){}

std::unique_ptr<GameSession> GameSessionFactory::createNewGame(GameMode mode, const DifficultySettings& difficulty) const{
	switch(mode){
		case GameMode::Fixed:
			return std::make_unique<Game<FixedLevelSource>>(FixedLevelSource(fixedLevelsPath_), difficulty, reporter_);
		case GameMode::Random:
			return std::make_unique<Game<RandomModeSource>>(RandomModeSource(), difficulty, reporter_);
		case GameMode::Endless:
			return std::make_unique<Game<EndlessLevelSource>>(EndlessLevelSource(), difficulty, reporter_);
	}
	throw std::invalid_argument("Неизвестный режим игры");
}

std::unique_ptr<GameSession> GameSessionFactory::restoreGame(const GameSnapshot& snapshot) const{
	switch(snapshot.mode){
		case GameMode::Fixed:
			return std::make_unique<Game<FixedLevelSource>>(FixedLevelSource(fixedLevelsPath_), snapshot, reporter_);
		case GameMode::Random:
			return std::make_unique<Game<RandomModeSource>>(RandomModeSource(), snapshot, reporter_);
		case GameMode::Endless:
			return std::make_unique<Game<EndlessLevelSource>>(EndlessLevelSource(), snapshot, reporter_);
	}
	throw std::invalid_argument("Неизвестный режим игры");
}
