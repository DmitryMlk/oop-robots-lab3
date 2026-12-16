#ifndef ROBOT_GAME_TEXT_CATALOG_H
#define ROBOT_GAME_TEXT_CATALOG_H

#include <string>

#include "CellAppearance.h"
#include "DifficultySettings.h"
#include "GameEvent.h"
#include "GameMode.h"
#include "GameRenderer.h"
#include "KeyBindings.h"

class TextCatalog{
public:
	std::string getDifficultyName(Difficulty difficulty) const;
	std::string getModifierDescription(GameModifier modifier) const;
	std::string getModeName(GameMode mode) const;
	std::string getRenderModeName(RenderMode mode) const;
	std::string getCommandDescription(PlayerCommand command) const;
	std::string getLogLevelName(LogLevel level) const;
	std::string getEntityName(VisualEntity entity) const;
};

#endif
