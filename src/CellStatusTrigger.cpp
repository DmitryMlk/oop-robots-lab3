#include "CellStatusTrigger.h"

CellStatusTrigger::CellStatusTrigger(PlayingField& field, const GameReporter& reporter)
	: field_(field), reporter_(reporter), randomEngine_(std::random_device{}()){}

void CellStatusTrigger::activate(Robot& robot, const Position& position){
	FieldCell& cell = field_.getCell(position);
	if(cell.getStatusCount() == 0){
		return;
	}
	for(std::size_t index = 0; index < cell.getStatusCount(); ++index){
		reporter_.reportStatusApplied(robot, cell.getStatus(index), "клетка поля");
		robot.addStatus(cell.getStatus(index).clone());
	}
	std::uniform_int_distribution<std::size_t> indexDistribution(0, cell.getStatusCount() - 1);
	cell.removeStatus(indexDistribution(randomEngine_));
}
