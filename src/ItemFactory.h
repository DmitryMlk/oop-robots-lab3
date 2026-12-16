#ifndef ROBOT_GAME_ITEM_FACTORY_H
#define ROBOT_GAME_ITEM_FACTORY_H

#include <memory>

#include "Item.h"
#include "ItemKind.h"

class ItemFactory{
public:
	static constexpr int KindCount = 3;

	std::unique_ptr<Item> create(ItemKind kind) const;
};

#endif
