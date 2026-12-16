#include "FixedLevelSource.h"

#include <stdexcept>

#include "LevelFileParser.h"

FixedLevelSource::FixedLevelSource(const std::string& filePath) : layouts_(LevelFileParser().parse(filePath)){}

GameMode FixedLevelSource::getMode() const{
	return GameMode::Fixed;
}

std::optional<int> FixedLevelSource::getLevelCount() const{
	return static_cast<int>(layouts_.size());
}

bool FixedLevelSource::hasLevel(int number) const{
	return number >= 1 && number <= static_cast<int>(layouts_.size());
}

std::unique_ptr<Level> FixedLevelSource::createLevel(int number, const DifficultySettings& difficulty, const GameReporter& reporter){
	if(!hasLevel(number)){
		throw std::out_of_range("В файле нет уровня с таким номером");
	}
	reporter.reportGameInfo("Загружен уровень " + std::to_string(number) + " из файла уровней");
	return builder_.build(number, layouts_[static_cast<std::size_t>(number - 1)], difficulty, reporter);
}
