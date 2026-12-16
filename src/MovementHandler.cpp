#include "MovementHandler.h"

#include <optional>
#include <stdexcept>

MovementHandler::MovementHandler(const PlayingField& field, RegistryRobot& registry, CellStatusTrigger& cellStatusTrigger, const GameReporter& reporter)
	: field_(field), registry_(registry), cellStatusTrigger_(cellStatusTrigger), reporter_(reporter){}

MoveResult MovementHandler::moveRobot(Robot& robot, Direction direction){
	Position currentPosition = robot.getPosition();
	Position targetPosition = currentPosition.shifted(direction);
	if(!field_.contains(targetPosition)){
		return MoveResult::OutOfBounds;
	}

	const FieldCell& targetCell = field_.getCell(targetPosition);
	if(!targetCell.isPassable()){
		return MoveResult::ImpassableCell;
	}

	Robot* targetRobot = registry_.findRobotAt(targetPosition);
	if(targetRobot != nullptr){
		return interact(robot, currentPosition, *targetRobot, targetPosition);
	}

	if(robot.isActionBlocked(RobotAction::Move)){
		return MoveResult::Slowed;
	}
	if(!robot.spendMovementPoints(targetCell.getMovementCost())){
		return MoveResult::NotEnoughMovementPoints;
	}
	reporter_.reportMove(robot, currentPosition, targetPosition);
	relocateRobot(robot, targetPosition);
	return MoveResult::Moved;
}

MoveResult MovementHandler::interact(Robot& robot, const Position& position, Robot& target, const Position& targetPosition){
	if(!robot.interactWith(target)){
		return MoveResult::InteractionFailed;
	}
	reporter_.reportInteraction(robot, position, target, targetPosition);
	return robot.isEnemyOf(target) ? MoveResult::Attacked : MoveResult::Healed;
}

void MovementHandler::relocateRobot(Robot& robot, const Position& destination){
	registry_.moveRobot(robot, destination);
	cellStatusTrigger_.activate(robot, destination);
}
