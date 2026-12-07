/******************************************************************************
*******************************************************************************

	CONVEX WARS
	
	Easy GL2D Example 04 

 
	Relminator 2012
	Richard Eric M. Lope BSN RN

	http://rel.phatcode.net

	Purpose: To show how how to make a simple game with Easy GL2D
		No external files needed to make a game such as this.
		
	Code by Relminator

*******************************************************************************
******************************************************************************/

#include <cstdio>
#include <cstdlib>
#include <ctime>
#include <cmath>

#include <GL/gl.h>
#include <GL/glext.h>
#include "libraries/include/GL/glfw.h"
#include "libraries/include/gl2d.h"

#include "Util.h"
#include "Vector2D.h"
#include "Keyboard.h"
#include "GlobalManager.h"
#include "Explosion.h"


#include "Polygon2D.h"
#include "Ship.h"

#include "EntityFactory.h"
#include "Asteroid.h"
#include "Powerup.h"


#define SCREEN_WIDTH 640
#define SCREEN_HEIGHT 480

int MainMenu( Keyboard &keys, int &controlmode );
void PrintStuff( float dt, const int active );
void CenterText( int row, const char *text, int color  );
 
int main( int argc, char *argv[] )
{
	
	srand(clock());
	
	AsteroidFactory Asteroids;
	PowerUpFactory PowerUps;
	
	Keyboard Keys;
	Polygon2D MouseTarget;
	
	char Text[255];
	
	GlobalManager::Instance()->Init();
	GlobalManager::Instance()->SetScreenDimensions( SCREEN_WIDTH, SCREEN_HEIGHT );
	Explosion::Instance()->Init();
	
	Asteroids.Init();
	PowerUps.Init();
	
	
	Ship Fighter;
	Fighter.Initialize();
	Fighter.SetScreenDimensions( GlobalManager::Instance()->GetScreenWidth(), GlobalManager::Instance()->GetScreenHeight() );
	
	glScreen2DEx( GlobalManager::Instance()->GetScreenWidth(), GlobalManager::Instance()->GetScreenHeight(), GLFW_WINDOW, 32, 8 );
	glfwSwapInterval( 1 );
	
	
	MouseTarget.Create( 14, 20 );
	
	int frame = 0;
	bool finished = false;
	bool GameOver = false;
	int GameLevel = 1;
	bool GameLeveledUp = false;
	int ControlMode = 1;
	
	
	float GeoSpawnDelay = 0;
	float MaxGeoSpawnDelay = 3.0;
	
	bool SpawnedPowerUp = false;
	float ShipSpawnTimer = 0;
	int  ShipSpawnCounter = 0;
	
	float FPS;
	float timer = glfwGetTime();
	float oldtime = timer;
	int timecounter = 0;
	float dt = Util::GetDeltaTime( FPS, timer );
	
	MainMenu( Keys, ControlMode );
	
	
	while( !finished )
	{

		frame++;
		timer = glfwGetTime();
		dt = Util::GetDeltaTime( FPS, timer );
		
		int MouseX, MouseY;
		glfwGetMousePos( &MouseX, &MouseY ); 
		
		// Count time in seconds
		float timediff = timer - oldtime;
		if( timediff >=  1.0f )
		{
			timecounter++;
			oldtime = timer;
			
		}
		
		// Set Gamelevel
		switch( timecounter )
		{
			case 20:
				GameLevel = 2;
				MaxGeoSpawnDelay = 2.5;
				GameLeveledUp = true;
				break;
			case 40:
				GameLevel = 3;
				MaxGeoSpawnDelay = 1.75;
				GameLeveledUp = true;
				break;
			case 60:
				GameLevel = 4;
				MaxGeoSpawnDelay = 1.0;
				GameLeveledUp = true;
				break;
			default:
				GameLeveledUp = false;
		}
		
		// Spawn powerup every 8 seconds
		if( (timecounter & 7) == 0 )
		{
			if( !SpawnedPowerUp ) PowerUps.Spawn( UtilVector2D::Random( 100, 100, 540, 380 ) );
			SpawnedPowerUp = true;
		}
		else
		{
			SpawnedPowerUp = false;
		}
		
		// Spawn GeoStigmas
		GeoSpawnDelay -= 1 * dt;
		if( GeoSpawnDelay <= 0 )
		{
			GeoSpawnDelay = MaxGeoSpawnDelay;
		
			int NumVerts = 3 + Util::Random(7);
			float Radius = 10 + Util::Random(40);
			float ScaleX = 0.3f + Util::Random(2.0f);
			float Speed = 20 + Util::Random(80);
			int Color = GL2D_RGBA(Util::Random(255), Util::Random(255), Util::Random(255), 255 );
			
			float Angle = Util::Random(2.0f * PI );
			int Vr = 350;
			Vector2D Pos = Vector2D( GlobalManager::Instance()->GetScreenWidth()/2.0f + cos(Angle) * Vr,
									 GlobalManager::Instance()->GetScreenHeight()/2.0f + sin(Angle) * Vr );
			
			Vector2D Target = UtilVector2D::Random( 50, 50, 590, 430 );
			
			Asteroids.Spawn( Pos, Target,
							 Speed, Color,
							 NumVerts, Radius, ScaleX, 1.0f );
		
		}
		
		Vector2D Mouse = Vector2D( MouseX, MouseY );
		
		MouseTarget.Reset();
		MouseTarget.Rotate( timer*2000 );
		MouseTarget.Translate( Mouse.x, Mouse.y );
		MouseTarget.Transform();
		
		
		if( Fighter.IsActive() )
		{
			switch( ControlMode )
			{
				case 0:
					Fighter.Update( Mouse, Keys, timer, dt );
					break;
				case 1:	
					Fighter.Update( Keys, timer, dt );
			}
		}
		else
		{
			ShipSpawnTimer += 1 * dt;
			if( ShipSpawnTimer > 1.0f )
			{
				ShipSpawnTimer = 0;
				ShipSpawnCounter++;
				if( ShipSpawnCounter == 3 )
				{
					ShipSpawnCounter = 0;
					ShipSpawnTimer = 0;
					if( Fighter.GetLives() >= 0 ) 
					{
						Fighter.ReSpawn();
					}
					else
					{
						GameOver = true;
					}
				}
			}
		}
		
		// Handle input
		if( GameOver )
		{
			if( Keys.IsPressed( GLFW_KEY_ENTER ) )
			{
				Fighter.Initialize();
				GameOver = false;
			}
		
		}
		// Update all
		Fighter.UpdateShots( dt );
		
		Asteroids.UpdateEntities( Fighter, dt );
		PowerUps.UpdateEntities( Fighter, dt );
		
		Explosion::Instance()->Update( dt );
		
		// Handle collisions
		Asteroids.HandleCollisions( Fighter );
		PowerUps.HandleCollisions( Fighter );
		
		// cls
		glClearScreen();
		
		
		// Return to 2D mode
		glBegin2D( SCREEN_WIDTH, SCREEN_HEIGHT );
		
			glBlendMode( GL2D_SOLID );
			glColor4f( 1.0, 1.0, 1.0, 1.0 );
			
			glBlendMode( GL2D_GLOW );

			// Draw all
			Asteroids.DrawEntities();
			PowerUps.DrawEntities();
			
			Fighter.Draw( fabs(sin( timer * 4 )) * 5 );
			
			glBlendMode( GL2D_BLENDED );
			Explosion::Instance()->Draw();
		
			if( ControlMode == 0 )
			{
				float intensity = fabs(sin( timer * 6 )) * 7;
				MouseTarget.Draw( 15 + intensity, GL2D_RGBA(0, 255, 255, 255) );
				glLineGlow( Mouse.x, Mouse.y - 15, Mouse.x, Mouse.y + 15, 12, GL2D_RGBA( 255, 0, 0, 255 ) );
				glLineGlow( Mouse.x - 15, Mouse.y, Mouse.x + 15, Mouse.y, 12, GL2D_RGBA( 255, 0, 0, 255 ) );
			}
			sprintf(Text,"%i", (int)FPS );
			glPrint( 600, 0, Text, GL2D_RGBA(255, 255, 255, 255) );
			
			sprintf(Text,"Score: %i", Fighter.GetScore() );
			glPrint( 0, 0, Text, GL2D_RGBA(0, 255, 255, 255) );
			
			int Lives = Fighter.GetLives();
			if( Lives < 0 ) Lives = 0;
			sprintf(Text,"Ships: %i", Lives );
			glPrint( 0, 20, Text, GL2D_RGBA(64, 128, 255, 255) );
						
			if( GameOver )
			{
				if( timecounter & 1 )
				{
					glPrint( 230, 200, "G-A-M-E   O-V-E-R", GL2D_RGBA(255, 0, 0, 255) );
				}
				else
				{	
					glPrint( 210, 180, "PRESS ENTER TO CONTINUE", GL2D_RGBA(0, 255, 0, 255) );
					glPrint( 210, 220, "  PRESS ESC TO QUIT", GL2D_RGBA(0, 0, 255, 255) );
					
				}
			}
		glEnd2D();

		
		glfwSwapBuffers();

		
		// glfwSleep( 1/70.0f );   // Limit to about 60 fps
		
		// exit if ESC was pressed or window was closed
		finished = glfwGetKey( GLFW_KEY_ESC )| !glfwGetWindowParam( GLFW_OPENED );
	}

	
	glfwTerminate();

	// Release Singletons
	GlobalManager::Instance()->Release();
	Explosion::Instance()->Release();
	
	return 0;
}


