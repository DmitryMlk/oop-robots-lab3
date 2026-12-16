#ifndef ROBOT_GAME_STANDARD_THEME_H
#define ROBOT_GAME_STANDARD_THEME_H

#include "CellAppearance.h"
#include "GameRenderer.h"

class StandardTheme{
public:
	CellAppearance getAppearance(RenderMode mode, VisualEntity entity) const;

private:
	char getSymbol(VisualEntity entity) const;
	ConsoleColor getBaseColor(VisualEntity entity) const;
	ConsoleColor getHighlightColor(RenderMode mode, VisualEntity entity) const;
};

#endif
