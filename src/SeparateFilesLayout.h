#ifndef ROBOT_GAME_SEPARATE_FILES_LAYOUT_H
#define ROBOT_GAME_SEPARATE_FILES_LAYOUT_H

#include <string>

#include "GameEvent.h"

class SeparateFilesLayout{
public:
	explicit SeparateFilesLayout(const std::string& directory);

	std::string getFilePath(LogLevel level) const;

private:
	std::string infoFilePath_;
	std::string errorFilePath_;
};

#endif
