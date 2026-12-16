#ifndef ROBOT_GAME_ITEM_H
#define ROBOT_GAME_ITEM_H

#include <memory>
#include <string>

#include "ItemKind.h"

class Robot;

class Item{
public:
	virtual ~Item() = default;

	virtual ItemKind getKind() const = 0;
	virtual std::string getName() const = 0;
	virtual void use(Robot& user) = 0;
	virtual std::unique_ptr<Item> clone() const = 0;
};

#endif
