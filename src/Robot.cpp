#include "Robot.h"

#include <algorithm>
#include <stdexcept>

Robot::Robot(Team team, const RobotParams& characteristics)
	: team_(team),
	position_(0, 0),
	health_(characteristics.maxHealth),
	energy_(characteristics.maxEnergy),
	movementPoints_(characteristics.speed),
	attackPower_(characteristics.attackPower),
	experience_(0),
	experienceForNextRank_(characteristics.experienceForNextRank),
	rank_(1),
	pendingRankRewards_(0){
	validateCharacteristics();
}

Robot::Robot(Team team, const RobotStats& stats)
	: team_(team),
	position_(0, 0),
	health_(stats.health, stats.maxHealth),
	energy_(stats.energy, stats.maxEnergy),
	movementPoints_(stats.movementPoints, stats.speed),
	attackPower_(stats.attackPower),
	experience_(stats.experience),
	experienceForNextRank_(stats.experienceForNextRank),
	rank_(stats.rank),
	pendingRankRewards_(stats.pendingRankRewards){
	validateCharacteristics();
	if(experience_ < 0 || experience_ >= experienceForNextRank_){
		throw std::invalid_argument("Опыт должен быть от 0 до порога повышения ранга");
	}
	if(rank_ < 1){
		throw std::invalid_argument("Ранг робота должен быть положительным");
	}
	if(pendingRankRewards_ < 0){
		throw std::invalid_argument("Количество наград за ранг не может быть отрицательным");
	}
}

Team Robot::getTeam() const{
	return team_;
}

const Position& Robot::getPosition() const{
	return position_;
}

void Robot::setPosition(const Position& position){
	position_ = position;
}

bool Robot::isAlive() const{
	return !health_.isEmpty();
}

bool Robot::isEnemyOf(const Robot& other) const{
	return team_ != other.team_;
}

int Robot::getHealth() const{
	return health_.getCurrent();
}

int Robot::getMaxHealth() const{
	return health_.getMaximum();
}

int Robot::getAttackPower() const{
	return std::clamp(attackPower_ + statuses_.getAttackBonus(), MinAttackPower, MaxAttackPower);
}

int Robot::getEnergy() const{
	return energy_.getCurrent();
}

int Robot::getMaxEnergy() const{
	return energy_.getMaximum();
}

int Robot::getExperience() const{
	return experience_;
}

int Robot::getExperienceForNextRank() const{
	return experienceForNextRank_;
}

int Robot::getRank() const{
	return rank_;
}

int Robot::getSpeed() const{
	return movementPoints_.getMaximum();
}

int Robot::getMovementPoints() const{
	return movementPoints_.getCurrent();
}

int Robot::getExperienceReward() const{
	return rank_ * ExperienceRewardPerRank;
}

void Robot::takeDamage(int damage){
	if(damage < 0){
		throw std::invalid_argument("Урон не может быть отрицательным");
	}
	health_.decrease(statuses_.absorbDamage(damage));
}

void Robot::restoreHealth(int amount){
	health_.increase(amount);
}

bool Robot::spendEnergy(int amount){
	return energy_.trySpend(amount);
}

void Robot::restoreEnergy(int amount){
	energy_.increase(amount);
}

bool Robot::spendMovementPoints(int amount){
	return movementPoints_.trySpend(amount);
}

void Robot::changeAttackPower(int delta){
	attackPower_ = std::clamp(attackPower_ + delta, MinAttackPower, MaxAttackPower);
}

void Robot::changeSpeed(int delta){
	movementPoints_.setMaximum(std::clamp(getSpeed() + delta, MinSpeed, MaxSpeed));
}

void Robot::gainExperience(int amount){
	if(amount < 0){
		throw std::invalid_argument("Получаемый опыт не может быть отрицательным");
	}
	experience_ += amount;
	while(experience_ >= experienceForNextRank_){
		experience_ -= experienceForNextRank_;
		rankUp();
	}
}

bool Robot::interactWith(Robot& other){
	if(&other == this || !isAlive() || !other.isAlive()){
		return false;
	}
	if(!spendEnergy(InteractionEnergyCost)){
		return false;
	}
	if(isEnemyOf(other)){
		dealDamage(other, getAttackPower());
	} else{
		other.restoreHealth(HealAmount);
	}
	return true;
}

