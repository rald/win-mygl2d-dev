/******************************************************************************
*******************************************************************************

	CONVEX WARS
	
	Ship Class
	 
	Relminator 2012
	Richard Eric M. Lope BSN RN

	http://rel.phatcode.net


*******************************************************************************
******************************************************************************/

#include "Ship.h"

int Ship::ScreenWidth = 640;
int Ship::ScreenHeight = 480;
	
static const float FRICTION = 0.0046f;
static const float ACCEL = 1.52f;

Ship::Ship()
{
	
	Active = false;
	Invincible = true;
	InvincibleTimer = 0.0f;
	
	Score = 0;
	Level = 0;
	Lives = 2;
	
	const float size = 7;
	Vector2D Verts[3];

	// Set up vertices of MainBody
	Verts[0] = Vector2D(  size * 3,     0 * 2   );
	Verts[1] = Vector2D( -size * 2,  size * 1.5 );
	Verts[2] = Vector2D( -size * 2, -size * 1.5 );
	BodyMain.Create( 3, Verts );
	
	// Set up vertices of LeftBody
	Verts[0] = Vector2D(  size * 1,     0 - size * 1.5 );
	Verts[1] = Vector2D( -size * 2, -size - size * 2   );
	Verts[2] = Vector2D( -size * 4,  size - size * 2   );
	BodyLeft.Create( 3, Verts );
	
	// Set up vertices of RightBody
	Verts[0] = Vector2D(  size * 1,     0 + size * 1.5 );
	Verts[1] = Vector2D( -size * 2,  size + size * 2   );
	Verts[2] = Vector2D( -size * 4, -size + size * 2   );
	BodyRight.Create( 3, Verts );
	
	// Shield
	Shield.Create( 16, 40 );
	
	// Collision Poly
	Verts[0] = Vector2D(  size * 1.5,     0 * 2   );
	Verts[1] = Vector2D( -size * 1.5,  size * 1.0 );
	Verts[2] = Vector2D( -size * 1.5, -size * 1.0 );
	BodyCollision.Create( 3, Verts );
	
	Shots.reserve( MAX_SHOTS );
	Shot s;
	s.SetScreenDimensions( ScreenWidth, ScreenHeight );
	
	for( int i = 0; i < MAX_SHOTS; i++ )
	{
		Shots.push_back(s);
	}
	
	
}

Ship::~Ship()
{
	Shots.clear();
}

void Ship::SetScreenDimensions( const int width, const int height )
{
	ScreenWidth = width;
	ScreenHeight = height;
}
	
void Ship::Initialize()
{
	
	Active = true;
	Invincible = true;
	InvincibleTimer = 0.0f;
	
	Position = Vector2D( 320, 240 );
	Direction = Vector2D( 0, -1 );
	Angle = 270;
	Speed = 0;    
	SideSpeed = 0;
	
	ShotSpawnDelay = 0;
	MaxSpawnDelay = 1/10.0f;  // 10 shots per second
	
	Score = 0;
	Level = 0;
	Lives = 2;
	
}

void Ship::ReSpawn()
{
	
	Active = true;
	Invincible = true;
	InvincibleTimer = 0.0f;
	
	Position = Vector2D( 320, 240 );
	Direction = Vector2D( 0, -1 );
	Angle = 270;
	Speed = 0;    
	SideSpeed = 0;
	
	ShotSpawnDelay = 0;
	MaxSpawnDelay = 1/10.0f;  // 10 shots per second
	
	Level = 0;
	
}

