#include "AbilityProgression.h"

#include <stdexcept>

std::vector<RankReward> AbilityProgression::getAvailableRewards(const Robot& robot, bool upgradesAllowed) const{
	std::vector<RankReward> rewards;
	for(AbilityKind kind : abilityFactory_.getAllKinds()){
		const Ability* ownedAbility = robot.getAbilities().find(kind);
		bool isUpgrade = ownedAbility != nullptr;
		if(isUpgrade && upgradesAllowed){
			rewards.push_back(RankReward{kind, true, ownedAbility->getName()});
		} else if(!isUpgrade){
			rewards.push_back(RankReward{kind, false, abilityFactory_.create(kind)->getName()});
		}
	}
	return rewards;
}

void AbilityProgression::applyReward(Robot& robot, const RankReward& reward) const{
	Ability* ability = robot.getAbilities().find(reward.ability);
	if(reward.isUpgrade){
		if(ability == nullptr){
			throw std::invalid_argument("Нельзя улучшить способность, которой нет");
		}
		ability->upgrade();
	} else{
		robot.getAbilities().add(abilityFactory_.create(reward.ability));
	}
}
