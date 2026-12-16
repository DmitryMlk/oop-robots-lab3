#ifndef ROBOT_GAME_GAME_SESSION_FACTORY_H
#define ROBOT_GAME_GAME_SESSION_FACTORY_H

#include <memory>
#include <string>

#include "DifficultySettings.h"
#include "GameMode.h"
#include "GameReporter.h"
#include "GameSession.h"
#include "GameSnapshot.h"

class GameSessionFactory{
public:
	static constexpr int RandomModeLevelCount = 3;

	GameSessionFactory(const GameReporter& reporter, std::string fixedLevelsPath);

	std::unique_ptr<GameSession> createNewGame(GameMode mode, const DifficultySettings& difficulty) const;
	std::unique_ptr<GameSession> restoreGame(const GameSnapshot& snapshot) const;

private:
	const GameReporter& reporter_;
	std::string fixedLevelsPath_;
};

#endif
