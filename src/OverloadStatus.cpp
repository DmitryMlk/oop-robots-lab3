#include "OverloadStatus.h"

OverloadStatus::OverloadStatus() : triggered_(false){}

StatusKind OverloadStatus::getKind() const{
	return StatusKind::Overload;
}

std::string OverloadStatus::getName() const{
	return "Перегрузка";
}

int OverloadStatus::getStrength() const{
	return 1;
}

bool OverloadStatus::isExpired() const{
	return triggered_;
}

void OverloadStatus::stackWith(const Status&){}

void OverloadStatus::onAttach(Robot&){}

bool OverloadStatus::interceptAction(RobotAction action){
	if(action != RobotAction::UseAbility){
		return false;
	}
	triggered_ = true;
	return true;
}

int OverloadStatus::absorbDamage(int damage){
	return damage;
}

int OverloadStatus::getAttackBonus() const{
	return 0;
}

void OverloadStatus::onTurnEnd(Robot&){}

std::unique_ptr<Status> OverloadStatus::clone() const{
	return std::make_unique<OverloadStatus>(*this);
}

StatusRecord OverloadStatus::toRecord() const{
	return StatusRecord{StatusKind::Overload, getStrength(), 0};
}
