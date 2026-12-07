/******************************************************************************

	Easy GL2D Example 03 

 
	Relminator 2012
	Richard Eric M. Lope BSN RN

	http://rel.phatcode.net

	(3D + 2D)++
	Purpose: Shows that you can play with GL states and matrices
	while doing stuff with easy GL2D without worries.
	Also you could just use gl2d.c/h as a module if you don't want
	to use it as a library or can't use the lib (ie. MSVS).
	Code by Relminator
	Organ.Tga by Blackpawn

******************************************************************************/

#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#include <GL/gl.h>
#include <GL/glext.h>
#include "../libraries/include/GL/glfw.h"

#include "gl2d.h"

#include "Util.h"
#include "Vector3D.h"
#include "Ascaris.h"

#define SCREEN_WIDTH 640
#define SCREEN_HEIGHT 480

// Number of those polar boxes
#define MAX_PARTICLES 32

// Tunnel parameters
const int ARINGS = 128;
const int ABANDS = 64;
const float ARADIUS = 7.5f;
const int ARING_FOLD = 6;
const int ABAND_FOLD = 7;
const float CAMSPEED = 0.90703f;

// Set up the 3D scene material parameters
void SetupMaterialLight()
{
    float ambient[4] = {0.5f, 0.5f, 1.1f, 0.0f};     
    float specular[4] = {0.30f, 0.50f, 0.5f, 1.15f};     
    float shine[1] = {50.0f};
    glMaterialfv (GL_FRONT, GL_AMBIENT, ambient);
    glMaterialfv (GL_FRONT, GL_SPECULAR, specular);
    glMaterialfv (GL_FRONT, GL_SHININESS, shine);
}

// Set up 3D light
void SetupLight(float *light_position)
{
	
    float ambient[4] = {0.5f, 0.5f, 0.0f, 1.15f};     //world lighting   
    float diffuse[4] = {0.5f, 0.5f, 0.0f, 1.15f};     //position light
    float specular[4] = {0.50f, 0.50f, 0.50f, 1.15f};     //position light
    float model_ambient[4] = {1.0f, 1.0f, 1.0f, 1.0f};     
    glLightfv( GL_LIGHT0, GL_AMBIENT,  ambient );       
    glLightfv( GL_LIGHT0, GL_DIFFUSE,  diffuse );       
    glLightfv( GL_LIGHT0, GL_DIFFUSE,  specular );       
    glLightfv( GL_LIGHT0, GL_POSITION, light_position );
    glLightModelfv( GL_LIGHT_MODEL_AMBIENT, model_ambient );
	glLightModeli( GL_LIGHT_MODEL_COLOR_CONTROL, GL_SEPARATE_SPECULAR_COLOR );
    glEnable(  GL_LIGHT0   );                            
    glEnable(  GL_LIGHTING ); 
    
}


// Set up 3D states
void Setup3DStates()
{

    glShadeModel( GL_SMOOTH );
    glCullFace( GL_BACK );
    glEnable( GL_CULL_FACE );
    glClearColor( 0, 0, 0, 0 );
    glClearDepth( 1.0f);
	glEnable (GL_DEPTH_TEST);
	glDepthFunc (GL_LEQUAL);
	glColorMaterial(GL_FRONT_AND_BACK, GL_AMBIENT_AND_DIFFUSE);
	glEnable (GL_COLOR_MATERIAL);
	glHint (GL_PERSPECTIVE_CORRECTION_HINT, GL_NICEST);
	glEnable(  GL_LIGHT0   );                            
    glEnable(  GL_LIGHTING ); 
    
}

