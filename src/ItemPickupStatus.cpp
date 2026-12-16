#include "ItemPickupStatus.h"

#include <stdexcept>

#include "Inventory.h"
#include "Robot.h"

ItemPickupStatus::ItemPickupStatus(std::unique_ptr<Item> item) : item_(std::move(item)){
	if(item_ == nullptr){
		throw std::invalid_argument("Статус получения предмета должен содержать предмет");
	}
}

ItemPickupStatus::ItemPickupStatus(const ItemPickupStatus& other)
	: item_(other.item_ != nullptr ? other.item_->clone() : nullptr){}

StatusKind ItemPickupStatus::getKind() const{
	return StatusKind::ItemPickup;
}

std::string ItemPickupStatus::getName() const{
	return "Предмет";
}

int ItemPickupStatus::getStrength() const{
	return item_ != nullptr ? 1 : 0;
}

bool ItemPickupStatus::isExpired() const{
	return item_ == nullptr;
}

void ItemPickupStatus::stackWith(const Status&){}

void ItemPickupStatus::onAttach(Robot& owner){
	Inventory* inventory = owner.getInventory();
	if(inventory != nullptr){
		inventory->addItem(std::move(item_));
	}
	item_.reset();
}

bool ItemPickupStatus::interceptAction(RobotAction){
	return false;
}

int ItemPickupStatus::absorbDamage(int damage){
	return damage;
}

int ItemPickupStatus::getAttackBonus() const{
	return 0;
}

void ItemPickupStatus::onTurnEnd(Robot&){}

std::unique_ptr<Status> ItemPickupStatus::clone() const{
	return std::make_unique<ItemPickupStatus>(*this);
}

StatusRecord ItemPickupStatus::toRecord() const{
	int itemKind = item_ != nullptr ? static_cast<int>(item_->getKind()) : 0;
	return StatusRecord{StatusKind::ItemPickup, getStrength(), itemKind};
}
