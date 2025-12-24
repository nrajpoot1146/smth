/*
 * EventBus.cpp
 *
 *  Created on: 18-Apr-2025
 *      Author: nrajp
 */

#include "EventBus.h"
#include "Arduino.h"
EventBus::EventBus() : m_count(0){
	// TODO Auto-generated constructor stub

}

void EventBus::Register(const EventType &eventType, CallBack method)
{
	if(m_callbacks[eventType] == nullptr)
	{
		EventBusCallbackEntry  *callbackEntry = new EventBusCallbackEntry ();
		callbackEntry->callback = method;

		callbackEntry->memberCallback = nullptr;
		m_callbacks[eventType] = callbackEntry;
		m_count++;
	}
}

//void EventBus::UnRegister(const EventType &eventType, Callback method)
//{
//	auto it = this->subscribers.find(eventType);
//	if (it == this->subscribers.end()){
//		return;
//	}

//	auto vit = std::find(it->second->begin(), it->second->end(), method);
//
//	if (vit == it->second->end())
//	{
//		return;
//	}
//	it->second->erase(vit);
//
//	if(it->second->size() == 0)
//	{
//		delete it->second;
//		this->subscribers.erase(eventType);
//	}
//}

void EventBus::Raise(const EventType &eventType, const EventArgs& eventArgs)
{
#ifdef DEBUG
	Serial.println(TOSTR(EventBus::Raise));
#endif
	if (m_callbacks[eventType] != nullptr)
	{
		if(m_callbacks[eventType]->callback != nullptr)
		{
			m_callbacks[eventType]->callback(eventArgs);
		}

		if(m_callbacks[eventType]->memberCallback != nullptr)
		{
			m_callbacks[eventType]->memberCallback->call(eventArgs);
		}
	}
//	auto it = this->subscribers.find(eventType);
//
//	if(it == this->subscribers.end())
//	{
//		return;
//	}
//
//	for(auto vit = it->second->begin(); vit != it->second->end(); vit++)
//	{
//		(*vit)(eventArgs);
//	}
}

EventBus::~EventBus() {
	// TODO Auto-generated destructor stub
}

