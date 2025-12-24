/*
 * IDisplayable.h
 *
 *  Created on: 03-Dec-2025
 *      Author: nrajp
 */

#ifndef INCLUDES_IDISPLAYABLE_H_
#define INCLUDES_IDISPLAYABLE_H_

#include <LiquidCrystal.h>

class IDisplayable
{
protected:
	LiquidCrystal *m_plcd;
	bool m_isDisplaying;
//	unsigned long m_durationMS;
public:
	IDisplayable(LiquidCrystal *lcd) : m_plcd(lcd), /*m_durationMS(durationMS),*/ m_isDisplaying(false){}
	virtual void display()
	{
		m_plcd->clear();
		m_isDisplaying = true;
	}

	virtual void hide()
	{
		m_plcd->clear();
		m_isDisplaying = false;
	}

	bool isDisplaying()
	{
		return m_isDisplaying;
	}
	virtual ~IDisplayable(){};
};


#endif /* INCLUDES_IDISPLAYABLE_H_ */
