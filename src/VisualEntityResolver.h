#ifndef ROBOT_GAME_VISUAL_ENTITY_RESOLVER_H
#define ROBOT_GAME_VISUAL_ENTITY_RESOLVER_H

#include "CellAppearance.h"
#include "FieldCell.h"
#include "GameRenderer.h"
#include "Robot.h"

class VisualEntityResolver{
public:
	VisualEntity resolve(const FieldCell& cell, const Robot* robot, RenderMode mode) const;

private:
	VisualEntity resolveTerrain(const FieldCell& cell) const;
};

#endif
