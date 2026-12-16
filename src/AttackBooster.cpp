#include "AttackBooster.h"

#include "AttackBoostStatus.h"
#include "Robot.h"

ItemKind AttackBooster::getKind() const{
	return ItemKind::AttackBooster;
}

std::string AttackBooster::getName() const{
	return "Усилитель атаки";
}

void AttackBooster::use(Robot& user){
	user.addStatus(std::make_unique<AttackBoostStatus>(BoostTurns, AttackBonus));
}

std::unique_ptr<Item> AttackBooster::clone() const{
	return std::make_unique<AttackBooster>(*this);
}
