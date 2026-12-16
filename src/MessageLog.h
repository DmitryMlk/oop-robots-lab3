#ifndef ROBOT_GAME_MESSAGE_LOG_H
#define ROBOT_GAME_MESSAGE_LOG_H

#include <vector>

#include "EventListener.h"
#include "GameEvent.h"

class MessageLog : public EventListener{
public:
	void onEvent(const GameEvent& event) override;
	std::vector<GameEvent> takeMessages();

private:
	std::vector<GameEvent> messages_;
};

#endif
