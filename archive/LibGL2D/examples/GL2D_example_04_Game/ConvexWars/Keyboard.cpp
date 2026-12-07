/******************************************************************************
*******************************************************************************

	CONVEX WARS
	
	KeyBoard Class
	 
	Relminator 2012
	Richard Eric M. Lope BSN RN

	http://rel.phatcode.net


*******************************************************************************
******************************************************************************/
#include "Keyboard.h"

Keyboard::Keyboard()
{
	for( int i = 0; i < (MAX_IDX + 1); i++ )
	{
		Button_KP[i] = false;
		Button_KC[i] = false;
	}
	
}

Keyboard::~Keyboard()
{
}

