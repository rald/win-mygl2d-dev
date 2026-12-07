/******************************************************************************
*******************************************************************************

	CONVEX WARS
	
	PowerUp Class
	 
	Relminator 2012
	Richard Eric M. Lope BSN RN

	http://rel.phatcode.net


*******************************************************************************
******************************************************************************/

#include "libraries/include/gl2d.h"

#include "Util.h"
#include "Vector2D.h"
#include "GlobalManager.h"


#include "Polygon2D.h"
#include "Ship.h"
#include "EntityFactory.h"

#ifndef POWERUP_H
#define POWERUP_H


class PowerUp 
{

public:
	friend class PowerUpFactory;
	
	

	PowerUp();
	~PowerUp();

	void Init( const Vector2D &Pos );
	void Update( Ship &Fighter, float dt );
	void Draw() const;
	
	inline Polygon2D &GetPoly()
	{
		return Body;
	}
	
	inline Vector2D &GetPosition()
	{
		return Position;
	}

private:

	void Destroy();
	void Kill();	
	
	bool    Active;
	float	Speed;					// Speed of movement
	float	Angle;					// Current angle of rotation
	float	Delta;					// Speed of rotation
	float   TimeActive;				// Time in seconds the asteroid is in play 
	int		Color;					// Color of the Powerup
	int 	Radius;
	float	Intensity;				// intensity of line		
	
	Vector2D Position;
	Vector2D Direction;
	
	Polygon2D Body;
	
};


//------------------------------------------------------------------------------
//	PowerUp Factory
//------------------------------------------------------------------------------
class PowerUpFactory : public EntityFactory
{	

public:

	PowerUpFactory();
    ~PowerUpFactory();
	
	void Init();
    virtual void UpdateEntities( Ship &Fighter, float dt );
	virtual void DrawEntities();
	virtual void KillAllEntities();
	virtual void HandleCollisions( Ship &Fighter );
	
	
	void Spawn( const Vector2D &Pos );
				
	virtual int NumEntities() 
	{
		return numEntities;
	}
	
private:
	int numEntities;
	
	std::vector<PowerUp> PowerUps;
	
	
};


#endif // POWERUP_H

