#ifndef ROBOT_GAME_MOVEMENT_HANDLER_H
#define ROBOT_GAME_MOVEMENT_HANDLER_H

#include "CellStatusTrigger.h"
#include "Direction.h"
#include "GameReporter.h"
#include "PlayingField.h"
#include "Position.h"
#include "RegistryRobot.h"
#include "Robot.h"

enum class MoveResult{
	Moved,
	Attacked,
	Healed,
	InteractionFailed,
	OutOfBounds,
	ImpassableCell,
	NotEnoughMovementPoints,
	Slowed
};

class MovementHandler{
public:
	MovementHandler(const PlayingField& field, RegistryRobot& registry, CellStatusTrigger& cellStatusTrigger, const GameReporter& reporter);

	MoveResult moveRobot(Robot& robot, Direction direction);
	void relocateRobot(Robot& robot, const Position& destination);

private:
	MoveResult interact(Robot& robot, const Position& position, Robot& target, const Position& targetPosition);

	const PlayingField& field_;
	RegistryRobot& registry_;
	CellStatusTrigger& cellStatusTrigger_;
	const GameReporter& reporter_;
};

#endif