int MainMenu( Keyboard &keys, int &controlmode )
{
	bool PlayGame = true;
	
	float FPS;
	float timer = glfwGetTime();
	float oldtime = timer;
	int timecounter = 0;
	float dt = Util::GetDeltaTime( FPS, timer );
	
	int Active = 0;
	
	bool finished = false;
	
	while( !finished )
	{
		
		timer = glfwGetTime();
		dt = Util::GetDeltaTime( FPS, timer );
	
		if( keys.IsPressed( GLFW_KEY_DOWN ) )
		{
			Active = ( Active + 1 ) & 1;
		}
		
		if( keys.IsPressed( GLFW_KEY_UP ) )
		{
			Active = ( Active - 1 ) & 1;
		}
		
		if( keys.IsPressed( GLFW_KEY_ENTER ) )
		{
			finished = true;
			PlayGame = true;
		}
		
		if( keys.IsPressed( GLFW_KEY_ESC ) )
		{
			finished = true;
			PlayGame = false;
		}
		
		if( !glfwGetWindowParam( GLFW_OPENED ) )
		{
			finished = true;
			PlayGame = false;
		}
		
		// cls
		glClearScreen();
		
		
		// Return to 2D mode
		glBegin2D( SCREEN_WIDTH, SCREEN_HEIGHT );
			glBlendMode( GL2D_SOLID );
			glColor4ub( 255, 255, 255, 255 );
			
			PrintStuff( dt, Active );
		
		glEnd2D();

		
		glfwSwapBuffers();
		
	}	
	
	controlmode = Active;
	return PlayGame;
}

