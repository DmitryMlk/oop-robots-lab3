#include "LimitedValue.h"

#include <algorithm>
#include <stdexcept>

LimitedValue::LimitedValue(int maximum) : LimitedValue(maximum, maximum){}

LimitedValue::LimitedValue(int current, int maximum) : current_(current), maximum_(maximum){
	requirePositiveMaximum(maximum);
	if(current < 0 || current > maximum){
		throw std::invalid_argument("Текущее значение должно быть в диапазоне от 0 до максимума");
	}
}

int LimitedValue::getCurrent() const{
	return current_;
}

int LimitedValue::getMaximum() const{
	return maximum_;
}

bool LimitedValue::isEmpty() const{
	return current_ == 0;
}

void LimitedValue::increase(int amount){
	requireNonNegativeAmount(amount);
	current_ += std::min(amount, maximum_ - current_);
}

void LimitedValue::decrease(int amount){
	requireNonNegativeAmount(amount);
	current_ -= std::min(amount, current_);
}

bool LimitedValue::trySpend(int amount){
	requireNonNegativeAmount(amount);
	if(amount > current_){
		return false;
	}
	current_ -= amount;
	return true;
}

void LimitedValue::fill(){
	current_ = maximum_;
}

void LimitedValue::setMaximum(int maximum){
	requirePositiveMaximum(maximum);
	maximum_ = maximum;
	current_ = std::min(current_, maximum_);
}

void LimitedValue::requireNonNegativeAmount(int amount) const{
	if(amount < 0){
		throw std::invalid_argument("Величина изменения не может быть отрицательной");
	}
}

void LimitedValue::requirePositiveMaximum(int maximum) const{
	if(maximum <= 0){
		throw std::invalid_argument("Максимальное значение должно быть положительным");
	}
}
