/*
 * Display.h
 *
 *  Created on: 03-Dec-2025
 *      Author: nrajp
 */

#ifndef INCLUDES_DISPLAY_H_
#define INCLUDES_DISPLAY_H_
#include "Arduino.h"
#include "PINMap.h"
#include <LiquidCrystal.h>
#include "IDisplayable.h"

#define DISPLAY_ENTRIES 10

typedef enum {
	AUTO_DISPLAY_MODE,
	MANUAL_DISPLAY_MODE
} DisplayMode;

typedef enum{
	TEMPRATURE_DISPLAYABLE_ID,
//	HUMIDITY_DISPLAYABLE_ID,
	PMS_DISPLAYABLE_ID,
//	PM1_PM2_PM10_DISPLAYABLE_ID,
	EOL_DISPLAYABLE_ID
} DisplayableID;

class Display {
	class DisplayEntry
	{
		unsigned long m_durationMS;
		unsigned long m_startMS;
		IDisplayable *m_pdisplayable;
	public:
		DisplayEntry(unsigned long durationMS, IDisplayable *displayable): m_durationMS(durationMS), m_pdisplayable(displayable), m_startMS(0){}

		bool isTimeLapsed()
		{
			bool rtn = false;
			if(millis() - m_startMS >= m_durationMS)
			{
				rtn = true;
			}
			return rtn;
		}

		void startTimer()
		{
			if (m_startMS == 0)
			{
				m_startMS = millis();
			}
		}

		void resetTimer()
		{
			if (m_startMS != 0)
			{
				m_startMS = 0;
			}
		}

		void display()
		{
			m_pdisplayable->display();
		}
	};

	LiquidCrystal m_lcd;
	DisplayEntry* m_pdisplayentried[DisplayableID::EOL_DISPLAYABLE_ID];
	uint8_t m_currentDisplayEntry;
	DisplayMode m_displayMode;
	unsigned long m_lastUpdateOn;
	unsigned long m_interval;
	size_t m_count;
	Display();
public:
	static Display& Instance() {static Display instance; return instance;}

	LiquidCrystal *getLCDInstance(){return &m_lcd;}

	short add(DisplayableID id, unsigned long durationMS, IDisplayable *displayable);
	void process();
	void setMode(DisplayMode displayMode) {m_displayMode = displayMode;}
	void show(DisplayableID id);
	void update();
	void show(const String &msg){
		m_lcd.clear();
		m_lcd.setCursor(0, 0);
		m_lcd.print(msg);
	}
	virtual ~Display();
};

#endif /* INCLUDES_DISPLAY_H_ */
