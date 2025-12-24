/*
 * CustomHttpClient.h
 *
 *  Created on: 21-Dec-2025
 *      Author: nrajp
 */

#ifndef SRC_CUSTOMHTTPCLIENT_H_
#define SRC_CUSTOMHTTPCLIENT_H_
#include <ESP8266WiFi.h>
#include <WiFiClientSecure.h>
#include <WiFiClient.h>

#define GET_PATH "/datastream/get/%s/"
#define SET_PATH "/datastream/set/?%s=%s"

#define V0 "V0"
#define V1 "V1"
#define V2 "V2"
#define V3 "V3"
#define V4 "V4"

class HttpResponse {
public:
	int statusCode;
	String contentType;
	int contentLength;
	String requestId;
	String body;

	HttpResponse(): statusCode(-1), contentType(""), contentLength(-1), requestId(""), body(-1)
	{}

	void print()
	{
		Serial.print("Status Code: ");
		Serial.println(statusCode);

		Serial.print("Content Type: ");
		Serial.println(contentType);

		Serial.print("Content Length: ");
		Serial.println(contentLength);

		Serial.print("body: ");
		Serial.println(body);
	}
};

class CustomHttpClient {
	bool m_bhttps;
	WiFiClient* m_pclient;
	WiFiClientSecure m_secureClient;
	WiFiClient m_plainClient;
	const char* m_phost;
	uint16_t m_port;
public:
	CustomHttpClient(const char* host, uint16_t port, bool isHttps = false);
	virtual ~CustomHttpClient();

	bool begin();
	bool get(const char* path);
	bool read(const char* pin, char* val);
	bool write(const char* pin, int val);
	bool write(const char* pin, const char* val);
	bool readResponse(HttpResponse& response);
	void close();
};

#endif /* SRC_CUSTOMHTTPCLIENT_H_ */
