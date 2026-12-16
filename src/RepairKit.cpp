#include "RepairKit.h"

#include "Robot.h"

ItemKind RepairKit::getKind() const{
	return ItemKind::RepairKit;
}

std::string RepairKit::getName() const{
	return "Ремкомплект (+здоровье)";
}

void RepairKit::use(Robot& user){
	user.restoreHealth(HealthAmount);
}

std::unique_ptr<Item> RepairKit::clone() const{
	return std::make_unique<RepairKit>(*this);
}
