#ifndef ROBOT_GAME_GAME_RENDERER_H
#define ROBOT_GAME_GAME_RENDERER_H

#include "GameSession.h"

enum class VisualizationKind{
	Standard,
	FromFile
};

enum class RenderMode{
	Standard,
	HighlightEnemies,
	HighlightImpassable,
	HighlightStatusCells
};

class GameRenderer{
public:
	virtual ~GameRenderer() = default;

	virtual void renderGame(const GameSession& session, RenderMode mode) const = 0;
};

#endif
