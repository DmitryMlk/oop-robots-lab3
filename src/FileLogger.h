#ifndef ROBOT_GAME_FILE_LOGGER_H
#define ROBOT_GAME_FILE_LOGGER_H

#include <filesystem>
#include <fstream>
#include <map>
#include <string>
#include <utility>

#include "EventListener.h"
#include "GameEvent.h"
#include "LogLevelFilter.h"
#include "LogRecordFormatter.h"

// FileLayout решает, в какой файл писать событие: std::string getFilePath(LogLevel) const
template<typename FileLayout>
class FileLogger : public EventListener{
public:
	FileLogger(FileLayout layout, const LogLevelFilter& filter) : layout_(std::move(layout)), filter_(filter){}

	void onEvent(const GameEvent& event) override{
		if(!filter_.isEnabled(event.getLevel())){
			return;
		}
		std::ofstream& stream = getStream(layout_.getFilePath(event.getLevel()));
		if(stream){
			stream << formatter_.format(event) << std::endl;
		}
	}

private:
	std::ofstream& getStream(const std::string& filePath){
		auto iterator = streams_.find(filePath);
		if(iterator == streams_.end()){
			std::error_code errorCode;
			std::filesystem::create_directories(std::filesystem::path(filePath).parent_path(), errorCode);
			iterator = streams_.emplace(filePath, std::ofstream(filePath, std::ios::app)).first;
		}
		return iterator->second;
	}

	FileLayout layout_;
	const LogLevelFilter& filter_;
	LogRecordFormatter formatter_;
	std::map<std::string, std::ofstream> streams_;
};

#endif
