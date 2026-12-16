#include "PlayerActions.h"

#include <stdexcept>
#include <string>

PlayerActions::PlayerActions(const GameReporter& reporter, const DifficultySettings& difficulty)
	: reporter_(reporter), difficulty_(difficulty){}

void PlayerActions::move(Level& level, Direction direction) const{
	MoveResult result = level.getMovementHandler().moveRobot(getPlayer(level), direction);
	reporter_.reportMoveFailure(result);
}

void PlayerActions::useAbility(Level& level, TurnState& turn, std::size_t index, const std::optional<Position>& target) const{
	Robot& player = getPlayer(level);
	if(index >= player.getAbilities().getCount()){
		reporter_.reportGameError("У игрока нет способности с номером " + std::to_string(index + 1));
		return;
	}
	if(!difficulty_.canUseAbility(turn.getAbilityUses())){
		reporter_.reportGameError("Модификатор сложности: за ход можно применить только одну способность один раз");
		return;
	}
	Ability& ability = player.getAbilities().get(index);
	if(ability.requiresTarget() && !target){
		reporter_.reportGameError("Для способности «" + ability.getName() + "» нужна цель x y");
		return;
	}
	AbilityResult result = level.getAbilityHandler().useAbility(player, ability, target);
	if(result == AbilityResult::Used){
		turn.registerAbilityUse();
	} else{
		reporter_.reportAbilityFailure(result);
	}
}

void PlayerActions::useItem(Level& level, std::size_t index) const{
	Robot& player = getPlayer(level);
	Inventory* inventory = player.getInventory();
	if(inventory == nullptr || index >= inventory->getItemCount()){
		reporter_.reportGameError("В инвентаре нет предмета с номером " + std::to_string(index + 1));
		return;
	}
	std::string itemName = inventory->getItem(index).getName();
	inventory->useItem(index, player);
	reporter_.reportGameInfo("Игрок использовал предмет «" + itemName + "»");
}

Robot& PlayerActions::getPlayer(const Level& level) const{
	Robot* player = level.findPlayer();
	if(player == nullptr){
		throw std::logic_error("На уровне нет робота игрока");
	}
	return *player;
}
