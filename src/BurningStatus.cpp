#include "BurningStatus.h"

#include <stdexcept>

#include "Robot.h"

BurningStatus::BurningStatus(int turns, int damagePerTurn) : turnsLeft_(turns), damagePerTurn_(damagePerTurn){
	if(turns <= 0 || damagePerTurn <= 0){
		throw std::invalid_argument("Длительность и урон горения должны быть положительными");
	}
}

StatusKind BurningStatus::getKind() const{
	return StatusKind::Burning;
}

std::string BurningStatus::getName() const{
	return "Горение";
}

int BurningStatus::getStrength() const{
	return turnsLeft_;
}

bool BurningStatus::isExpired() const{
	return turnsLeft_ == 0;
}

void BurningStatus::stackWith(const Status& other){
	turnsLeft_ += other.getStrength();
}

void BurningStatus::onAttach(Robot&){}

bool BurningStatus::interceptAction(RobotAction){
	return false;
}

int BurningStatus::absorbDamage(int damage){
	return damage;
}

int BurningStatus::getAttackBonus() const{
	return 0;
}

void BurningStatus::onTurnEnd(Robot& owner){
	owner.takeDamage(damagePerTurn_);
	--turnsLeft_;
}

std::unique_ptr<Status> BurningStatus::clone() const{
	return std::make_unique<BurningStatus>(*this);
}

StatusRecord BurningStatus::toRecord() const{
	return StatusRecord{StatusKind::Burning, turnsLeft_, damagePerTurn_};
}
