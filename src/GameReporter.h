#ifndef ROBOT_GAME_GAME_REPORTER_H
#define ROBOT_GAME_GAME_REPORTER_H

#include <optional>
#include <string>

#include "Ability.h"
#include "EventBus.h"
#include "GameEvent.h"
#include "Position.h"
#include "RankReward.h"
#include "Robot.h"
#include "Status.h"

enum class AbilityResult;
enum class MoveResult;

class GameReporter{
public:
	explicit GameReporter(const EventBus& eventBus);

	void reportProgramInfo(const std::string& message) const;
	void reportProgramError(const std::string& message) const;
	void reportGameInfo(const std::string& message) const;
	void reportGameError(const std::string& message) const;

	void reportMove(const Robot& robot, const Position& from, const Position& to) const;
	void reportInteraction(const Robot& robot, const Position& position, const Robot& target, const Position& targetPosition) const;
	void reportAbilityUse(const Robot& user, const Position& userPosition, const Ability& ability, const std::optional<Position>& target) const;
	void reportStatusApplied(const Robot& robot, const Status& status, const std::string& source) const;
	void reportRewardChosen(const RankReward& reward) const;
	void reportMoveFailure(MoveResult result) const;
	void reportAbilityFailure(AbilityResult result) const;

private:
	void publish(LogLevel level, const std::string& message) const;
	std::string describeRobot(const Robot& robot, const Position& position) const;
	std::string describePosition(const Position& position) const;

	const EventBus& eventBus_;
};

#endif
