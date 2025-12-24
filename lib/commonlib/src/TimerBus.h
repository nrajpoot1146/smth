/*
 * TimerBus.h
 *
 *  Created on: 01-Dec-2025
 *      Author: nrajp
 */
#include "Arduino.h"

#ifndef INCLUDES_TIMERBUS_H_
#define INCLUDES_TIMERBUS_H_

#define _DEBUG

#define TIMER_BUS_SIZE 5

typedef unsigned long TimeValueMS;
typedef void(*TimerCallBack)(TimeValueMS currentTIme);

class TimerBus {

	class IMemberCallbackBase {
	public:
		virtual void call(TimeValueMS) = 0;
		virtual ~IMemberCallbackBase(){}
	};

	template <typename T>
	class MemberCallbackk : public IMemberCallbackBase {
	public:
		T* instance;
		void (T::*method)(TimeValueMS);
		MemberCallbackk(T* obj, void (T::*m)(TimeValueMS)) : instance(obj), method(m) {}
		void call(TimeValueMS timeMS) override { (instance->*method)(timeMS); }
	};

	typedef struct
	{
		TimeValueMS lastCallOn;
		TimeValueMS callAfter;
		TimerCallBack callback;
		IMemberCallbackBase* memberCallback;
	} CallbackEntry ;

	CallbackEntry * m_callbacks[TIMER_BUS_SIZE] = {nullptr};
	size_t m_count;
	TimerBus();
public:
	virtual ~TimerBus();
	static TimerBus& Instance(){ static TimerBus instance; return instance;}
	size_t Register(const TimeValueMS& callAfter, TimerCallBack);

	template<typename T>
	void Register(const TimeValueMS& callAfter, T* instance, void(T::*callback)(TimeValueMS))
	{
		CallbackEntry  *callbackEntry = new CallbackEntry ();
		callbackEntry->lastCallOn = 0.0;
		callbackEntry->callAfter = callAfter;
		callbackEntry->callback = nullptr;

		callbackEntry->memberCallback = new MemberCallbackk<T>(instance, callback);

		// find empty space
		for (auto i = 0; i<TIMER_BUS_SIZE; i++)
		{
			if(m_callbacks[i] == nullptr)
			{
				m_callbacks[i] = callbackEntry;
				m_count++;
				break;
			}
		}
	}

	virtual void UnRegister(TimerCallBack);
	void Process();
	void ProcessLoop();
};

#endif /* INCLUDES_TIMERBUS_H_ */
