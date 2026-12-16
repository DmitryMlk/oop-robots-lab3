#include "LevelTransition.h"

#include <memory>
#include <stdexcept>

LevelTransition::LevelTransition(const GameReporter& reporter, const DifficultySettings& difficulty)
	: reporter_(reporter), difficulty_(difficulty){}

void LevelTransition::movePlayer(Level& from, Level& to) const{
	const Robot* player = from.findPlayer();
	if(player == nullptr){
		throw std::logic_error("На пройденном уровне нет робота игрока");
	}
	std::unique_ptr<Robot> robot = from.getRegistry().extractRobot(*player);
	robot->restoreFullEnergy();
	if(difficulty_.keepsStatusesBetweenLevels()){
		reporter_.reportGameInfo("Модификатор сложности: статусы игрока сохранены при переходе на уровень");
	} else{
		robot->clearStatuses();
	}
	to.getRegistry().addRobot(std::move(robot), to.getPlayerStart());
	reporter_.reportGameInfo("Игрок перенесён на уровень " + std::to_string(to.getNumber()) + ": энергия сброшена до максимума, ранг, способности, опыт и здоровье сохранены");
}
