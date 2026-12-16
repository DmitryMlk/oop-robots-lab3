#include "StatusFactory.h"

#include <stdexcept>

#include "AttackBoostStatus.h"
#include "BurningStatus.h"
#include "ItemPickupStatus.h"
#include "OverloadStatus.h"
#include "ShieldStatus.h"
#include "SlowStatus.h"

std::unique_ptr<Status> StatusFactory::create(const StatusRecord& record) const{
	switch(record.kind){
		case StatusKind::Slow:
			return std::make_unique<SlowStatus>(record.strength);
		case StatusKind::Overload:
			if(record.strength != 1){
				throw std::invalid_argument("Перегрузка не может накапливаться");
			}
			return std::make_unique<OverloadStatus>();
		case StatusKind::Burning:
			return std::make_unique<BurningStatus>(record.strength, record.parameter);
		case StatusKind::Shield:
			return std::make_unique<ShieldStatus>(record.strength);
		case StatusKind::AttackBoost:
			return std::make_unique<AttackBoostStatus>(record.strength, record.parameter);
		case StatusKind::ItemPickup:
			return createItemPickup(record);
	}
	throw std::invalid_argument("Неизвестный вид статуса");
}

std::unique_ptr<Status> StatusFactory::createItemPickup(const StatusRecord& record) const{
	if(record.strength != 1 || record.parameter < 0 || record.parameter >= ItemFactory::KindCount){
		throw std::invalid_argument("Некорректный предмет в статусе получения предмета");
	}
	return std::make_unique<ItemPickupStatus>(itemFactory_.create(static_cast<ItemKind>(record.parameter)));
}
