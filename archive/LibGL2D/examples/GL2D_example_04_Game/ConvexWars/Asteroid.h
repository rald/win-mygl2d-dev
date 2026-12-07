/******************************************************************************
*******************************************************************************

	CONVEX WARS
	
	Asteroid Class
	 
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

#ifndef ASTEROID_H
#define ASTEROID_H


class Asteroid 
{

public:
	friend class AsteroidFactory;
	
	

	Asteroid();
	~Asteroid();

	void Init( const Vector2D &Pos, const Vector2D &Target, 
			   float speed, int Col, 
			   int NumVerts, float radius,
			   float ScaleX = 1.0f, float ScaleY = 1.0f );
	void Update( Ship &Fighter, float dt );
	void Draw() const;
	
	inline void DecHp( int value )
	{
		Hp -= value;
	}
	
	inline Polygon2D &GetPoly()
	{
		return Body;
	}
	
	inline int GetHp() const
	{
		return Hp;
	}

	inline int GetRadius() const
	{
		return Radius;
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
	float	HitTimer; 				// Time in seconds the asteroid blinks when hit
	int		Color;					// Color of the asteroid
	int 	Radius;
	int 	Hp;						// life of the asteroid
	 	
	EN_DRAW_MODE DrawMode;

	Vector2D Position;
	Vector2D Direction;
	
	Polygon2D Body;
	
};


//------------------------------------------------------------------------------
//	Asteroid Factory
//------------------------------------------------------------------------------
class AsteroidFactory : public EntityFactory
{	

public:

	AsteroidFactory();
    ~AsteroidFactory();
	
	void Init();
    virtual void UpdateEntities( Ship &Fighter, float dt );
	virtual void DrawEntities();
	virtual void KillAllEntities();
	virtual void HandleCollisions( Ship &Fighter );
		
	void Spawn( const Vector2D &Pos, const Vector2D &Target, 
			    float speed, int Col, 
			    int NumVerts, float Radius,
			    float ScaleX = 1.0f, float ScaleY = 1.0f );
				
	virtual int NumEntities() 
	{
		return numEntities;
	}
	
private:
	int numEntities;
	
	std::vector<Asteroid> Asteroids;
	
	
};


#endif // ASTEROID_H

