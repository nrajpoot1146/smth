/*
 * EventBus.h
 *
 *  Created on: 18-Apr-2025
 *      Author: nrajp
 */

#ifndef SRC_EVENTBUS_H_
#define SRC_EVENTBUS_H_

#include "Enum.h"
#include "EventArgs.h"
#include "Arduino.h"

typedef void(*CallBack)(const EventArgs&);

class EventBus
{

	class IMemberCallbackBase {
	public:
		virtual void call(const EventArgs&) = 0;
		virtual ~IMemberCallbackBase(){}
	};

	template <typename T>
	class MemberCallback : public IMemberCallbackBase {
	public:
		T* instance;
		void (T::*method)(const EventArgs&);
		MemberCallback(T* obj, void (T::*m)(const EventArgs&)) : instance(obj), method(m) {}
		void call(const EventArgs& eventArgs) override { (instance->*method)(eventArgs); }
	};

	typedef struct
	{
		CallBack callback;
		IMemberCallbackBase* memberCallback;
	} EventBusCallbackEntry ;

	//std::map<unsigned int, std::vector<std::function<void(const EventArgs&)>>*> subscribers;
	EventBusCallbackEntry* m_callbacks[EventType::EVENT_EOL] = {nullptr};
	size_t m_count;
	EventBus();
public:
	static EventBus& Instance(){ static EventBus instance; return instance;}
	void Register(const EventType &eventType, CallBack);
//	void UnRegister(const unsigned int &eventType, std::function<void(const EventArgs&)>);
	template<typename T>
	void Register(const EventType& event, T* instance, void(T::*callback)(const EventArgs&))
	{
		EventBusCallbackEntry  *callbackEntry = new EventBusCallbackEntry ();
		callbackEntry->callback = nullptr;

		callbackEntry->memberCallback = new MemberCallback<T>(instance, callback);

		if(m_callbacks[event] == nullptr)
		{
			m_callbacks[event] = callbackEntry;
			m_count++;
		}
	}
	void Raise(const EventType &eventType, const EventArgs& eventArgs);
	virtual ~EventBus();
};

#endif /* SRC_EVENTBUS_H_ */