void PrintStuff( float dt, const int active )
{
	
	int row[2] = { 230, 260 };
	
	
	CenterText( row[active], "<>             <>", GL2D_RGBA( 0, 255, 0, 255 ) );
	
	CenterText( 20, "Relminator Presents", GL2D_RGBA( 255, 0, 0, 255 ) );
	
	CenterText( 110, "C O N V E X  W A R S", GL2D_RGBA( 255, 255, 255, 255 ) );
	
	CenterText( 200, "CONTROL TYPE", GL2D_RGBA( 255, 0, 255, 255 ) );
	
	CenterText( 230, "Experimental", GL2D_RGBA( 255, 255, 0, 255 ) );
	
	CenterText( 260, "Classic", GL2D_RGBA( 255, 255, 0, 255 ) );
	
	CenterText( 350, "Coded with Easy GL2D Library 2012.", GL2D_RGBA( 0, 255, 255, 255 ) );
	
	CenterText( 390, "Press ENTER to start game.", GL2D_RGBA( 0, 0, 255, 255 ) );
	
	CenterText( 420, "Press ESC to quit.", GL2D_RGBA( 0, 0, 255, 255 ) );
	
	CenterText( 450, "UP/DOWN Keys to change Control Type.", GL2D_RGBA( 0, 0, 255, 255 ) );

	
}

void CenterText( int row, const char *text, int color  )
{
	const int charwid = 10;
	int len = strlen( text );
	
	int col = (SCREEN_WIDTH - (charwid * len))/2;
	
	glPrint( col, row, text, color );
	
}