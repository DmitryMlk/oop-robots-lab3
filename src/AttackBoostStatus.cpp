#include "AttackBoostStatus.h"

#include <stdexcept>

AttackBoostStatus::AttackBoostStatus(int turns, int bonus) : turnsLeft_(turns), bonus_(bonus){
	if(turns <= 0 || bonus <= 0){
		throw std::invalid_argument("Длительность и бонус усиления атаки должны быть положительными");
	}
}

StatusKind AttackBoostStatus::getKind() const{
	return StatusKind::AttackBoost;
}

std::string AttackBoostStatus::getName() const{
	return "Усиление атаки";
}

int AttackBoostStatus::getStrength() const{
	return turnsLeft_;
}

bool AttackBoostStatus::isExpired() const{
	return turnsLeft_ == 0;
}

void AttackBoostStatus::stackWith(const Status& other){
	turnsLeft_ += other.getStrength();
}

void AttackBoostStatus::onAttach(Robot&){}

bool AttackBoostStatus::interceptAction(RobotAction){
	return false;
}

int AttackBoostStatus::absorbDamage(int damage){
	return damage;
}

int AttackBoostStatus::getAttackBonus() const{
	return bonus_;
}

void AttackBoostStatus::onTurnEnd(Robot&){
	--turnsLeft_;
}

std::unique_ptr<Status> AttackBoostStatus::clone() const{
	return std::make_unique<AttackBoostStatus>(*this);
}

StatusRecord AttackBoostStatus::toRecord() const{
	return StatusRecord{StatusKind::AttackBoost, turnsLeft_, bonus_};
}
