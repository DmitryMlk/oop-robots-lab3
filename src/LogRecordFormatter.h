#ifndef ROBOT_GAME_LOG_RECORD_FORMATTER_H
#define ROBOT_GAME_LOG_RECORD_FORMATTER_H

#include <string>

#include "GameEvent.h"

class LogRecordFormatter{
public:
	std::string format(const GameEvent& event) const;

private:
	std::string getCurrentTime() const;
	std::string getLevelTag(LogLevel level) const;
};

#endif
