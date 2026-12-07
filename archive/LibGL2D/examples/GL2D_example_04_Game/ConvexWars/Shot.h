/******************************************************************************
*******************************************************************************

	CONVEX WARS
	
	Shot Class
	 
	Relminator 2012
	Richard Eric M. Lope BSN RN

	http://rel.phatcode.net


*******************************************************************************
******************************************************************************/

#include <vector>

#include "Util.h"
#include "Vector2D.h"
#include "Matrix2D.h"
#include "Polygon2D.h"

#ifndef SHOT_H
#define SHOT_H

#define SHOT_SPEED ( 500.0f )

class Shot 
{

public:

	Shot()
	{
		Active = false;
		Length = 20;
		Vector2D v[3];
		
		v[0] = Vector2D( 0, 0 );
		v[1] = Vector2D( 1, 1 );
		v[2] = Vector2D( 2, 2 );
		
		Body.Create( 3, v );
		
	}
	
	~Shot()
	{
	}
	
	void SetScreenDimensions( const int width, const int height );
	
	inline void Init( const Vector2D &Pos, int Degrees, int Col, Vector2D SpeedUp = Vector2D(0,0) )
	{
		Active = true;
		Angle = DEG2RAD( Degrees );
		Color = Col;
		Power = 1;
		
		Position = Pos;
		Direction = Vector2D( cos(Angle) * SHOT_SPEED, sin(Angle) * SHOT_SPEED ) + SpeedUp;
		
		Heading = Direction;
		Heading.Normalize();
		
		Vector2D v[3];
		
		v[0] = Vector2D( 0, 0 );
		v[1] = Vector2D( Heading * Length );
		v[2] = Vector2D( Heading * Length );
		
		Body.Reload( 3, v );
		
	}

	inline void Update( float dt)
	{
		
		Position += Direction * dt;
		
		if( ( Position.x  < ( -60 ) ) || ( Position.x  > (ScreenWidth + 60) ) ||
			( Position.y  < ( -60 ) ) || ( Position.y  > (ScreenHeight + 60) ) )
		{
			Kill();
		}
		
		Body.Reset();
		Body.Translate( Position.x, Position.y );
		Body.Transform();
		
	}
	
	inline bool Collide( const Polygon2D &Poly )
	{
		
		return Body.Collide( Poly );
		
	}
	
	inline void Draw() const
	{
		Body.Draw( 16, Color );
	}
	
	inline bool IsActive() const
	{
		return Active;
	}
	
	inline void Kill()
	{
		Active = false;
		Position = Vector2D( -3600, -3600 );
		Body.Reset();
		Body.Translate( Position.x, Position.y );
		Body.Transform();
	}
	
	inline Vector2D GetPosition() const
	{
		return Position;
	}
	
	inline Vector2D GetDirection() const
	{
		return Direction;
	}
	
	inline Vector2D GetHeading() const
	{
		return Heading;
	}
	
	inline int GetColor() const 
	{
		return Color;
	}
	
	inline int GetPower() const
	{
		return Power;
	}
private:

	static int 	ScreenWidth;
	static int 	ScreenHeight;
	bool 		Active;
	float 		Angle;
	float 		Length;
	int 		Color;
	int			Power;
	
	Vector2D 	Position;
	Vector2D 	Direction;
	Vector2D	Heading;
	
	Polygon2D 	Body;
	
};


#endif // SHOT_H
