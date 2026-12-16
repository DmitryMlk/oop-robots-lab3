#ifndef ROBOT_GAME_COMMAND_H
#define ROBOT_GAME_COMMAND_H

#include <cstddef>
#include <optional>
#include <string>

#include "Direction.h"
#include "Position.h"

enum class CommandType{
	Move,
	UseAbility,
	UseItem,
	EndTurn,
	SwitchRenderMode,
	Save,
	Load,
	QuitToMenu,
	Invalid
};

struct Command{
	CommandType type = CommandType::Invalid;
	Direction direction = Direction::Up;
	std::size_t index = 0;
	std::optional<Position> target;
	std::string text;
};

#endif
