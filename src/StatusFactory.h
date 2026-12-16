#ifndef ROBOT_GAME_STATUS_FACTORY_H
#define ROBOT_GAME_STATUS_FACTORY_H

#include <memory>

#include "ItemFactory.h"
#include "Status.h"
#include "StatusRecord.h"

class StatusFactory{
public:
	std::unique_ptr<Status> create(const StatusRecord& record) const;

private:
	std::unique_ptr<Status> createItemPickup(const StatusRecord& record) const;

	ItemFactory itemFactory_;
};

#endif
