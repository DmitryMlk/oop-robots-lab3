#include "EventBus.h"

#include <algorithm>

void EventBus::subscribe(EventListener& listener){
	if(std::find(listeners_.begin(), listeners_.end(), &listener) == listeners_.end()){
		listeners_.push_back(&listener);
	}
}

void EventBus::unsubscribe(const EventListener& listener){
	listeners_.erase(std::remove(listeners_.begin(), listeners_.end(), &listener), listeners_.end());
}

void EventBus::publish(const GameEvent& event) const{
	for(EventListener* listener : listeners_){
		listener->onEvent(event);
	}
}
