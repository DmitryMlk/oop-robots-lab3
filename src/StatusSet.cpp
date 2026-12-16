#include "StatusSet.h"

#include <algorithm>
#include <stdexcept>

void StatusSet::add(std::unique_ptr<Status> status, Robot& owner){
	if(status == nullptr){
		throw std::invalid_argument("Нельзя добавить несуществующий статус");
	}
	status->onAttach(owner);
	if(status->isExpired()){
		return;
	}
	Status* existing = findActive(status->getKind());
	if(existing != nullptr){
		existing->stackWith(*status);
	} else{
		statuses_.push_back(std::move(status));
	}
}

bool StatusSet::interceptAction(RobotAction action){
	bool isBlocked = false;
	for(const auto& status : statuses_){
		if(!status->isExpired() && status->interceptAction(action)){
			isBlocked = true;
		}
	}
	removeExpired();
	return isBlocked;
}

int StatusSet::absorbDamage(int damage){
	for(const auto& status : statuses_){
		if(damage == 0){
			break;
		}
		if(!status->isExpired()){
			damage = status->absorbDamage(damage);
		}
	}
	return damage;
}

int StatusSet::getAttackBonus() const{
	int bonus = 0;
	for(const Status* status : getActiveStatuses()){
		bonus += status->getAttackBonus();
	}
	return bonus;
}

void StatusSet::processTurnEnd(Robot& owner){
	for(std::size_t index = 0; index < statuses_.size(); ++index){
		if(!statuses_[index]->isExpired()){
			statuses_[index]->onTurnEnd(owner);
		}
	}
	removeExpired();
}

void StatusSet::clear(){
	statuses_.clear();
}

std::vector<const Status*> StatusSet::getActiveStatuses() const{
	std::vector<const Status*> activeStatuses;
	for(const auto& status : statuses_){
		if(!status->isExpired()){
			activeStatuses.push_back(status.get());
		}
	}
	return activeStatuses;
}

Status* StatusSet::findActive(StatusKind kind) const{
	for(const auto& status : statuses_){
		if(!status->isExpired() && status->getKind() == kind){
			return status.get();
		}
	}
	return nullptr;
}

void StatusSet::removeExpired(){
	statuses_.erase(std::remove_if(statuses_.begin(), statuses_.end(), [](const std::unique_ptr<Status>& status){ return status->isExpired(); }), statuses_.end());
}
