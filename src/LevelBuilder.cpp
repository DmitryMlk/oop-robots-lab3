#include "LevelBuilder.h"

std::unique_ptr<Level> LevelBuilder::build(int number, const LevelLayout& layout, const DifficultySettings& difficulty, const GameReporter& reporter){
	auto level = std::make_unique<Level>(number, layout.getField(), layout.getPlayerStart(), reporter);
	for(const EnemySpawn& spawn : layout.getEnemies()){
		level->getRegistry().addRobot(robotFactory_.createEnemy(spawn.rank, difficulty.getEnemyStrengthPercent()), spawn.position);
	}
	return level;
}
