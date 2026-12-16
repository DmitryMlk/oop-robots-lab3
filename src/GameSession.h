#ifndef ROBOT_GAME_GAME_SESSION_H
#define ROBOT_GAME_GAME_SESSION_H

#include <cstddef>
#include <optional>
#include <vector>

#include "DifficultySettings.h"
#include "Direction.h"
#include "GameMode.h"
#include "GameSnapshot.h"
#include "Level.h"
#include "Position.h"
#include "RankReward.h"
#include "TurnState.h"

enum class GamePhase{
	PlayerTurn,
	ChoosingReward,
	Victory,
	Defeat
};

class GameSession{
public:
	virtual ~GameSession() = default;

	virtual GamePhase getPhase() const = 0;
	virtual GameMode getMode() const = 0;
	virtual std::optional<int> getLevelCount() const = 0;
	virtual const Level& getLevel() const = 0;
	virtual const TurnState& getTurnState() const = 0;
	virtual const DifficultySettings& getDifficulty() const = 0;
	virtual std::vector<RankReward> getAvailableRewards() const = 0;

	virtual void movePlayer(Direction direction) = 0;
	virtual void useAbility(std::size_t index, const std::optional<Position>& target) = 0;
	virtual void useItem(std::size_t index) = 0;
	virtual void endTurn() = 0;
	virtual void chooseReward(std::size_t index) = 0;

	virtual GameSnapshot createSnapshot() const = 0;
};

#endif
