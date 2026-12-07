/******************************************************************************
*******************************************************************************

	CONVEX WARS
	
	Asteroid Class
	 
	Relminator 2012
	Richard Eric M. Lope BSN RN

	http://rel.phatcode.net


*******************************************************************************
******************************************************************************/

#include "Asteroid.h"


#define MAX_ASTEROIDS 64
#define ASTEROID_MAX_HP 20

//------------------------------------------------------------------------------
//	Asteroid enemy
//------------------------------------------------------------------------------

Asteroid::Asteroid()
{
	Active = false;	
	Hp = ASTEROID_MAX_HP; 
	DrawMode = EN_NORMAL;
	HitTimer = 0;
	
	Body.Create( 4, 30, 0.7 );
	
	Position = Vector2D( -GlobalManager::Instance()->GetScreenWidth(), -GlobalManager::Instance()->GetScreenHeight() );	
	Body.Reset();
	Body.Translate( Position.x, Position.y );
	Body.Transform();
}

Asteroid::~Asteroid()
{
}

void Asteroid::Init( const Vector2D &Pos, const Vector2D &Target, 
					 float speed, int Col, 
					 int NumVerts, float radius, 
					 float ScaleX, float ScaleY )
{
	
	Active = true;
	Angle = UtilVector2D::AngleBetween( Pos, Target );
	Color = Col;
	Speed = speed;	
	Delta = Util::Random( -3.0f, 3.0f );
	Radius = radius;
	Hp = Radius/2; 
	
	Position = Pos;
	Direction = Vector2D( cos(Angle) * Speed, sin(Angle) * Speed );
	
	Body.Create( NumVerts, Radius, ScaleX, ScaleY );
	
}

void Asteroid::Update( Ship &Fighter, float dt )
{
	
	Position += Direction * dt;
	
	if( (Position.x < -100) || (Position.x > GlobalManager::Instance()->GetScreenWidth() + 200) ||
		(Position.y < -100) || (Position.y > GlobalManager::Instance()->GetScreenHeight() + 200) )
	{
		
		Kill();
		return;
	}
	
	Angle += Delta * dt;
		
	Body.Reset();
	Body.Rotate( RAD2DEG(Angle) ); 
	Body.Translate( Position.x, Position.y );
	Body.Transform();
	
	if( DrawMode == EN_WHITE )
	{
		HitTimer += 1.0f * dt;
		if( HitTimer > 0.01f )		// Blink for 0.01 of a second
		{
			DrawMode = EN_NORMAL;
			HitTimer = 0;
		}
	}
}

void Asteroid::Draw() const
{
	
	if( DrawMode == EN_WHITE )
	{
		for( int i = 0; i < 3; i++ )
		{
			Body.Draw( 20 - i, GL2D_RGBA( 255, 255, 255, 255 ) );
		}
	}	
	else
	{
		for( int i = 0; i < 2; i++ )
		{
			Body.Draw( 10 - i, Color );
		}
	}
		
}


void Asteroid::Destroy()
{
	Explode::TYPE Exp = Explode::MEDIUM;
	
	if( Radius > 40 ) Exp = Explode::LARGE;
	
	for( int i = 0; i < 10; i++ )
	{
		Vector2D D = Vector2D( Util::Random(-0.5f, 0.5f), Util::Random(-0.5f, 0.5f) );
		Explosion::Instance()->Spawn(Position, D, Exp ) ;	
	}
	Kill();	
}

void Asteroid::Kill()	
{
	Active = false;
	Position = Vector2D( -GlobalManager::Instance()->GetScreenWidth(), -GlobalManager::Instance()->GetScreenHeight() );	
	Body.Reset();
	Body.Translate( Position.x, Position.y );
	Body.Transform();
}	


//------------------------------------------------------------------------------
//	Asteroid Factory
//------------------------------------------------------------------------------

//--------------------------------------
//	Ctor and Dtor
//--------------------------------------
AsteroidFactory::AsteroidFactory()
{
}
	
AsteroidFactory::~AsteroidFactory()
{
	Asteroids.clear();		// clear the entities
}

//--------------------------------------
//	
//--------------------------------------
void AsteroidFactory::Init()
{
	Asteroids.reserve( MAX_ASTEROIDS );
	Asteroid foo;
	for( int i = 0; i < MAX_ASTEROIDS; i++ )
	{
		Asteroids.push_back(foo);
	}
	
}

//--------------------------------------
//	Virtual Functions
//--------------------------------------
void AsteroidFactory::UpdateEntities( Ship &Fighter, float dt )
{
	numEntities = 0;
	std::vector<Asteroid>::iterator iter;
	for( iter = Asteroids.begin(); iter != Asteroids.end(); ++iter )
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
void AsteroidFactory::DrawEntities()
{
	
	std::vector<Asteroid>::iterator iter;
	for( iter = Asteroids.begin(); iter != Asteroids.end(); ++iter )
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
void AsteroidFactory::HandleCollisions( Ship &Fighter )
{
	std::vector<Asteroid>::iterator iter;
	for( iter = Asteroids.begin(); iter != Asteroids.end(); ++iter )
	{
		if( iter->Active )
		{
			// Ship to Asteroid collisions
			if( Fighter.HandleCollision( iter->GetPoly()) )
			{
				if( !Fighter.IsInvincible() )
				{
					Fighter.Destroy();
				}
			}
			// Ship shots to Asteroid collisions
			int Collision = Fighter.HandleShotCollisions( iter->GetPoly() );
			if( Collision > 0 ) 
			{
				iter->DrawMode = EN_WHITE;
				iter->DecHp( Collision );    // Collision == ShotPower * NumberOfHits
				if( iter->GetHp() < 0 )
				{
					// Spawn New asteroid if asteroid is big enough
					int NumSpawns = iter->GetRadius() / 15;
					if( NumSpawns > 1 )
					{
						for( int i = 0; i < NumSpawns; i++ )
						{
					
							int NumVerts = 3 + Util::Random(7);
							float Radius = iter->GetRadius()/2;
							float ScaleX = 0.3f + Util::Random(1.0f);
							float Speed = 20 + Util::Random(80);
							int Color = GL2D_RGBA(Util::Random(255), Util::Random(255), Util::Random(255), 255 );
							
							float Angle = Util::Random(2.0f * PI );
							int Vr = 350;
							Vector2D Pos = iter->GetPosition();
							Vector2D Target = Vector2D( Pos.x + cos(Angle) * Vr,
														Pos.y + sin(Angle) * Vr );
				
							Spawn( Pos, Target,
								   Speed, Color,
								   NumVerts, Radius, ScaleX, 1.0f );
					
						}
					}
					
					// Increase score
					Fighter.AddToScore( iter->GetRadius() * 3 );
					// destroy original
					iter->Destroy();
				}
			}
		}
	}
	
}

//--------------------------------------
//	
//--------------------------------------
void AsteroidFactory::KillAllEntities()
{
	std::vector<Asteroid>::iterator iter;
	for( iter = Asteroids.begin(); iter != Asteroids.end(); ++iter )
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
void AsteroidFactory::Spawn( const Vector2D &Position, const Vector2D &Target, 
							 float speed, int Col, 
							 int NumVerts, float Radius,
							 float ScaleX, float ScaleY )
{
	
	std::vector<Asteroid>::iterator iter;
	for( iter = Asteroids.begin(); iter != Asteroids.end(); ++iter )
	{
		if( !iter->Active )		// insert a entity on a free slot
		{
			iter->Init( Position, Target, speed, Col,
						NumVerts, Radius, ScaleX, ScaleY );
			break;
		}
	}
	
	
}

