#include "ShieldStatus.h"

#include <stdexcept>

ShieldStatus::ShieldStatus(int capacity) : capacity_(capacity), broken_(false){
	if(capacity <= 0){
		throw std::invalid_argument("Размер щита должен быть положительным");
	}
}

StatusKind ShieldStatus::getKind() const{
	return StatusKind::Shield;
}

std::string ShieldStatus::getName() const{
	return "Щит";
}

int ShieldStatus::getStrength() const{
	return capacity_;
}

bool ShieldStatus::isExpired() const{
	return broken_;
}

void ShieldStatus::stackWith(const Status& other){
	capacity_ += other.getStrength();
}

void ShieldStatus::onAttach(Robot&){}

bool ShieldStatus::interceptAction(RobotAction){
	return false;
}

int ShieldStatus::absorbDamage(int damage){
	if(damage <= capacity_){
		return 0;
	}
	broken_ = true;
	return damage - capacity_;
}

int ShieldStatus::getAttackBonus() const{
	return 0;
}

void ShieldStatus::onTurnEnd(Robot&){}

std::unique_ptr<Status> ShieldStatus::clone() const{
	return std::make_unique<ShieldStatus>(*this);
}

StatusRecord ShieldStatus::toRecord() const{
	return StatusRecord{StatusKind::Shield, capacity_, 0};
}
