#include "SingleFileLayout.h"

SingleFileLayout::SingleFileLayout(const std::string& directory) : filePath_(directory + "/game.log"){}

std::string SingleFileLayout::getFilePath(LogLevel) const{
	return filePath_;
}
