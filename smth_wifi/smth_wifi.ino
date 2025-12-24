#include <Arduino.h>
#include <ESP8266WiFi.h>
#include <WiFiClientSecure.h>
#include <TimerBus.h>
#include <ArduinoJson.h>
#include "src/CustomHttpClient.h"

const char* ssid = "*2.4";
const char* password = "1404pent1404";

#define IS_SERVER_LOCALHOST false

#if IS_SERVER_LOCALHOST
const char* host = "192.168.1.12";
const uint16_t port = 8000;
CustomHttpClient httpClient(host, port);
#else
const char* host = "blkcaphaxio.wasmer.app";
const uint16_t port = 443;
CustomHttpClient httpClient(host, port, true);
#endif

Stream *com = &Serial;//new SoftwareSerial(D1, D2);
StaticJsonDocument<200> doc;

#define READ(PIN)
#define TRACE_ENABLE false

void connectWiFi() {
  Serial.print("Connecting to WiFi");
  WiFi.begin(ssid, password);

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("\nWiFi connected");
  Serial.println(WiFi.localIP());
}

String cmd;
bool Read(){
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

void setup() {
  Serial.begin(9600);
  delay(100);
  httpClient.begin();

  connectWiFi();
  //connectHTTPS();
}

void loop() {
	if (WiFi.status() != WL_CONNECTED) {
		connectWiFi();
	}
	//  Serial.println("\nSending HTTPS GET (persistent)...");
	char buffer[256];
	if(httpClient.read(V2, buffer))
	{
		StaticJsonDocument<200> resdoc;
		DeserializationError error = deserializeJson(resdoc, buffer);
		if (!error)
		{
			if((bool)resdoc["isUpdated"] == true)
			{
				int state = atoi(String(resdoc["value"]).c_str());

				if(state == 0)
				{
					com->println("{\"cmd\":0}");
				}
				else
				{
					com->println("{\"cmd\":1}");
				}
			}
		}
	}
	TimerBus::Instance().Process();

  if(Read())
  {
#if TRACE_ENABLE
    Serial.print("Data Recieved : ");
    Serial.println(cmd);
#endif
    DeserializationError error = deserializeJson(doc, cmd.c_str());
		cmd="";
		if (error) {
#if TRACE_ENABLE
			Serial.print(F("deserializeJson() failed: "));
			Serial.println(error.f_str());
#endif
		}
    else
    {
		httpClient.write(V0, (int)doc["t"]);
		httpClient.write(V1, (int)doc["h"]);
		httpClient.write(V3, (int)doc["aqi"]);
    }
    doc.clear();
  }
}
