#include "TurnState.h"

#include <stdexcept>

TurnState::TurnState() : TurnState(1, 0){}

TurnState::TurnState(int turnNumber, int abilityUses) : turnNumber_(turnNumber), abilityUses_(abilityUses){
	if(turnNumber_ < 1){
		throw std::invalid_argument("Номер хода должен быть положительным");
	}
	if(abilityUses_ < 0){
		throw std::invalid_argument("Количество применённых способностей не может быть отрицательным");
	}
}

int TurnState::getTurnNumber() const{
	return turnNumber_;
}

int TurnState::getAbilityUses() const{
	return abilityUses_;
}

void TurnState::registerAbilityUse(){
	++abilityUses_;
}

void TurnState::startNextTurn(){
	++turnNumber_;
	abilityUses_ = 0;
}
