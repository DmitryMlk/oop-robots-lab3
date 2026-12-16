#ifndef ROBOT_GAME_TURN_STATE_H
#define ROBOT_GAME_TURN_STATE_H

class TurnState{
public:
	TurnState();
	TurnState(int turnNumber, int abilityUses);

	int getTurnNumber() const;
	int getAbilityUses() const;

	void registerAbilityUse();
	void startNextTurn();

private:
	int turnNumber_;
	int abilityUses_;
};

#endif
