/*
 * Display.cpp
 *
 *  Created on: 03-Dec-2025
 *      Author: nrajp
 */

#include "../includes/Display.h"
extern Stream *logger;

Display::Display() :
	    		 m_lcd(PIN_DISPLAY_RS, PIN_DISPLAY_EN, PIN_DISPLAY_D0, PIN_DISPLAY_D1, PIN_DISPLAY_D2, PIN_DISPLAY_D3),
				 m_currentDisplayEntry(0),
				 m_displayMode(AUTO_DISPLAY_MODE),
				 m_lastUpdateOn(0),
				 m_interval(50),
				 m_count(0){
	m_lcd.begin(16, 2);
	memset(m_pdisplayentried, NULL, sizeof(m_pdisplayentried));
}

Display::~Display() {
	// TODO Auto-generated destructor stub
}

short Display::add(DisplayableID id, unsigned long durationMS, IDisplayable *displayable)
{
	DisplayEntry *displayEntry = new DisplayEntry(durationMS, displayable);
	// find space and add
	if (m_pdisplayentried[id] == nullptr)
	{
		m_pdisplayentried[id] = displayEntry;
		m_count++;
		return id;
	}
	delete displayEntry;
	return -1;
}

void Display::process()
{
	//logger->println("Display::process()");
	if (m_displayMode == AUTO_DISPLAY_MODE){
		DisplayEntry *currDisplayEntry = m_pdisplayentried[m_currentDisplayEntry];
		if(currDisplayEntry != nullptr)
		{
			currDisplayEntry->startTimer();
			if(currDisplayEntry->isTimeLapsed())
			{
				currDisplayEntry->resetTimer();
				m_currentDisplayEntry++;
			}
		}
		else
		{
			m_currentDisplayEntry++;
		}

		if (m_currentDisplayEntry >= EOL_DISPLAYABLE_ID)
		{
			m_currentDisplayEntry = 0;
		}
	}
}

void Display::show(DisplayableID id)
{
	if (id < 0 || id >= EOL_DISPLAYABLE_ID)
	{
		return;
	}
	setMode(MANUAL_DISPLAY_MODE);
	m_currentDisplayEntry = id;
}

void Display::update()
{
	//logger->println("Display::update()");
	DisplayEntry *currDisplayEntry = m_pdisplayentried[m_currentDisplayEntry];

	if(currDisplayEntry != nullptr)
	{
		if(millis() - m_lastUpdateOn >= m_interval || m_lastUpdateOn == 0)
		{
			currDisplayEntry->display();
			m_lastUpdateOn = millis();
		}
	}
	else
	{
		m_lastUpdateOn = 0;
		m_lcd.clear();
	}
}

