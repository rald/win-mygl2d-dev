/******************************************************************************
*******************************************************************************

	CONVEX WARS
	
	Global Manager Class
	 
	Relminator 2012
	Richard Eric M. Lope BSN RN

	http://rel.phatcode.net


*******************************************************************************
******************************************************************************/

#include "GlobalManager.h"

GlobalManager* GlobalManager::ms_instance = 0;

GlobalManager::GlobalManager()
{
	ScreenWidth = 640;
	ScreenHeight = 480;
}

GlobalManager::~GlobalManager()
{
}

GlobalManager* GlobalManager::Instance()
{
	if(ms_instance == 0)
	{
		ms_instance = new GlobalManager();
	}
	return ms_instance;
}

void GlobalManager::Release()
{
	if(ms_instance)
	{
		delete ms_instance;
	}
	ms_instance = 0;
}


void GlobalManager::Init()
{
	
}

void GlobalManager::SetScreenDimensions( int width, int height )
{
	
	ScreenWidth = width;
	ScreenHeight = height;
}
	