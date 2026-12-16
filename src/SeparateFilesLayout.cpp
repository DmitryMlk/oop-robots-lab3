#include "SeparateFilesLayout.h"

SeparateFilesLayout::SeparateFilesLayout(const std::string& directory)
	: infoFilePath_(directory + "/info.log"), errorFilePath_(directory + "/errors.log"){}

std::string SeparateFilesLayout::getFilePath(LogLevel level) const{
	bool isError = level == LogLevel::ProgramError || level == LogLevel::GameError;
	return isError ? errorFilePath_ : infoFilePath_;
}
