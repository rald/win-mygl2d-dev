/******************************************************************************
*******************************************************************************

	CONVEX WARS
	
	Entity Factory Virtual Class
	 
	Relminator 2012
	Richard Eric M. Lope BSN RN

	http://rel.phatcode.net


*******************************************************************************
******************************************************************************/

#include "Ship.h"

#ifndef ENTITYFACTORY_H
#define ENTITYFACTORY_H

enum EN_DRAW_MODE
{
	EN_NORMAL = 0,
	EN_COLOR,
	EN_WHITE
};



class EntityFactory 
{

public:

	virtual void UpdateEntities( Ship &Fighter, float dt ) = 0;
	virtual void DrawEntities() = 0;
	virtual void KillAllEntities() = 0;
	virtual void HandleCollisions( Ship &Fighter ) = 0;
	virtual int NumEntities() = 0;
	
private:

	//static int ScreenWidth;
	//static int ScreenHeight;
	
};



#endif // ENTITYCONTAINER_H
