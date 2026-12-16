#include "TurnProcessor.h"

#include <string>

TurnProcessor::TurnProcessor(const GameReporter& reporter, const DifficultySettings& difficulty)
	: reporter_(reporter), difficulty_(difficulty){}

void TurnProcessor::finishTurn(Level& level, TurnState& turn){
	reporter_.reportGameInfo("Игрок завершил ход " + std::to_string(turn.getTurnNumber()) + ", ходят враги");
	level.getEnemyController().makeMoves();
	recoverRobots(level);
	level.getRegistry().removeDestroyedRobots();
	turn.startNextTurn();
	if(level.findPlayer() == nullptr){
		return;
	}
	reporter_.reportGameInfo("Начался ход " + std::to_string(turn.getTurnNumber()));
	if(difficulty_.appliesRandomStatusEachTurn()){
		applyRandomStatus(level);
	}
}

void TurnProcessor::recoverRobots(const Level& level) const{
	for(Robot* robot : level.getRegistry().getAllRobots()){
		robot->recoverAfterTurn();
	}
}

void TurnProcessor::applyRandomStatus(Level& level){
	Robot* player = level.findPlayer();
	std::unique_ptr<Status> status = statusGenerator_.createRandomStatus();
	reporter_.reportStatusApplied(*player, *status, "модификатор сложности");
	player->addStatus(std::move(status));
}
