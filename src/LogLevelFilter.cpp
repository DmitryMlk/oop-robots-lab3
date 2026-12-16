#include "LogLevelFilter.h"

LogLevelFilter::LogLevelFilter() : enabledLevels_(AllLevels.begin(), AllLevels.end()){}

bool LogLevelFilter::isEnabled(LogLevel level) const{
	return enabledLevels_.count(level) > 0;
}

void LogLevelFilter::toggle(LogLevel level){
	if(!enabledLevels_.erase(level)){
		enabledLevels_.insert(level);
	}
}

const std::array<LogLevel, 4>& LogLevelFilter::getAllLevels() const{
	return AllLevels;
}
