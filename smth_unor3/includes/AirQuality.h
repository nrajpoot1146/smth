/*
 * AirQuality.h
 *
 *  Created on: 12-Dec-2025
 *      Author: nrajp
 */
#include "Arduino.h"
#include "PINMap.h"
#include "TimerBus.h"
#include "EventBus.h"
#include "Display.h"

#include <PMS.h>
#include <NeoSWSerial.h>

#ifndef INCLUDES_AIRQUALITY_H_
#define INCLUDES_AIRQUALITY_H_


class AirQuality : public IDisplayable{
	const float m_alpha = 0.2;

	NeoSWSerial m_pmsSerial;
	PMS m_pms;
	PMS::DATA m_pmsData;
	float m_smoothPM;
	bool m_bIsPMSSleep;

	void RegisterHandler();

	// --------- SMOOTHING (10-sample moving avg) ---------
	float SmoothPM25();
public:
	AirQuality();
	void ReadPMSReading();
	uint16_t GetAQI();
	// --------- AQI CATEGORY ---------
	const char* GetAQIategory(uint16_t aqi);
	bool IsSleep() {return m_bIsPMSSleep;}

	// Timer Event Handlers
	void UpdatePMSData(TimeValueMS ms);

	// Event Handlers
	void OnRequestSleep(const EventArgs& args);
	void OnRequestWakeUp(const EventArgs& args);

	void display() override;

	virtual ~AirQuality();
};

#endif /* INCLUDES_AIRQUALITY_H_ */
