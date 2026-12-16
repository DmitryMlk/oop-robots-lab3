#include "EnergyCell.h"

#include "Robot.h"

ItemKind EnergyCell::getKind() const{
	return ItemKind::EnergyCell;
}

std::string EnergyCell::getName() const{
	return "Энергоячейка (+энергия)";
}

void EnergyCell::use(Robot& user){
	user.restoreEnergy(EnergyAmount);
}

std::unique_ptr<Item> EnergyCell::clone() const{
	return std::make_unique<EnergyCell>(*this);
}
