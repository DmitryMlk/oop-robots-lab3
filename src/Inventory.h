#ifndef ROBOT_GAME_INVENTORY_H
#define ROBOT_GAME_INVENTORY_H

#include <cstddef>
#include <memory>
#include <vector>

#include "Item.h"

class Robot;

class Inventory{
public:
	explicit Inventory(std::size_t capacity);

	std::size_t getCapacity() const;
	std::size_t getItemCount() const;
	const Item& getItem(std::size_t index) const;

	bool addItem(std::unique_ptr<Item> item);
	bool useItem(std::size_t index, Robot& user);

private:
	std::size_t capacity_;
	std::vector<std::unique_ptr<Item>> items_;
};

#endif
