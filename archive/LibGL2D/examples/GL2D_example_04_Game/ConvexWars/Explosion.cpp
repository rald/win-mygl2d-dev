/******************************************************************************
*******************************************************************************

	Space Impakto DS
	Relminator
	http://rel.phatcode.net


	Singleton Explosion class


*******************************************************************************
******************************************************************************/

#include "Explosion.h"

Explosion* Explosion::ms_instance = 0;

//--------------------------------------
//	Ctor and Dtor
//--------------------------------------
Explosion::Explosion()
{
}

Explosion::~Explosion()
{
}

Explosion* Explosion::Instance()
{
	if(ms_instance == 0){
		ms_instance = new Explosion();
	}
	return ms_instance;
}

void Explosion::Release()
{
	if(ms_instance)
	{
		delete ms_instance;
	}
	ms_instance = 0;
}

//--------------------------------------
//	
//--------------------------------------
void Explosion::Init()
{
	
	Explosions.reserve( 256 );
	Explode foo;
	for( int i = 0; i < 256; i++ )
	{
		Explosions.push_back( foo );
	}
	

}

//--------------------------------------
//	
//--------------------------------------
void Explosion::Update( float dt )
{

	numExplosions = 0;
	std::vector<Explode>::iterator iter;
	for( iter = Explosions.begin(); iter != Explosions.end(); ++iter )
	{
		if( iter->Active )
		{
			iter->Update( dt );
			numExplosions++;
		}
	}
	
}

//--------------------------------------
//	
//--------------------------------------
void Explosion::Draw()  
{
	
	Vector2D d;
	
	std::vector<Explode>::iterator iter;
	for( iter = Explosions.begin(); iter != Explosions.end(); ++iter )
	{
		if( iter->Active )
		{
			int Color = GL2D_RGBA( iter->Red, iter->Green, iter->Blue, (int)iter->Alpha );
			switch( iter->DeathID )
			{
				case Explode::TINY:
					d = Vector2D( iter->Position + iter->Direction * 10 ); 
					glLine( iter->Position.x, iter->Position.y, d.x, d.y, Color );
					break;
				case Explode::MEDIUM:
					d = Vector2D( iter->Position + iter->Direction * 5); 
					glLineGlow( iter->Position.x, iter->Position.y, d.x, d.y, 32 , Color );
					break;
				case Explode::LARGE:
					d = Vector2D( iter->Position + iter->Direction * 5 ); 
					glLineGlow( iter->Position.x, iter->Position.y, d.x, d.y, 64 , Color );
					break;
			}
				
		}
	}
	
	
}

//--------------------------------------
//	
//--------------------------------------
void Explosion::Spawn( Vector2D Pos, Vector2D Dir, Explode::TYPE ID )
{
	
	
	std::vector<Explode>::iterator iter;
	for( iter = Explosions.begin(); iter != Explosions.end(); ++iter )
	{
		if( !iter->Active )		// insert an entity on a free slot
		{
			iter->Init( Pos , Dir, ID );
			break;
		
		}
	}
	
}



//--------------------------------------
//	
//--------------------------------------
void Explosion::KillEntities()
{
	std::vector<Explode>::iterator iter;
	for( iter = Explosions.begin(); iter != Explosions.end(); ++iter )
	{
		if( iter->Active )
			iter->Active = false;
	}
}


