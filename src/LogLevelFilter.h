#ifndef ROBOT_GAME_LOG_LEVEL_FILTER_H
#define ROBOT_GAME_LOG_LEVEL_FILTER_H

#include <array>
#include <set>

#include "GameEvent.h"

enum class LogFileMode{
	SingleFile,
	SeparateFiles
};

class LogLevelFilter{
public:
	LogLevelFilter();

	bool isEnabled(LogLevel level) const;
	void toggle(LogLevel level);
	const std::array<LogLevel, 4>& getAllLevels() const;

private:
	static constexpr std::array<LogLevel, 4> AllLevels{
		LogLevel::ProgramInfo, LogLevel::GameInfo, LogLevel::ProgramError, LogLevel::GameError};

	std::set<LogLevel> enabledLevels_;
};

#endif
