#include "PlayingField.h"

#include <stdexcept>

PlayingField::PlayingField(int width, int height) : width_(width), height_(height){
	if(width < MinSize || width > MaxSize || height < MinSize || height > MaxSize){
		throw std::invalid_argument("Размер поля вне допустимого диапазона");
	}
	cells_.resize(static_cast<std::size_t>(width_) * height_);
}

int PlayingField::getWidth() const{
	return width_;
}

int PlayingField::getHeight() const{
	return height_;
}

bool PlayingField::contains(const Position& position) const{
	return position.getX() >= 0 && position.getX() < width_
		&& position.getY() >= 0 && position.getY() < height_;
}

const FieldCell& PlayingField::getCell(const Position& position) const{
	return cells_[toIndex(position)];
}

FieldCell& PlayingField::getCell(const Position& position){
	return cells_[toIndex(position)];
}

void PlayingField::setCell(const Position& position, const FieldCell& cell){
	cells_[toIndex(position)] = cell;
}

int PlayingField::toIndex(const Position& position) const{
	if(!contains(position)){
		throw std::out_of_range("Позиция за пределами поля");
	}
	return position.getY() * width_ + position.getX();
}
