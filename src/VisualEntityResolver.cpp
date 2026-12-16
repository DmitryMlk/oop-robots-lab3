#include "VisualEntityResolver.h"

#include "Team.h"

VisualEntity VisualEntityResolver::resolve(const FieldCell& cell, const Robot* robot, RenderMode mode) const{
	if(robot != nullptr){
		return robot->getTeam() == Team::Player ? VisualEntity::Player : VisualEntity::Enemy;
	}
	if(mode == RenderMode::HighlightStatusCells && cell.getStatusCount() > 0){
		return cell.getStatusCount() == 1 ? VisualEntity::StatusCell : VisualEntity::DoubleStatusCell;
	}
	return resolveTerrain(cell);
}

VisualEntity VisualEntityResolver::resolveTerrain(const FieldCell& cell) const{
	if(!cell.isPassable()){
		return VisualEntity::Wall;
	}
	switch(cell.getMovementCost()){
		case FieldCell::MinMovementCost:
			return VisualEntity::Plain;
		case FieldCell::MaxMovementCost:
			return VisualEntity::Mountain;
		default:
			return VisualEntity::Rough;
	}
}