void Robot::dealDamage(Robot& target, int damage){
	if(!target.isAlive()){
		return;
	}
	target.takeDamage(damage);
	if(!target.isAlive()){
		gainExperience(target.getExperienceReward());
	}
}

void Robot::recoverAfterTurn(){
	statuses_.processTurnEnd(*this);
	restoreEnergy(EnergyRegeneration);
	movementPoints_.fill();
}

void Robot::restoreFullEnergy(){
	energy_.fill();
	movementPoints_.fill();
}

void Robot::raiseRankTo(int rank){
	while(rank_ < rank){
		rankUp();
	}
	pendingRankRewards_ = 0;
	movementPoints_.fill();
}

AbilityBook& Robot::getAbilities(){
	return abilities_;
}

const AbilityBook& Robot::getAbilities() const{
	return abilities_;
}

void Robot::addStatus(std::unique_ptr<Status> status){
	statuses_.add(std::move(status), *this);
}

bool Robot::isActionBlocked(RobotAction action){
	return statuses_.interceptAction(action);
}

const StatusSet& Robot::getStatuses() const{
	return statuses_;
}

void Robot::clearStatuses(){
	statuses_.clear();
}

void Robot::attachInventory(std::unique_ptr<Inventory> inventory){
	if(inventory == nullptr){
		throw std::invalid_argument("Нельзя выдать несуществующий инвентарь");
	}
	inventory_ = std::move(inventory);
}

Inventory* Robot::getInventory(){
	return inventory_.get();
}

const Inventory* Robot::getInventory() const{
	return inventory_.get();
}

bool Robot::hasRankReward() const{
	return pendingRankRewards_ > 0;
}

bool Robot::takeRankReward(){
	if(pendingRankRewards_ == 0){
		return false;
	}
	--pendingRankRewards_;
	return true;
}

void Robot::grantRankReward(){
	++pendingRankRewards_;
}

RobotStats Robot::captureStats() const{
	return RobotStats{getHealth(), getMaxHealth(), getEnergy(), getMaxEnergy(), getMovementPoints(), getSpeed(),
					attackPower_, experience_, experienceForNextRank_, rank_, pendingRankRewards_};
}

RobotState Robot::captureState() const{
	RobotState state{team_, captureStats(), {}, {}, 0, {}};
	for(std::size_t index = 0; index < abilities_.getCount(); ++index){
		const Ability& ability = abilities_.get(index);
		state.abilities.push_back(AbilityRecord{ability.getKind(), ability.getUpgradeCount()});
	}
	for(const Status* status : statuses_.getActiveStatuses()){
		state.statuses.push_back(status->toRecord());
	}
	if(inventory_ != nullptr){
		state.inventoryCapacity = inventory_->getCapacity();
		for(std::size_t index = 0; index < inventory_->getItemCount(); ++index){
			state.items.push_back(inventory_->getItem(index).getKind());
		}
	}
	return state;
}

void Robot::rankUp(){
	++rank_;
	++pendingRankRewards_;
	experienceForNextRank_ += ExperienceIncreasePerRank;

	health_.setMaximum(health_.getMaximum() + HealthBonusPerRank);
	health_.fill();
	energy_.setMaximum(energy_.getMaximum() + EnergyBonusPerRank);
	energy_.fill();
	changeAttackPower(AttackBonusPerRank);
	if(rank_ % RanksPerSpeedBonus == 0){
		changeSpeed(1);
	}
}

void Robot::validateCharacteristics() const{
	if(attackPower_ < MinAttackPower || attackPower_ > MaxAttackPower){
		throw std::invalid_argument("Сила атаки вне допустимого диапазона");
	}
	if(getSpeed() < MinSpeed || getSpeed() > MaxSpeed){
		throw std::invalid_argument("Скорость вне допустимого диапазона");
	}
	if(experienceForNextRank_ <= 0){
		throw std::invalid_argument("Опыт для повышения ранга должен быть положительным");
	}
}
