/********************************************************************************

	VertexBuffer Class

	Relminator 2000/2012
	
	http://rel.phatcode.net


*******************************************************************************/

#ifndef VERTEXBUFFER_H
#define VERTEXBUFFER_H

#include <gl\gl.h>
#include "Vector3D.h"

struct TexCoord
{
	GLfloat u;
	GLfloat v;
};

struct Polygon
{
	GLuint v1;
	GLuint v2;
	GLuint v3;
};


class VertexBuffer 
{

public:

	friend class Ascaris;
	
	VertexBuffer();
	~VertexBuffer();
	
	// Methods
	void Initialize();
	void Render();
	void Disable();
	void RenderNormals( float scale = 0.2f );
	    
	
private:
	int NumPolygons;
	int NumVertices;
	int PrimitiveType;
	Vector3D *Vertices;
	Vector3D *Colors;
	Vector3D *Normals;
	TexCoord *TextUVs;
	Polygon  *Polys;	    	    
	
};



#endif // VERTEXBUFFER_H

