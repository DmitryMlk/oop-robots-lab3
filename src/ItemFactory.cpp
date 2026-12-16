#include "ItemFactory.h"

#include <stdexcept>

#include "AttackBooster.h"
#include "EnergyCell.h"
#include "RepairKit.h"

std::unique_ptr<Item> ItemFactory::create(ItemKind kind) const{
	switch(kind){
		case ItemKind::RepairKit:
			return std::make_unique<RepairKit>();
		case ItemKind::EnergyCell:
			return std::make_unique<EnergyCell>();
		case ItemKind::AttackBooster:
			return std::make_unique<AttackBooster>();
	}
	throw std::invalid_argument("Неизвестный вид предмета");
}
