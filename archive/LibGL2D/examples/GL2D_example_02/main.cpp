/******************************************************************************

	Easy GL2D Examples

	Relminator 2010
	Richard Eric M. Lope BSN RN

	http://rel.phatcode.net

	3D + 2D
	Purpose: To show how to integrate Easy GL2D with a 3D scene.
	
******************************************************************************/

#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#include "../libraries/include/GL/glfw.h"
#include "../libraries/include/gl2d.h"

#define SCREEN_WIDTH 640
#define SCREEN_HEIGHT 480

// Draw's a wireframe cube
void DrawCube( const GLuint &CubeDL, float Red, float green, float blue, float Alpha );

// Display list of the line cube
void InitCubeList( GLuint &CubeDL );


int main( int argc, char *argv[] )
{
	
	glImage Flares[2];   // Sprite image for the dialog box
	
	GLuint CubeDL;		// Cube display list
	
	int frame = 0;
	int finished = false;

	// Linecube variables
	int theta;
	float elapsed_time = 0;
	float ti, t, dt;
	
	// Setup the gl2d screen with 32 bits of depth and 8 bits of stencil
	glScreen2DEx( SCREEN_WIDTH, SCREEN_HEIGHT, GLFW_WINDOW, 32, 8 );
	glfwSwapInterval( 1 );  //Supposed to vsych but does not work on my laptop

	// Load "rigid" tileset
	GLuint FlaresTexture = glLoadTileSet( "flares.tga",
										  Flares,
										  64, 64,
										  128, 64,
										  GL_NEAREST );
	
	// load the cube display list
	InitCubeList( CubeDL );
	
	while( !finished )
	{

		frame++;

		glClearScreen();

		// Do some sine/cosine transforms for the 3d effect
		elapsed_time = glfwGetTime();
		ti = glfwGetTime() * 0.002208;
		t = ti * 180.5 * (sin(elapsed_time/1150.0) + 360 * cos(elapsed_time/2250.0) + 90 * sin(elapsed_time/1540.0));
		dt = 0.80130 + 2.0124 * (sin(elapsed_time/30.0) * sin(elapsed_time/140.0) * cos(elapsed_time/340.0));
		
		// Set up OpenGL states for the 3D part
		glMatrixMode( GL_MODELVIEW );
		glLoadIdentity(); 
		glPolygonMode( GL_FRONT, GL_LINE );
		glPolygonMode( GL_BACK, GL_LINE );
		glDisable( GL_DEPTH_TEST );
		glDisable( GL_TEXTURE_2D );
	
		// Glowlines
		glBlendMode( GL2D_GLOW );
		
		glColor4ub( 255, 255, 255, 255 );

		glTranslatef( 0.0, 0.0, -5.0 );  // Right handed system ;*)  
		
		glPushMatrix();   
		
			// move the center of the linecubes
			glTranslatef( sin(elapsed_time * 0.2), cos(elapsed_time * 0.7), cos(elapsed_time)+ sin(elapsed_time));        
			theta = (theta + 1) % 360;		// rotation
			float scale = 20.00000;				// start big
			glRotatef( theta * 3, 1,0,0 );		// x, y, z axes rotation 
			glRotatef( theta * 2, 0,1,0 );	
			glRotatef( theta * 1, 0,0,1 );
			glScalef( scale, scale, scale );	// make the next linecube bigger
			
			// Do some pseudo Inverse Kinematics
			float color = 0.0001f;
			for( int i = 0; i < 512; i++ )
			{
				t += dt;
				
				// Rotate and draw
				glPushMatrix();
					glRotatef( t * 1, 1, 0, 0 );
					glRotatef( t * 2, 0, 1, 0 );
					glRotatef( t * 3, 0, 0, 1 );
					DrawCube( CubeDL, color, color*0.7, color * 0.3 , color );
				glPopMatrix();
				
				// Increase color
				color += (0.000051f * ( (i*i*i) * 0.00000012)) ;
				// decrease the size of each succeedinng linecube
				glScalef( 0.98899999, 0.98899999, 0.98899999 );
			}
			
		glPopMatrix();    
		
		// Return to 2D mode
		glBegin2D( SCREEN_WIDTH, SCREEN_HEIGHT );
		
			// Print some text with the slow print routine
			glBlendMode( GL2D_SOLID );
			glColor4f( 1.0, 1.0, 1.0, 1.0 );
			glPrint( 0, 0, "Easy GL2D", GL2D_RGBA(255,0,255,255) );
			
			// Blend the "dialog box" 1/2 to BG
			glBlendMode( GL2D_BLENDED );
			glColor4f( 1.0, 1.0, 1.0, 0.5 );
			glSpriteStretchHV( 10, 350, 615, 140, &Flares[1] );
			
			glBlendMode( GL2D_SOLID );
			glPrint( 100, 400, "Combining 2D and 3D is so easy it hurts!", GL2D_RGBA(255,0,0,255) );
			
		glEnd2D();

		
		glfwSwapBuffers();


		// exit if ESC was pressed or window was closed
		finished = glfwGetKey( GLFW_KEY_ESC )| !glfwGetWindowParam( GLFW_OPENED );
	}

	// Cleanup
	glDeleteTextures ( 1, &FlaresTexture );
	glClose();

	glfwTerminate();

	return 0;
}

// Draws the cube display list
void DrawCube( const GLuint &CubeDL, float Red, float Green, float Blue, float Alpha )
{
	glColor4f( Red, Green, Blue, Alpha );
	glCallList( CubeDL );
}

// Generate the cube display list
void InitCubeList( GLuint &CubeDL )
{
	CubeDL = glGenLists(1);
	glNewList(CubeDL, GL_COMPILE);
  
	glBegin(GL_QUADS);
		// Front Face
		glVertex3f(-1.0, -1.0,  1.0);
		glVertex3f( 1.0, -1.0,  1.0);
		glVertex3f( 1.0,  1.0,  1.0);
		glVertex3f(-1.0,  1.0,  1.0);
		// Back Face
		glVertex3f(-1.0, -1.0, -1.0);
		glVertex3f(-1.0,  1.0, -1.0);
		glVertex3f( 1.0,  1.0, -1.0);
		glVertex3f( 1.0, -1.0, -1.0);
		// Top Face
		glVertex3f(-1.0,  1.0, -1.0);
		glVertex3f(-1.0,  1.0,  1.0);
		glVertex3f( 1.0,  1.0,  1.0);
		glVertex3f( 1.0,  1.0, -1.0);
		// Bottom Face
		glVertex3f(-1.0, -1.0, -1.0);
		glVertex3f( 1.0, -1.0, -1.0);
		glVertex3f( 1.0, -1.0,  1.0);
		glVertex3f(-1.0, -1.0,  1.0);
		// Right face
		glVertex3f( 1.0, -1.0, -1.0);
		glVertex3f( 1.0,  1.0, -1.0);
		glVertex3f( 1.0,  1.0,  1.0);
		glVertex3f( 1.0, -1.0,  1.0);
		// Left Face
		glVertex3f(-1.0, -1.0, -1.0);
		glVertex3f(-1.0, -1.0,  1.0);
		glVertex3f(-1.0,  1.0,  1.0);
		glVertex3f(-1.0,  1.0, -1.0);
	glEnd();

	glEndList();

}


