#ifndef ROBOT_GAME_SINGLE_FILE_LAYOUT_H
#define ROBOT_GAME_SINGLE_FILE_LAYOUT_H

#include <string>

#include "GameEvent.h"

class SingleFileLayout{
public:
	explicit SingleFileLayout(const std::string& directory);

	std::string getFilePath(LogLevel level) const;

private:
	std::string filePath_;
};

#endif
