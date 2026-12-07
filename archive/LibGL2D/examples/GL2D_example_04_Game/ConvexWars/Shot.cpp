/******************************************************************************
*******************************************************************************

	CONVEX WARS
	
	Shot Class
	 
	Relminator 2012
	Richard Eric M. Lope BSN RN

	http://rel.phatcode.net


*******************************************************************************
******************************************************************************/

#include "Shot.h"

int Shot::ScreenWidth = 640;
int Shot::ScreenHeight = 480;

void Shot::SetScreenDimensions( const int width, const int height )
{
	ScreenWidth = width;
	ScreenHeight = height;
}
