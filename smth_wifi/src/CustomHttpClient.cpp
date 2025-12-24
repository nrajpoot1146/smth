/*
 * CustomHttpClient.cpp
 *
 *  Created on: 21-Dec-2025
 *      Author: nrajp
 */

#include "CustomHttpClient.h"


#define TRACE_ENABLE false

CustomHttpClient::CustomHttpClient(const char* host, uint16_t port, bool isHttps):
m_phost(host),
m_port(port),
m_pclient(NULL),
m_bhttps(isHttps)
{
	if(m_bhttps)
	{
		m_pclient = &m_secureClient;
		m_secureClient.setInsecure();
	} else
	{
		m_pclient = &m_plainClient;
	}
}

CustomHttpClient::~CustomHttpClient()
{

}

bool CustomHttpClient::begin()
{
	if (m_pclient->connected())
	{
		return true;
	}

	Serial.println("Connecting to HTTPS server...");

	if (!m_pclient->connect(m_phost, m_port)) {
		Serial.println("HTTPS connection failed");
		return false;
	}

	Serial.println("HTTPS connected");
	return true;
}

bool CustomHttpClient::get(const char* path)
{
	if (!begin()) {
		return false;
	}

	char buffer[1024];
	sprintf(buffer,
			"GET %s HTTP/1.1\r\n"
			"Host: %s\r\n"
			"User-Agent: ESP8266\r\n"
			"Connection: keep-alive\r\n"
			"X-Request-ID: esp-1703144732\r\n"
			"\r\n", path, m_phost
			);
#if TRACE_ENABLE
	Serial.println("Request: ");
	Serial.println(buffer);
#endif
	m_pclient->print(buffer);

	return true;
}

bool CustomHttpClient::read(const char* pin, char* val)
{
	char path[256];
	sprintf(path, GET_PATH, pin);
	if(get(path))
	{
		HttpResponse response;
		if(readResponse(response) && response.statusCode == 200)
		{
			if (val != nullptr)
			{
				strcpy(val, response.body.c_str());
			}
			return true;
		}
	}

	return false;
}

bool CustomHttpClient::write(const char* pin, int val)
{
	char cval[10];
	itoa(val, cval, 10);
	return write(pin, cval);
}

bool CustomHttpClient::write(const char* pin, const char* val)
{
	char path[256];
	sprintf(path, SET_PATH, pin, val);
	if(get(path)){
		HttpResponse response;
		if(readResponse(response) && response.statusCode == 200)
		{
			return true;
		}
	}
	return false;
}

bool CustomHttpClient::readResponse(HttpResponse& response)
{
	//return true;
	String resLine = "";
	unsigned long starttime = millis();
	while(true && millis() - starttime <= 10000)
	{
		if (!m_pclient->available())
		{
			delay(1);
			continue;
		}

		char c = m_pclient->read();
//		Serial.print(c);
		if (c == '\n')
		{
			resLine.trim();
			resLine.toLowerCase();
#if TRACE_ENABLE
			Serial.println(resLine);  // fastest
#endif
			if(resLine.startsWith("http/"))
			{
				int firstSpace = resLine.indexOf(' ');
				int secondSpace = resLine.indexOf(' ', firstSpace + 1);
				response.statusCode = resLine.substring(firstSpace + 1, secondSpace).toInt();
			}
			else if(resLine.startsWith("content-type:"))
			{
				response.contentType = resLine.substring(13);
				response.contentType.trim();
			}
			else if(resLine.startsWith("content-length:"))
			{
				response.contentLength = resLine.substring(15).toInt();
			}
			else if (resLine.startsWith("transfer-encoding:")) {
				if (resLine.indexOf("chunked") > 0) {
//					response.chunked = true;
				}
			} else if (resLine.isEmpty())
			{
				if(response.contentLength <= 0)
				{
					return true;
				}
				uint8_t content[response.contentLength+1];
				size_t n = m_pclient->read(content, response.contentLength);
				content[n] = '\0';
				response.body = String((char*)content);
#if TRACE_ENABLE
				if (n < 0)
				{
					Serial.println("Client Disconnected.");
				} else
				{
					Serial.print("Read Bytes: ");
					Serial.println(n);
				}
				response.print();
#endif
				return true;
			}
			resLine = "";
		}
		//Serial.print(c);
		resLine += c;
	}
	return false;
}

