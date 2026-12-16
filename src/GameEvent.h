#ifndef ROBOT_GAME_GAME_EVENT_H
#define ROBOT_GAME_GAME_EVENT_H

#include <string>

enum class LogLevel{
	ProgramInfo,
	GameInfo,
	ProgramError,
	GameError
};

class GameEvent{
public:
	GameEvent(LogLevel level, std::string message);

	LogLevel getLevel() const;
	const std::string& getMessage() const;

private:
	LogLevel level_;
	std::string message_;
};

#endif
