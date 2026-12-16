#ifndef ROBOT_GAME_INPUT_CONSOLE_H
#define ROBOT_GAME_INPUT_CONSOLE_H

#include <cstddef>
#include <optional>
#include <sstream>
#include <string>

#include "Command.h"
#include "KeyBindings.h"

class InputConsole{
public:
	explicit InputConsole(const KeyBindings& bindings);

	Command readCommand() const;
	std::optional<int> readNumber() const;
	std::optional<std::string> readLine() const;
	bool isClosed() const;

private:
	Command createCommand(PlayerCommand command, std::istringstream& arguments) const;
	Command createAbilityCommand(std::istringstream& arguments) const;
	Command createItemCommand(std::istringstream& arguments) const;
	Command makeCommand(CommandType type, const std::string& text = "") const;
	Command makeMoveCommand(Direction direction) const;
	std::optional<std::size_t> readIndex(std::istringstream& arguments) const;
	std::string readSaveName(std::istringstream& arguments) const;

	const KeyBindings& bindings_;
};

#endif
