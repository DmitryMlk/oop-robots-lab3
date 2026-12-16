#ifndef ROBOT_GAME_CELL_STATUS_TRIGGER_H
#define ROBOT_GAME_CELL_STATUS_TRIGGER_H

#include <random>

#include "GameReporter.h"
#include "PlayingField.h"
#include "Position.h"
#include "Robot.h"

class CellStatusTrigger{
public:
	CellStatusTrigger(PlayingField& field, const GameReporter& reporter);

	void activate(Robot& robot, const Position& position);

private:
	PlayingField& field_;
	const GameReporter& reporter_;
	std::mt19937 randomEngine_;
};

#endif
