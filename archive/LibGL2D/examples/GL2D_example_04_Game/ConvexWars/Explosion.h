/******************************************************************************
*******************************************************************************

	Space Impakto DS
	Relminator
	http://rel.phatcode.net


	Singleton Explosion class


*******************************************************************************
******************************************************************************/

#include <vector>

#include "libraries/include/gl2d.h"

#include "Util.h"
#include "Vector2D.h"
#include "Keyboard.h"
#include "GlobalManager.h"

#ifndef EXPLOSION_H
#define EXPLOSION_H


class Explode
{
public:
	friend class Explosion;

	enum TYPE   //DEATH ID
	{
		TINY = 0,
		MEDIUM,
		LARGE,
	};


	Explode()
	{
		Active = false;
		Speed = 400.0f;		// 100 pixels per second
		TimeActive = 1.0f;	// 1 second 
		Timer = 0.0f;		// 
		DeathID = TINY;
	}
	
	~Explode()
	{
		
	}
	
	void Init( Vector2D Pos, Vector2D Dir, Explode::TYPE ID )
	{
	
		Active = true;
		Speed = Util::Random(100.0f + ID * 100.f, 200.0f + ID * 100.f );		// 100 pixels per second
		Timer = 0.0f;		 
		
		Position = Pos;
		Direction = Dir;
		
		DeathID = ID;
		TimeActive = 0.3f + DeathID * 1;	 
		
		switch( DeathID )
		{
			case Explode::TINY:
				Red = 200;
				Green = 200;
				Blue = 0;
				Alpha = 255;
				break;
			case Explode::MEDIUM:
				Red = Util::Random(255);
				Green = Util::Random(255);
				Blue = Util::Random(255);
				Alpha = 255;
				break;
			case Explode::LARGE:
				Red = Util::Random(255);
				Green = Util::Random(255);
				Blue = Util::Random(255);
				Alpha = 255;
				break;
		}
			
	}
	
	void Update( float dt )
	{
		
		Position += (Direction * Speed) * dt ;
		
		Alpha -= 150 * dt;
		if( Alpha < 0 ) Alpha = 0;
		
		Timer += 1 * dt;
		
		if( Timer >= TimeActive )
		{
			Active = false;
		}
			
	}
	
	
private:
	
	bool	Active;
	float	Speed;
	float	TimeActive;
	float	Timer;
	int		Red;
	int		Green;
	int		Blue;
	float	Alpha; 
	
	Vector2D Position;
	Vector2D Direction;
	
	TYPE	DeathID;
	
};


//------------------------------------------------------------------------------
//	Explosion Container
//------------------------------------------------------------------------------

class Explosion 
{

	static Explosion* ms_instance;

public:
	
	static Explosion* Instance();
	static void Release();

	void Init();
	void Update( float dt );
	void Draw();
	void Spawn( Vector2D Pos, Vector2D Dir, Explode::TYPE ID );
	void KillEntities();
	
	virtual int NumExplosions() 
	{
		return numExplosions;
	}
private:
	Explosion();
	~Explosion();

	int numExplosions;
	
	std::vector<Explode>  Explosions;
};




#endif // EXPLOSION_H