void Ship::Update( const Vector2D &MousePos, const Keyboard &Keys, float timer, float dt )
{
	
	float Heading = Speed * dt;
	float SideHeading = SideSpeed * dt;
	
	// Get vector perpendicular to direction
	Vector2D Side  = Vector2D( cos(DEG2RAD(Angle)), sin(DEG2RAD(Angle)) );
	
	Side = Side.GetNormal();
	Side.Normalize();
	
	if( Keys.IsHeld( 'W' ) || Keys.IsHeld( GLFW_KEY_UP ) ) Speed += ACCEL;
	if( Keys.IsHeld( 'S' ) || Keys.IsHeld( GLFW_KEY_DOWN ) ) Speed -= ACCEL;
	if( Keys.IsHeld( 'A' ) || Keys.IsHeld( GLFW_KEY_LEFT ) ) SideSpeed += ACCEL;
	if( Keys.IsHeld( 'D' ) || Keys.IsHeld( GLFW_KEY_RIGHT ) ) SideSpeed -= ACCEL;
	
	//Apply friction
    Speed -= Speed * FRICTION;
	SideSpeed -= SideSpeed * FRICTION;
	
	
	// Limit the ship not to go over the mouse position 
	if( UtilVector2D::Distance( Position, MousePos ) < 60 )
	{
		Direction = Vector2D( cos(DEG2RAD(Angle)) * Heading, sin(DEG2RAD(Angle)) * Heading );
		SideDirection =  Side * SideHeading;
	}
	else
	{
		float a = UtilVector2D::AngleBetween(Position, MousePos);
		Angle = RAD2DEG( a );
		Direction = Vector2D( cos(a) * Heading, sin(a) * Heading );
		SideDirection =  Side * SideHeading;
	}
	
	
	Position += Direction + SideDirection; 
	
	Position.x = Util::Clamp( Position.x, 0.0, (float)ScreenWidth );
	Position.y = Util::Clamp( Position.y, 0.0, (float)ScreenHeight );
	
	// Transform ship polygon
	Reset();
	Rotate( Angle );
	Translate( Position.x, Position.y );
	Transform();
	

	// Autofire!!!
	ShotSpawnDelay -= 1 * dt;
	if( ShotSpawnDelay < 0 )
	{
		ShotSpawnDelay = MaxSpawnDelay;
		// Center
		SpawnShot( Position + Vector2D( Side.GetNormal() ) * -20, Angle, GL2D_RGBA( 0, 255, 0, 255 ) );
		if( Level > 0 )
		{
			// Left
			SpawnShot( Position + Vector2D( Side ) * -20, Angle - (10 * sin(timer * 4)), GL2D_RGBA( 255, 128, 0, 255 ) );
			// Right
			SpawnShot( Position + Vector2D( Side ) *  20, Angle + (10 * sin(timer * 4)), GL2D_RGBA( 255, 128, 0, 255 ) );
		}		
		if( Level > 1 )
		{
			// Center Left
			SpawnShot( Position + Vector2D( Side ) * -10, Angle + (10 * sin(timer * 4)), GL2D_RGBA( 0, 255, 255, 255 ) );
			// Ceneter Right
			SpawnShot( Position + Vector2D( Side ) *  10, Angle - (10 * sin(timer * 4)), GL2D_RGBA( 0, 255, 255, 255 ) );
		}
	}
	
	
	if( Invincible )
	{
		InvincibleTimer += 1 * dt;
		if( InvincibleTimer > 5.0f )
		{
			Invincible = false;
			InvincibleTimer = 0;
		}
		Shield.Reset();
		Shield.Scale( (5.0f - InvincibleTimer)/5.0f, (5.0f - InvincibleTimer)/5.0f );
		Shield.Rotate( RAD2DEG(InvincibleTimer * 8) );
		Shield.Translate( Position.x, Position.y );
		Shield.Transform();
	}
	
}

void Ship::Update( const Keyboard &Keys, float timer, float dt )
{
	
	float Heading = Speed * dt;
	float SideHeading = SideSpeed * dt;
	
	// Get vector perpendicular to direction
	Vector2D Side  = Vector2D( cos(DEG2RAD(Angle)), sin(DEG2RAD(Angle)) );
	
	Side = Side.GetNormal();
	Side.Normalize();
	
	if( Keys.IsHeld( 'W' ) || Keys.IsHeld( GLFW_KEY_UP ) ) Speed += ACCEL;
	if( Keys.IsHeld( 'S' ) || Keys.IsHeld( GLFW_KEY_DOWN ) ) Speed -= ACCEL;
	if( Keys.IsHeld( 'A' ) || Keys.IsHeld( GLFW_KEY_LEFT ) ) Angle -= 180 * dt;
	if( Keys.IsHeld( 'D' ) || Keys.IsHeld( GLFW_KEY_RIGHT ) ) Angle += 180 * dt;
	
	//Apply friction
    Speed -= Speed * FRICTION;
	
	Direction = Vector2D( cos(DEG2RAD(Angle)) * Heading, sin(DEG2RAD(Angle)) * Heading );
	
	
	Position += Direction; 
	
	Position.x = Util::Clamp( Position.x, 0.0, (float)ScreenWidth );
	Position.y = Util::Clamp( Position.y, 0.0, (float)ScreenHeight );
	
	// Transform ship polygon
	Reset();
	Rotate( Angle );
	Translate( Position.x, Position.y );
	Transform();
	

	// Autofire!!!
	ShotSpawnDelay -= 1 * dt;
	if( ShotSpawnDelay < 0 )
	{
		ShotSpawnDelay = MaxSpawnDelay;
		// Center
		SpawnShot( Position + Vector2D( Side.GetNormal() ) * -20, Angle, GL2D_RGBA( 0, 255, 0, 255 ) );
		if( Level > 0 )
		{
			// Left
			SpawnShot( Position + Vector2D( Side ) * -20, Angle - (10 * sin(timer * 4)), GL2D_RGBA( 255, 128, 0, 255 ) );
			// Right
			SpawnShot( Position + Vector2D( Side ) *  20, Angle + (10 * sin(timer * 4)), GL2D_RGBA( 255, 128, 0, 255 ) );
		}		
		if( Level > 1 )
		{
			// Center Left
			SpawnShot( Position + Vector2D( Side ) * -10, Angle + (10 * sin(timer * 4)), GL2D_RGBA( 0, 255, 255, 255 ) );
			// Ceneter Right
			SpawnShot( Position + Vector2D( Side ) *  10, Angle - (10 * sin(timer * 4)), GL2D_RGBA( 0, 255, 255, 255 ) );
		}
	}
	
	
	if( Invincible )
	{
		InvincibleTimer += 1 * dt;
		if( InvincibleTimer > 5.0f )
		{
			Invincible = false;
			InvincibleTimer = 0;
		}
		Shield.Reset();
		Shield.Scale( (5.0f - InvincibleTimer)/5.0f, (5.0f - InvincibleTimer)/5.0f );
		Shield.Rotate( RAD2DEG(InvincibleTimer * 8) );
		Shield.Translate( Position.x, Position.y );
		Shield.Transform();
	}
	
}

