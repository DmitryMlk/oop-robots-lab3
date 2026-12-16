#include "EndlessLevelSource.h"

GameMode EndlessLevelSource::getMode() const{
	return GameMode::Endless;
}

std::optional<int> EndlessLevelSource::getLevelCount() const{
	return std::nullopt;
}

bool EndlessLevelSource::hasLevel(int number) const{
	return number >= 1;
}

std::unique_ptr<Level> EndlessLevelSource::createLevel(int number, const DifficultySettings& difficulty, const GameReporter& reporter){
	return levelFactory_.createLevel(number, difficulty, reporter);
}
