#include "LogRecordFormatter.h"

#include <chrono>
#include <ctime>
#include <iomanip>
#include <sstream>

std::string LogRecordFormatter::format(const GameEvent& event) const{
	return "[" + getCurrentTime() + "] [" + getLevelTag(event.getLevel()) + "] " + event.getMessage();
}

std::string LogRecordFormatter::getCurrentTime() const{
	std::time_t now = std::chrono::system_clock::to_time_t(std::chrono::system_clock::now());
	std::tm localTime{};
#ifdef _WIN32
	localtime_s(&localTime, &now);
#else
	localtime_r(&now, &localTime);
#endif
	std::ostringstream stream;
	stream << std::put_time(&localTime, "%Y-%m-%d %H:%M:%S");
	return stream.str();
}

std::string LogRecordFormatter::getLevelTag(LogLevel level) const{
	switch(level){
		case LogLevel::ProgramInfo: return "PROGRAM_INFO";
		case LogLevel::GameInfo: return "GAME_INFO";
		case LogLevel::ProgramError: return "PROGRAM_ERROR";
		case LogLevel::GameError: return "GAME_ERROR";
	}
	return "UNKNOWN";
}
