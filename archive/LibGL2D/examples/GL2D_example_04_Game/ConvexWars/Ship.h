/******************************************************************************
*******************************************************************************

	CONVEX WARS
	
	Ship Class
	 
	Relminator 2012
	Richard Eric M. Lope BSN RN

	http://rel.phatcode.net


*******************************************************************************
******************************************************************************/
#include <cmath>
#include <GL/gl.h>

#include "Util.h"
#include "Vector2D.h"
#include "Matrix2D.h"
#include "Keyboard.h"
#include "Polygon2D.h"
#include "Shot.h"
#include "Explosion.h"


#ifndef SHIP_H
#define SHIP_H

#define MAX_SHOTS 128


class Ship 
{

public:
	Ship();
	~Ship();
	
	void SetScreenDimensions( const int width, const int height );
	
	inline void AddToScore( int value )
	{
		Score += value;
	}
	
	inline void LevelUp()
	{
		Level++;
	}
	
	inline bool IsActive() const
	{
		return Active;
	}
	
	inline bool IsInvincible() const
	{
		return Invincible;
	}
	
	inline Vector2D GetPosition() const 
	{
		return Position;
	}
	
	inline Vector2D GetDirection() const 
	{
		return Direction;
	}
	
	inline int GetAngle() const 
	{
		return Angle;
	}
	
	inline int GetScore() const
	{
		return Score;
	}
	
	inline int GetLives() const
	{
		return Lives;
	}
	
	void Initialize();
	void ReSpawn();
	void Update( const Vector2D &MousePos, const Keyboard &Keys, float timer, float dt );
	void Update( const Keyboard &Keys, float timer, float dt );
	void Draw( float Intensity  = 1.0f ) const;
	void SpawnShot( const Vector2D Position, int Angle, int Col, Vector2D SpeedUp = Vector2D(0,0) );
	void UpdateShots( float dt );
	void DrawShots() const;
	bool HandleCollision( Polygon2D &Poly );
	int HandleShotCollisions( Polygon2D &Poly );
	void Destroy();
	void Kill();
	
private:
	
	void Translate( float x, float y );
	void Rotate( int Degrees );
	void Scale( float x, float y );
	void Transform();
	void Reset();
	
	bool		Active;
	bool		Invincible;
	float		InvincibleTimer;
	int 		Score;
	int 		Level;
	int			Lives;
	
	Vector2D 	Position;
	Vector2D 	Direction;
	Vector2D 	SideDirection;
	float 		Angle;
	float 		Speed;
	float 		SideSpeed;
	
	Polygon2D 	BodyMain;
	Polygon2D 	BodyLeft;
	Polygon2D 	BodyRight;
	
	Polygon2D 	Shield;
	Polygon2D 	BodyCollision;
	
	float 		ShotSpawnDelay;
	float		MaxSpawnDelay;
	
	std::vector<Shot> Shots;
	
	static int ScreenWidth;
	static int ScreenHeight;
	
};

#endif // SHIP_H
