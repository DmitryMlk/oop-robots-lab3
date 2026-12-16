#include "FieldCell.h"

#include <stdexcept>

FieldCell::FieldCell() : FieldCell(true, MinMovementCost){}

FieldCell::FieldCell(bool passable, int movementCost) : passable_(passable), movementCost_(movementCost){
	if(movementCost < MinMovementCost || movementCost > MaxMovementCost){
		throw std::invalid_argument("Сложность прохождения клетки вне допустимого диапазона");
	}
}

FieldCell::FieldCell(const FieldCell& other) : passable_(other.passable_), movementCost_(other.movementCost_){
	for(const auto& status : other.statuses_){
		statuses_.push_back(status->clone());
	}
}

FieldCell& FieldCell::operator=(const FieldCell& other){
	if(this != &other){
		FieldCell copy(other);
		*this = std::move(copy);
	}
	return *this;
}

bool FieldCell::isPassable() const{
	return passable_;
}

int FieldCell::getMovementCost() const{
	return movementCost_;
}

std::size_t FieldCell::getStatusCount() const{
	return statuses_.size();
}

const Status& FieldCell::getStatus(std::size_t index) const{
	return *statuses_.at(index);
}

void FieldCell::addStatus(std::unique_ptr<Status> status){
	if(status == nullptr){
		throw std::invalid_argument("Нельзя добавить на клетку несуществующий статус");
	}
	if(!passable_){
		throw std::logic_error("На непроходимую клетку нельзя добавить статус");
	}
	if(statuses_.size() >= MaxStatusCount){
		throw std::logic_error("На клетке уже максимальное количество статусов");
	}
	statuses_.push_back(std::move(status));
}

void FieldCell::removeStatus(std::size_t index){
	if(index >= statuses_.size()){
		throw std::out_of_range("На клетке нет статуса с таким номером");
	}
	statuses_.erase(statuses_.begin() + static_cast<std::ptrdiff_t>(index));
}
