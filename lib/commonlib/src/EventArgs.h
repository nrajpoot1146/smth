/*
 * EventArgs.h
 *
 *  Created on: 18-Apr-2025
 *      Author: nrajp
 */

#ifndef SRC_EVENTARGS_H_
#define SRC_EVENTARGS_H_

#include "Enum.h"

class EventArgs
{
	EventType type;
public:
	EventType Type() const {return type;}
	EventArgs(const EventType);
	virtual ~EventArgs();
};

#endif /* SRC_EVENTARGS_H_ */
