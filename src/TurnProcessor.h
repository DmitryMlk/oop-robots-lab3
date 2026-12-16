#ifndef ROBOT_GAME_TURN_PROCESSOR_H
#define ROBOT_GAME_TURN_PROCESSOR_H

#include "DifficultySettings.h"
#include "GameReporter.h"
#include "GeneratorStatus.h"
#include "Level.h"
#include "TurnState.h"

class TurnProcessor{
public:
	TurnProcessor(const GameReporter& reporter, const DifficultySettings& difficulty);

	void finishTurn(Level& level, TurnState& turn);

private:
	void recoverRobots(const Level& level) const;
	void applyRandomStatus(Level& level);

	const GameReporter& reporter_;
	const DifficultySettings& difficulty_;
	GeneratorStatus statusGenerator_;
};

#endif