int main( int argc, char *argv[] )
{
	
	Ascaris Intestine;		// Undulating tunnel
	glImage Organ;			// Nice organic texture from blackpawn.com
	glImage Button;			// whole button image
	glImage Buttons[2];		// this is the sprite we'll use to "get" buttons from button
	
	// Set up 2D screen
	glScreen2DEx( SCREEN_WIDTH, SCREEN_HEIGHT, GLFW_WINDOW, 32, 8 );
	glfwSwapInterval( 1 );
    

	// Setup light
	float LightPos[4] = { 0.0, 0.0, -90.0, 1.0  };     //world lighting   
    
	// Just to show you that you can mess with GL even with the projection matrix
	Setup3DStates();
    SetupMaterialLight();
    SetupLight(LightPos);
    
	// Load "rigid" sprite
	GLuint OrganTexture = glLoadSprite( "organ.tga",
										&Organ,
										256, 256,
										GL_LINEAR );
	// Button sprite
	GLuint ButtonTexture = glLoadSprite( "buttons.tga",
										&Button,
										64, 32,
										GL_NEAREST );
	
	// Showcase "glGet"
	for( int i = 0; i < 2; i++ )
		glGet( &Buttons[i], &Button, i * 32, 0, i * 32 + 32, 32 );
	
	// Initialize tunnel
	Intestine.Initialize( ARINGS,
						  ABANDS,
						  ARADIUS,
			  			  0.02f,
						  000,
						  ARING_FOLD,
						  0.02f,
						  000,
						  ABAND_FOLD,
						  8,
						  4 );		  				  
	
	
	
	int frame = 0;
	int finished = false;

	while( !finished )
	{

		frame++;

		
		
		float timer = glfwGetTime() * 50;
		
		// Animate the tunnel
		Intestine.Animate( 2.8f,	// swirl offset
						   0.5f,        // camera speed
						   timer,			// timer
						   timer * CAMSPEED * 8.0f / (float)ARINGS );
	
	
		// 3D mode
		glClearScreen();
		
		// Set up and draw the 3D scene
		Setup3DStates();
		glPushMatrix();
			glMatrixMode( GL_MODELVIEW );
			glLoadIdentity();
			Vector3D Pos( sin(timer * 0.0062) * 2.3f,
						  cos(timer * 0.0097) * 2.3f,
						  0 );                  
			gluLookAt ( Pos.x, Pos.y, 0.0f,
						0.0f,  0.0f, -5.0f,
						0.0f,  1.0f,  0.0f );
			
			glEnable( GL_TEXTURE_2D );
			glEnable( GL_DEPTH_TEST );
			glBindTexture( GL_TEXTURE_2D, OrganTexture );
			Intestine.Draw();
			
			glDisable(GL_TEXTURE_2D);    
		glPopMatrix();
		
		// Return to 2D mode
		glBegin2D( SCREEN_WIDTH, SCREEN_HEIGHT );
		
			// Draw the full button sprite
			glColor4f( 1.0f,1.0f, 1.0f, 1.0f );
			glBlendMode( GL2D_TRANS );
			glSprite(0, 400, GL2D_FLIP_NONE, &Button );
			
			
			// draw some crap using the "Getted" buttons
			for( int i = 0; i < MAX_PARTICLES; i++)
			{
				float angle = (timer + i*20) / 120.0f;
				int radius = 10 + 225 * sin(angle*5);
	
				int x = SCREEN_WIDTH/2 + cos(angle) * radius;
				int y = SCREEN_HEIGHT/2 + sin(angle) * radius;
				
				glSpriteRotateScale( x - 16, y -16,
									 (timer + i) * 20,sin((timer+i*10)/30.0f),
									 GL2D_FLIP_NONE, &Buttons[ i & 1] );
				
			}	
			
			// Some text for kicks
			glBlendMode( GL2D_SOLID );
			glColor4f( 1.0, 1.0, 1.0, 1.0 );
			glPrint( 0, 0, "Easy GL2D", GL2D_RGBA(0,255,0,255) );
			glPrint( 0, 20, "Playing with GL states alongside Easy GL2D", GL2D_RGBA(255,255,0,255) );

			
		glEnd2D();

		// draw the frame buffer
		glfwSwapBuffers();


		// exit if ESC was pressed or window was closed
		finished = glfwGetKey( GLFW_KEY_ESC )| !glfwGetWindowParam( GLFW_OPENED );
	}

	// cleanup
	glDeleteTextures ( 1, &OrganTexture );
	glClose();

	glfwTerminate();

	return 0;
}


