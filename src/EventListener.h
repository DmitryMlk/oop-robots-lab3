#ifndef ROBOT_GAME_EVENT_LISTENER_H
#define ROBOT_GAME_EVENT_LISTENER_H

#include "GameEvent.h"

class EventListener{
public:
	virtual ~EventListener() = default;

	virtual void onEvent(const GameEvent& event) = 0;
};

#endif
