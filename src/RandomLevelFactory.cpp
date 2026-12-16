#include "RandomLevelFactory.h"

#include <algorithm>
#include <stdexcept>
#include <string>

std::unique_ptr<Level> RandomLevelFactory::createLevel(int number, const DifficultySettings& difficulty, const GameReporter& reporter){
	LevelParameters parameters = getParameters(number);
	int statusChance = parameters.singleStatusChancePercent + parameters.doubleStatusChancePercent;
	std::string message = "Сгенерирован уровень " + std::to_string(number);
	message += ": поле " + std::to_string(parameters.width) + "x" + std::to_string(parameters.height);
	message += ", врагов " + std::to_string(parameters.enemyCount) + ", ранг врагов " + std::to_string(parameters.enemyRank);
	message += ", шанс клетки со статусом " + std::to_string(statusChance) + "%";
	reporter.reportGameInfo(message);
	return builder_.build(number, generator_.generate(parameters), difficulty, reporter);
}

LevelParameters RandomLevelFactory::getParameters(int levelNumber) const{
	if(levelNumber < 1){
		throw std::invalid_argument("Номер уровня должен быть положительным");
	}
	return LevelParameters{
		grow(BaseWidth, 1, levelNumber, MaxWidth),
		grow(BaseHeight, 1, levelNumber, MaxHeight),
		grow(BaseEnemyCount, 1, levelNumber, MaxEnemyCount),
		grow(1, 1, levelNumber, MaxEnemyRank),
		grow(BaseSingleStatusChance, SingleStatusChanceStep, levelNumber, MaxSingleStatusChance),
		grow(BaseDoubleStatusChance, DoubleStatusChanceStep, levelNumber, MaxDoubleStatusChance)};
}

int RandomLevelFactory::grow(int base, int step, int levelNumber, int limit) const{
	long long value = base + static_cast<long long>(step) * (levelNumber - 1);
	return static_cast<int>(std::min<long long>(value, limit));
}
