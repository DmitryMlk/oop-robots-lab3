#ifndef ROBOT_GAME_EVENT_BUS_H
#define ROBOT_GAME_EVENT_BUS_H

#include <vector>

#include "EventListener.h"
#include "GameEvent.h"

class EventBus{
public:
	void subscribe(EventListener& listener);
	void unsubscribe(const EventListener& listener);
	void publish(const GameEvent& event) const;

private:
	std::vector<EventListener*> listeners_;
};

#endif
