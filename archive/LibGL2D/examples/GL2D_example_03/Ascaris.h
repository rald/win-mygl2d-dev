/********************************************************************************

	Ascaris Class

	Relminator 2000/2012
	
	http://rel.phatcode.net


*******************************************************************************/

#ifndef ASCARIS_H
#define ASCARIS_H

#include <cmath>
#include "VertexBuffer.h"
#include "Vector3D.h"
#include "Util.h"

class Ascaris 
{

public:
	Ascaris();
	~Ascaris();
	
	void Initialize( int Rings,    	  	  	// rings
					 int Bands,             // bands
					 float Radius,			// radius of each ring from center
					 float RingFoldOff,	  	//
					 float RingFoldScale,  	//
					 int RingFoldNum,      	//
					 float BandFoldOff,    	//
					 float BandFoldScale,  	//
					 int BandFoldNum,      	//
					 int Uscale,
					 int Vscale );
	
	void Animate( float CenterOffset,	// swirl offset
				  float CamSpeed,        // camera speed
				  float Timer,			// timer
				  float TextureOff );
	
	void Draw( bool Wireframe = false );
	
private:
	
	VertexBuffer VB;
	
	int Rings;
	int Bands;
	int Radius;
	float RingFoldOff;	  	//
	float RingFoldScale;  	//
	int RingFoldNum;      	//
	float BandFoldOff;    	//
	float BandFoldScale;  	//
	int BandFoldNum;      	//
	float Uscale;
	float Vscale;
};


#endif // ASCARIS_H
