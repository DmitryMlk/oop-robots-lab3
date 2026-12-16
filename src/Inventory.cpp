#include "Inventory.h"

#include <stdexcept>

Inventory::Inventory(std::size_t capacity) : capacity_(capacity){
	if(capacity == 0){
		throw std::invalid_argument("Вместимость инвентаря должна быть положительной");
	}
}

std::size_t Inventory::getCapacity() const{
	return capacity_;
}

std::size_t Inventory::getItemCount() const{
	return items_.size();
}

const Item& Inventory::getItem(std::size_t index) const{
	return *items_.at(index);
}

bool Inventory::addItem(std::unique_ptr<Item> item){
	if(item == nullptr || items_.size() >= capacity_){
		return false;
	}
	items_.push_back(std::move(item));
	return true;
}

bool Inventory::useItem(std::size_t index, Robot& user){
	if(index >= items_.size()){
		return false;
	}
	std::unique_ptr<Item> item = std::move(items_[index]);
	items_.erase(items_.begin() + static_cast<std::ptrdiff_t>(index));
	item->use(user);
	return true;
}