void Ship::Translate( float x, float y )
{
	BodyMain.Translate( x, y );
	BodyLeft.Translate( x, y );
	BodyRight.Translate( x, y );
	BodyCollision.Translate( x, y );
}


void Ship::Rotate( int Degrees )
{
	BodyMain.Rotate( Degrees );
	BodyLeft.Rotate( Degrees );
	BodyRight.Rotate( Degrees );
	BodyCollision.Rotate( Degrees );
}

void Ship::Scale( float x, float y )
{
	BodyMain.Scale( x, y );
	BodyLeft.Scale( x, y );
	BodyRight.Scale( x, y );
	BodyCollision.Scale( x, y );
}

void Ship::Transform()
{
	BodyMain.Transform();
	BodyLeft.Transform();
	BodyRight.Transform();
	BodyCollision.Transform();
}

void Ship::Reset()
{
	BodyMain.Reset();
	BodyLeft.Reset();
	BodyRight.Reset();
	BodyCollision.Reset();
}

void Ship::Draw( float Intensity ) const
{
	const int LineWidth = 10;
	for( int i = 0; i < 5; i++ )
	{
		int Alpha = (i / (float)5.0f) * 128;
		BodyMain.Draw( LineWidth - ( i * Intensity ), GL2D_RGBA( 255, 64, 64, 128 + Alpha ) );
		BodyLeft.Draw( LineWidth - ( i * Intensity ), GL2D_RGBA( 200, 128, 0, 128 + Alpha ) );
		BodyRight.Draw( LineWidth - ( i * Intensity ), GL2D_RGBA( 200, 128, 0, 128 + Alpha ) );
		BodyCollision.Draw( 6 + ( i * Intensity ), GL2D_RGBA( 64, 128, 255, 128 + Alpha ) );
	}
	
	DrawShots();
	if( Invincible )
	{
		for( int i = 0; i < 5; i++ )
		{
			int Alpha = (i / (float)5.0f) * 128;
			Shield.Draw( LineWidth - ( i * Intensity ), GL2D_RGBA( 128, 255, 64, 128 + Alpha ) );
		}	
	}
	
	
}

void Ship::SpawnShot( const Vector2D Position, int Angle, int Col, Vector2D SpeedUp )
{
	
	for( int i = 0; i < MAX_SHOTS; i++)
	{
		if( !Shots[i].IsActive() )
		{
			Shots[i].Init( Position, Angle, Col ); 
			break;
		}
	}
	
}

void Ship::UpdateShots( float dt )
{
	
	for( int i = 0; i < MAX_SHOTS; i++)
	{
		if( Shots[i].IsActive() )
		{
			Shots[i].Update( dt );
		}
	}
	
	
}

void Ship::DrawShots() const
{
	
	for( int i = 0; i < MAX_SHOTS; i++)
	{
		if( Shots[i].IsActive() )
		{
			Shots[i].Draw();
		}
	}
	

}

bool Ship::HandleCollision( Polygon2D &Poly )
{
	if( BodyCollision.Collide( Poly ) )
	{
		return true;
	}

	return false;
}


int Ship::HandleShotCollisions( Polygon2D &Poly )
{
	int Collisions = 0;
	for( int i = 0; i < MAX_SHOTS; i++)
	{
		if( Shots[i].IsActive() )
		{
			if( Shots[i].Collide( Poly ) )
			{
				Vector2D D = Vector2D( Util::Random(-0.5f, 0.5f), Util::Random(-0.5f, 0.5f) );
				Explosion::Instance()->Spawn(Shots[i].GetPosition() + Shots[i].GetHeading() * 20, D, Explode::TINY );
				Shots[i].Kill();
				Collisions += Shots[i].GetPower();
			}
		}
	}
	
	return Collisions;
}


void Ship::Destroy()
{
	Explode::TYPE Exp = Explode::LARGE;
	
	for( int i = 0; i < 30; i++ )
	{
		Vector2D D = Vector2D( Util::Random(-0.5f, 0.5f), Util::Random(-0.5f, 0.5f) );
		Explosion::Instance()->Spawn(Position, D, Exp ) ;	
	}
	Kill();
}

void Ship::Kill()
{
	Active = false;
	Position = Vector2D( -GlobalManager::Instance()->GetScreenWidth(), -GlobalManager::Instance()->GetScreenHeight() );	
	Reset();
	Translate( Position.x, Position.y );
	Transform();
	
	Lives--;
	
}	
