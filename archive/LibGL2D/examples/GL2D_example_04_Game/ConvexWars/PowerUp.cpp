/******************************************************************************
*******************************************************************************

	CONVEX WARS
	
	PowerUp Class
	 
	Relminator 2012
	Richard Eric M. Lope BSN RN

	http://rel.phatcode.net


*******************************************************************************
******************************************************************************/

#include "PowerUp.h"


#define MAX_POWERUPS 3

//------------------------------------------------------------------------------
//	PowerUp enemy
//------------------------------------------------------------------------------

PowerUp::PowerUp()
{
	Active = false;	
	
	Body.Create( 8, 20 );
	
	Position = Vector2D( -GlobalManager::Instance()->GetScreenWidth(), -GlobalManager::Instance()->GetScreenHeight() );	
	Body.Reset();
	Body.Translate( Position.x, Position.y );
	Body.Transform();
}

PowerUp::~PowerUp()
{
}

void PowerUp::Init( const Vector2D &Pos )
{
	
	Active = true;
	Speed = Util::Random( 100.0f, 200.0f );
	Angle = Util::Random( 2 * PI );
	Color = GL2D_RGBA( 255, 255, 0, 255 );
	Delta = 8.0f;
	Intensity = 1.0f;
	Direction = Vector2D( cos(Angle) * Speed, sin(Angle) * Speed );
	
	Position = Pos;
	
}

void PowerUp::Update( Ship &Fighter, float dt )
{
	
	Position += Direction * dt;
	
	if( Position.x < 0 ) Direction.x = -Direction.x;
	if( Position.x > GlobalManager::Instance()->GetScreenWidth() ) Direction.x = -Direction.x;
	if( Position.y < 0 ) Direction.y = -Direction.y;
	if( Position.y > GlobalManager::Instance()->GetScreenHeight() ) Direction.y = -Direction.y;
	
	Angle += Delta * dt;
	Intensity = (sin((Angle/10.0f))) * 20;
	Body.Reset();
	Body.Rotate( RAD2DEG(Angle) ); 
	Body.Translate( Position.x, Position.y );
	Body.Transform();
	
}

void PowerUp::Draw() const
{
	
	for( int i = 0; i < 3; i++ )
	{
		Body.Draw( 8 + (int)(i * Intensity), GL2D_RGBA( 255, 255, 0, 128 + (int)(Intensity*128) ) );
	}
		
}


void PowerUp::Destroy()
{
	Kill();	
}

void PowerUp::Kill()	
{
	Active = false;
	Position = Vector2D( -GlobalManager::Instance()->GetScreenWidth(), -GlobalManager::Instance()->GetScreenHeight() );	
	Body.Reset();
	Body.Translate( Position.x, Position.y );
	Body.Transform();
}	


//------------------------------------------------------------------------------
//	PowerUp Factory
//------------------------------------------------------------------------------

//--------------------------------------
//	Ctor and Dtor
//--------------------------------------
PowerUpFactory::PowerUpFactory()
{
}
	
PowerUpFactory::~PowerUpFactory()
{
	PowerUps.clear();		// clear the entities
}

//--------------------------------------
//	
//--------------------------------------
void PowerUpFactory::Init()
{
	PowerUps.reserve( MAX_POWERUPS );
	PowerUp foo;
	for( int i = 0; i < MAX_POWERUPS; i++ )
	{
		PowerUps.push_back(foo);
	}
	
}

//--------------------------------------
//	Virtual Functions
//--------------------------------------
void PowerUpFactory::UpdateEntities( Ship &Fighter, float dt )
{
	numEntities = 0;
	std::vector<PowerUp>::iterator iter;
	for( iter = PowerUps.begin(); iter != PowerUps.end(); ++iter )
	{
		if( iter->Active )
		{
			iter->Update( Fighter, dt );
			numEntities++;
		}
	}
	
}

//--------------------------------------
//	
//--------------------------------------
void PowerUpFactory::DrawEntities()
{
	
	std::vector<PowerUp>::iterator iter;
	for( iter = PowerUps.begin(); iter != PowerUps.end(); ++iter )
	{
		if( iter->Active )
		{
			iter->Draw();
		}
	}
	
}

//--------------------------------------
//	
//--------------------------------------
void PowerUpFactory::HandleCollisions( Ship &Fighter )
{
	std::vector<PowerUp>::iterator iter;
	for( iter = PowerUps.begin(); iter != PowerUps.end(); ++iter )
	{
		if( iter->Active )
		{
			// Ship to PowerUp collisions
			if( Fighter.HandleCollision( iter->GetPoly()) )
			{
				Fighter.LevelUp();
				Fighter.AddToScore( 1000 );
				iter->Destroy();
			}
		}	
	}
	
}

//--------------------------------------
//	
//--------------------------------------
void PowerUpFactory::KillAllEntities()
{
	std::vector<PowerUp>::iterator iter;
	for( iter = PowerUps.begin(); iter != PowerUps.end(); ++iter )
	{
		if( iter->Active )
		{
			iter->Kill();
		}
	}
	
}

//--------------------------------------
//	Non-Virtual Functions
//--------------------------------------
void PowerUpFactory::Spawn( const Vector2D &Position )
{
	
	std::vector<PowerUp>::iterator iter;
	for( iter = PowerUps.begin(); iter != PowerUps.end(); ++iter )
	{
		if( !iter->Active )		// insert a entity on a free slot
		{
			iter->Init( Position );
			break;
		}
	}
	
	
}

