#include "SlowStatus.h"

#include <stdexcept>

SlowStatus::SlowStatus(int turns) : turnsLeft_(turns){
	if(turns <= 0){
		throw std::invalid_argument("Длительность замедления должна быть положительной");
	}
}

StatusKind SlowStatus::getKind() const{
	return StatusKind::Slow;
}

std::string SlowStatus::getName() const{
	return "Замедление";
}

int SlowStatus::getStrength() const{
	return turnsLeft_;
}

bool SlowStatus::isExpired() const{
	return turnsLeft_ == 0;
}

void SlowStatus::stackWith(const Status& other){
	turnsLeft_ += other.getStrength();
}

void SlowStatus::onAttach(Robot&){}

bool SlowStatus::interceptAction(RobotAction action){
	return action == RobotAction::Move;
}

int SlowStatus::absorbDamage(int damage){
	return damage;
}

int SlowStatus::getAttackBonus() const{
	return 0;
}

void SlowStatus::onTurnEnd(Robot&){
	--turnsLeft_;
}

std::unique_ptr<Status> SlowStatus::clone() const{
	return std::make_unique<SlowStatus>(*this);
}

StatusRecord SlowStatus::toRecord() const{
	return StatusRecord{StatusKind::Slow, turnsLeft_, 0};
}
