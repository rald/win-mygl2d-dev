/********************************************************************************

	Ascaris Class

	Relminator 2000/2012
	
	http://rel.phatcode.net


*******************************************************************************/

#include "Ascaris.h"

Ascaris::Ascaris()
{
}

Ascaris::~Ascaris()
{
}

void Ascaris::Initialize( int _Rings,    	  		// rings
						  int _Bands,            	// bands
						  float _Radius,			// radius of each ring from center
						  float _RingFoldOff,		//
						  float _RingFoldScale,  	//
						  int _RingFoldNum,      	//
						  float _BandFoldOff,    	//
						  float _BandFoldScale,  	//
						  int _BandFoldNum,      	//
						  int _Uscale,
						  int _Vscale )
{
  
	
	Rings = _Rings;
	Bands = _Bands;
	Radius = _Radius;
    RingFoldOff = _RingFoldOff;	  	
	RingFoldScale = _RingFoldScale;  	
	RingFoldNum = _RingFoldNum;      	
	BandFoldOff = _BandFoldOff;    	
	BandFoldScale = _BandFoldScale;  	
	BandFoldNum = _BandFoldNum;      	
	Uscale = _Uscale;
	Vscale = _Vscale;
	
	
    int MaxPoint = (Rings) * (Bands + 1);      //+1 for last band duplicate
    Vector3D  *vertices = new Vector3D[MaxPoint];    //
    Vector3D  *colors = new Vector3D[MaxPoint];    //
    Vector3D  *normals = new Vector3D[MaxPoint];    //
    TexCoord *textures = new TexCoord[MaxPoint];  //
    Polygon  *polys = new Polygon[MaxPoint * 2];  //
    
    VB.Vertices = vertices;
    VB.Colors =  colors;
    VB.Normals =  normals;
    VB.TextUVs =  textures;
    VB.Polys = polys;
    
    VB.NumVertices = MaxPoint;
    VB.NumPolygons = MaxPoint * 2;
    VB.PrimitiveType = GL_TRIANGLES;
    
	
	// lathing
	int i = 0;
	for( int s = 0; s < (Rings); s++ )
	{
		 int slice = s * Bands;
		 for( int u = 0; u <= Bands; u++)	  //duplicate texture ( not Bands - 1)
		 {
			 polys[i].v1=( u + Bands + 1 + slice ) % MaxPoint;
			 polys[i].v2=( u + Bands+ slice ) % MaxPoint;
			 polys[i].v3=( u + slice ) % MaxPoint;
			 polys[i+1].v1=( u + slice ) % MaxPoint;
			 polys[i+1].v2=( u + 1 + slice ) % MaxPoint;
			 polys[i+1].v3=( u + Bands+ 1 + slice ) % MaxPoint;
			 i += 2;
		 }
	}

	VB.Initialize();
	
	
}



void Ascaris::Animate( float CenterOffset,	// swirl offset
					   float CamSpeed,      // camera speed
					   float Timer,			// timer
					   float TextureOff )
{

	
	RingFoldScale = 0.107f * sin(Timer * CamSpeed / 512.0f);
	BandFoldScale = 0.08f * sin(Timer * CamSpeed / 256.0f);
	
	int k = 0;
	float xc, yc, zc;
	
	for( int i = 0; i < Rings; i++ )
	{
		zc = i + Timer * CamSpeed;
	    xc = cos( TWOPI * zc / Rings ) * CenterOffset;
      	yc = sin( TWOPI * zc / Rings ) * CenterOffset;
		for( int j = 0; j <= Bands; j++ )
		{

			float x = xc + cos( j * TWOPI / Bands ) * Radius
				  	  *	( (sin(BandFoldOff + BandFoldNum * j * TWOPI / Bands ) * BandFoldScale ) + 1 );
			float y = yc + sin( j * TWOPI / Bands ) * Radius
				  	  *	( (sin(BandFoldOff + BandFoldNum * j * TWOPI / Bands ) * BandFoldScale ) + 1 );
			float z =	15 - i;
			VB.Vertices[k].x = x  * ((sin(RingFoldOff + RingFoldNum * i * TWOPI / Rings) * RingFoldScale) + 1);
			VB.Vertices[k].y = y  * ((sin(RingFoldOff + RingFoldNum * i * TWOPI / Rings) * RingFoldScale) + 1);
			VB.Vertices[k].z = z;

			VB.Normals[k].x = xc - VB.Vertices[k].x;
			VB.Normals[k].y = yc - VB.Vertices[k].y;
			VB.Normals[k].z = 0;

            VB.Normals[k].Normalize();
            
            VB.Colors[k].x = 1.0f - (i / (float)Rings);
            VB.Colors[k].y = 1.0f - (i / (float)Rings);
            VB.Colors[k].z = 1.0f - (i / (float)Rings);
                        
            VB.TextUVs[k].v =  ((float)j / Bands ) * Vscale;
			VB.TextUVs[k].u = (((float)i / Rings ) * Uscale) + TextureOff;
			
			k++;
			
		}
	}
	
	
}


void Ascaris::Draw( bool Wireframe )
{
	VB.Render();
}
	