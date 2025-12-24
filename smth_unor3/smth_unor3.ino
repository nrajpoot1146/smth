#include "Arduino.h"
#include "includes/AirQuality.h"

#include <PMS.h>
#include <NeoSWSerial.h>
#include <ArduinoJson.h>
#include <dht11.h>
//The setup function is called once at startup of the sketch

#define SerialCom
#define TRACE_ENABLE 0

 //RX, TX
//NeoSWSerial comSerial(6, 7);

Stream *com = NULL;
Stream *logger = NULL;
StaticJsonDocument<200> doc;
String cmd;

DHT11 dht11(PIN_DHT11);
AirQuality air;

int humidity = 0;
int temperature = 0;

bool Read(String&);

void UpdateTempAndHumidity(TimeValueMS ms)
{
	dht11.readTemperatureHumidity(temperature, humidity);
}

class Temperature : public IDisplayable
{
public:
	Temperature():IDisplayable(Display::Instance().getLCDInstance()){}
	void display() override
	{
		IDisplayable::display();
		m_plcd->setCursor(0, 0);
		m_plcd->print("T: ");
		m_plcd->print(temperature);
		m_plcd->print("C");

		m_plcd->setCursor(7, 0);
		m_plcd->print("H: ");
		m_plcd->print(humidity);
		m_plcd->print("%");

		m_plcd->setCursor(0, 1);
		m_plcd->print("AQI: ");
		auto aqi = air.GetAQI();
		m_plcd->print(aqi);
		m_plcd->setCursor(9, 1);
		m_plcd->print(air.GetAQIategory(aqi));
	}
};

void setup()
{
	Display::Instance().show("Initializing....");
	logger = &Serial;
#ifdef SerialCom
	Serial.begin(9600);
	com = &Serial;
#else
	Serial.begin(9600);
//	comSerial.begin(9600);
//	com = &comSerial;
#endif
	analogWrite(PIN_DISPLAY_V0, 125);
	dht11.setDelay(0);

	TimerBus::Instance().Register(1000, &UpdateTempAndHumidity);
	TimerBus::Instance().Register(1000, [](TimeValueMS){
		if(!air.IsSleep())
			{
				char msg[50];
				sprintf(msg, "{\"t\":%d,\"h\":%d,\"aqi\":%d};", temperature, humidity, air.GetAQI());
				com->println(msg);
				com->flush();
			}
	});


//	Display::Instance().add(HUMIDITY_DISPLAYABLE_ID, 2000, new Humidity());
	Display::Instance().add(TEMPRATURE_DISPLAYABLE_ID, 3000, new Temperature());

	EventBus::Instance().Register(EVENT_SHOW_TEMP_ONLY, [](const EventArgs& eventArgs){
		Display::Instance().show(TEMPRATURE_DISPLAYABLE_ID);
		com->print(0);
	});

	EventBus::Instance().Register(EVENT_SHOW_PM_2_5, [](const EventArgs& eventArgs){
		Display::Instance().show(PMS_DISPLAYABLE_ID);
		com->print(0);
	});

	EventBus::Instance().Register(EVENT_SET_DISPLAY_AUTO_MODE, [](const EventArgs& eventArgs){
		Display::Instance().setMode(AUTO_DISPLAY_MODE);
		com->print(0);
	});

	Display::Instance().show("Initialized.");
}

// The loop function is called in an endless loop
void loop()
{
	TimerBus::Instance().Process();
	Display::Instance().process();
	Display::Instance().update();

	if(Read(cmd)){
#if TRACE_ENABLE
		logger->println("command received: ");
		logger->println(cmd.c_str());
#endif
		DeserializationError error = deserializeJson(doc, cmd.c_str());
		cmd="";
		if (error) {
#if TRACE_ENABLE
			logger->print(F("deserializeJson() failed: "));
			logger->println(error.f_str());
#endif
		}
		else
		{
			int type = doc["cmd"];
			EventArgs eventArgs((EventType)type);
			EventBus::Instance().Raise((EventType)type, eventArgs);
		}
		doc.clear();
	}
}

bool Read(String& cmd){
//	comSerial.listen();
	if(com->available()){
		while(com->available() > 0){
			char c = com->read();
			if (c == '\n')
			{
				return true;
			}
			cmd += c;
		}
	}
	return false;
}
