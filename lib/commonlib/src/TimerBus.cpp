/*
 * TimerBus.cpp
 *
 *  Created on: 01-Dec-2025
 *      Author: nrajp
 */
#include "Arduino.h"
#include "TimerBus.h"
extern Stream *logger;

TimerBus::TimerBus() : m_count(0){
	// TODO Auto-generated constructor stub
}

TimerBus::~TimerBus() {
	// TODO Auto-generated destructor stub
	for (auto i = 0; i<TIMER_BUS_SIZE; i++)
	{
		if(m_callbacks[i] != nullptr)
		{
			// m_callbacks[i]->callback;
			delete m_callbacks[i];
		}
	}
}

size_t TimerBus::Register(const TimeValueMS& callAfter, TimerCallBack callBack)
{
	CallbackEntry  *callbackEntry = new CallbackEntry ();
	callbackEntry->lastCallOn = 0.0;
	callbackEntry->callAfter = callAfter;
	callbackEntry->callback = callBack;
	callbackEntry->memberCallback = nullptr;

	// find empty space
	for (auto i = 0; i<TIMER_BUS_SIZE; i++)
	{
		if(m_callbacks[i] == nullptr)
		{
			m_callbacks[i] = callbackEntry;
			m_count++;
			return i;
		}
	}
	return -1;
}

void TimerBus::UnRegister(TimerCallBack callBack)
{
	// TODO: need to verify
	for (auto i = 0; i<TIMER_BUS_SIZE; i++)
	{
		if(m_callbacks[i] != nullptr)
		{
			if(m_callbacks[i]->callback == callBack)
			{
				delete m_callbacks[i];
				m_callbacks[i] = nullptr;
				break;
			}
		}
	}
}

void TimerBus::Process()
{
	static auto i = 0;
	if (m_callbacks[i] != nullptr)
	{
		auto currMS = millis();
		if((currMS - m_callbacks[i]->lastCallOn) >= m_callbacks[i]->callAfter ||
				(m_callbacks[i]->lastCallOn == 0))
		{
			if (m_callbacks[i]->memberCallback)
			{
				m_callbacks[i]->memberCallback->call(currMS);
			}
			if (m_callbacks[i]->callback)
			{
				m_callbacks[i]->callback(currMS);
			}
			m_callbacks[i]->lastCallOn = currMS;
		}
	}

	i++;
	if (i >= TIMER_BUS_SIZE)
	{
		i = 0;
	}
}

void TimerBus::ProcessLoop()
{
	for (auto i = 0; i<m_count; i++){
		if(i>TIMER_BUS_SIZE)
			break;
		if (m_callbacks[i] != nullptr)
		{
			auto currMS = millis();
			if((currMS - m_callbacks[i]->lastCallOn) >= m_callbacks[i]->callAfter ||
					(m_callbacks[i]->lastCallOn == 0))
			{
				if (m_callbacks[i]->memberCallback)
				{
					m_callbacks[i]->memberCallback->call(currMS);
				}
				if (m_callbacks[i]->callback)
				{
					m_callbacks[i]->callback(currMS);
				}
				m_callbacks[i]->lastCallOn = currMS;
			}
		}
	}
}

