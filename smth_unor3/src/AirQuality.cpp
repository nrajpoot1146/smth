/*
 * AirQuality.cpp
 *
 *  Created on: 12-Dec-2025
 *      Author: nrajp
 */

#include "../includes/AirQuality.h"

#define TRACE_ENABLE 0

extern Stream *com;

AirQuality::AirQuality() : IDisplayable(Display::Instance().getLCDInstance()), m_pmsSerial(PMS_RX, PMS_TX), m_pms(m_pmsSerial), m_smoothPM(0), m_bIsPMSSleep(false)
{
	m_pmsSerial.begin(9600);
	RegisterHandler();
}

// private members
void AirQuality::RegisterHandler()
{
	TimerBus::Instance().Register(0, this, &AirQuality::UpdatePMSData);

	EventBus::Instance().Register(EVENT_REQUEST_PMS_SLEEP, this, &AirQuality::OnRequestSleep);
	EventBus::Instance().Register(EVENT_REQUEST_PMS_WAKEUP, this, &AirQuality::OnRequestWakeUp);

	Display::Instance().add(PMS_DISPLAYABLE_ID, 3000, this);
}

float AirQuality::SmoothPM25()
{
	m_smoothPM = (m_alpha * m_pmsData.PM_AE_UG_2_5) + ((1 - m_alpha) * m_smoothPM);
	return m_smoothPM;
}

// public members
void AirQuality::ReadPMSReading()
{
	auto status = m_pms.read(m_pmsData);
	if(status == true)
	{
#if TRACE_ENABLE
		Serial.print("PMS: ");
		Serial.println(m_pmsData.PM_SP_UG_2_5);
#endif
	}
}

uint16_t AirQuality::GetAQI()
{
	const float bp_lo[] = {0, 31, 61, 91, 121, 251};
	const float bp_hi[] = {30, 60, 90, 120, 250, 500};
	const int   i_lo[]  = {0, 51, 101, 201, 301, 401};
	const int   i_hi[]  = {50, 100, 200, 300, 400, 500};

	auto pm25 = (int)SmoothPM25();

	for (int i = 0; i < 6; i++)
	{
		if (pm25 >= bp_lo[i] && pm25 <= bp_hi[i])
		{
			float ip = ((i_hi[i] - i_lo[i]) / (bp_hi[i] - bp_lo[i])) *
					   (pm25 - bp_lo[i]) + i_lo[i];

			return (int)(ip + 0.5f);
		}
	}

	return -1;
}

const char* AirQuality::GetAQIategory(uint16_t aqi)
{
	if (aqi <= 50) return "G";
	if (aqi <= 100) return "S";
	if (aqi <= 200) return "M";
	if (aqi <= 300) return "P";
	if (aqi <= 400) return "VP";
	return "Sev";
}

void AirQuality::UpdatePMSData(TimeValueMS)
{
	ReadPMSReading();
}

void AirQuality::OnRequestSleep(const EventArgs&)
{
	m_bIsPMSSleep = true;
	m_pms.sleep();
	com->print(0);
}

void AirQuality::OnRequestWakeUp(const EventArgs&)
{
	m_bIsPMSSleep = false;
	m_pms.wakeUp();
	com->print(0);
}

void AirQuality::display()
{
	IDisplayable::display();

	m_plcd->setCursor(0, 0);
	m_plcd->print("P1: ");
	m_plcd->print(m_pmsData.PM_AE_UG_1_0);

	m_plcd->setCursor(8, 0);
	m_plcd->print("P10: ");
	m_plcd->print(m_pmsData.PM_AE_UG_10_0);

	m_plcd->setCursor(0, 1);
	m_plcd->print("PM2.5: ");
	m_plcd->print(m_pmsData.PM_AE_UG_2_5);
	m_plcd->print(" ug/m3");
}

AirQuality::~AirQuality() {
	delete m_plcd;
}

