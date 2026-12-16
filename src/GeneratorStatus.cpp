#include "GeneratorStatus.h"

#include "ItemFactory.h"

GeneratorStatus::GeneratorStatus() : randomEngine_(std::random_device{}()){}

std::unique_ptr<Status> GeneratorStatus::createRandomStatus(){
	std::uniform_int_distribution<std::size_t> kindDistribution(0, RandomStatusKinds.size() - 1);
	return createStatus(RandomStatusKinds[kindDistribution(randomEngine_)]);
}

std::unique_ptr<Status> GeneratorStatus::createStatus(StatusKind kind){
	return statusFactory_.create(createDefaultRecord(kind));
}

int GeneratorStatus::rollCellStatusCount(int singleStatusChancePercent, int doubleStatusChancePercent){
	int roll = rollPercent();
	if(roll < doubleStatusChancePercent){
		return 2;
	}
	if(roll < doubleStatusChancePercent + singleStatusChancePercent){
		return 1;
	}
	return 0;
}

StatusRecord GeneratorStatus::createDefaultRecord(StatusKind kind){
	switch(kind){
		case StatusKind::Slow:
			return StatusRecord{kind, SlowTurns, 0};
		case StatusKind::Overload:
			return StatusRecord{kind, 1, 0};
		case StatusKind::Burning:
			return StatusRecord{kind, BurningTurns, BurningDamage};
		case StatusKind::Shield:
			return StatusRecord{kind, ShieldCapacity, 0};
		case StatusKind::AttackBoost:
			return StatusRecord{kind, AttackBoostTurns, AttackBoostBonus};
		case StatusKind::ItemPickup:
			break;
	}
	std::uniform_int_distribution<int> itemDistribution(0, ItemFactory::KindCount - 1);
	return StatusRecord{StatusKind::ItemPickup, 1, itemDistribution(randomEngine_)};
}

int GeneratorStatus::rollPercent(){
	std::uniform_int_distribution<int> percentDistribution(0, 99);
	return percentDistribution(randomEngine_);
}
