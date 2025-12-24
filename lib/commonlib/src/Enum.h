/*
 * Enum.h
 *
 *  Created on: 18-Apr-2025
 *      Author: nrajp
 */

#ifndef INCLUDES_ENUM_H_
#define INCLUDES_ENUM_H_

//#define DEBUG

#define TOSTR(cls) #cls


typedef enum{
	EVENT_REQUEST_PMS_SLEEP,
	EVENT_REQUEST_PMS_WAKEUP,
	EVENT_SHOW_TEMP_ONLY,
	EVENT_SHOW_HUMIDITY_ONLY,
	EVENT_SHOW_PM_2_5,
	EVENT_SET_DISPLAY_AUTO_MODE,
	EVENT_EOL
}EventType;


#endif /* INCLUDES_ENUM_H_ */
