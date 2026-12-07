/********************************************************************************

	VertexBuffer Class

	Relminator 2000/2012
	
	http://rel.phatcode.net


*******************************************************************************/

#include "VertexBuffer.h"

VertexBuffer::VertexBuffer()
{
    Vertices = 0;
    Colors = 0;
    Normals = 0;
    Polys = 0;
    TextUVs = 0;
	
	NumPolygons = 0;
	NumVertices = 0;
	PrimitiveType = 0;

}

VertexBuffer::~VertexBuffer()
{

    if( Vertices ) delete[] Vertices;
    Vertices = 0;
    
    if( Colors ) delete[] Colors;
    Colors = 0;

    if( Normals ) delete[] Normals;
    Normals = 0;

    if( TextUVs ) delete[] TextUVs;
    TextUVs = 0;
	
	if( Polys ) delete[] Polys;
    Polys = 0;

	
	NumPolygons = 0;
	NumVertices = 0;
	PrimitiveType = 0;    
	
}

void VertexBuffer::Initialize()
{
	
    glEnableClientState( GL_VERTEX_ARRAY );
    glEnableClientState( GL_TEXTURE_COORD_ARRAY );
    glEnableClientState( GL_NORMAL_ARRAY );
    glEnableClientState( GL_COLOR_ARRAY );

    glColorPointer( 3, GL_FLOAT, 0, Colors );
    glVertexPointer( 3, GL_FLOAT, 0, Vertices );
    glTexCoordPointer( 2, GL_FLOAT, 0, TextUVs );
    glNormalPointer( GL_FLOAT, 0, Normals );    
	
}

void VertexBuffer::Render()
{
    glDrawElements( PrimitiveType, NumPolygons * 3, GL_UNSIGNED_INT, Polys );	
}

void VertexBuffer::Disable()
{
	
    glDisableClientState( GL_VERTEX_ARRAY );
    glDisableClientState( GL_NORMAL_ARRAY );
    glDisableClientState( GL_COLOR_ARRAY );
    glDisableClientState( GL_TEXTURE_COORD_ARRAY );
	
}

void VertexBuffer::RenderNormals( float scale )
{
    Vector3D *verts = new Vector3D[NumVertices * 2];

    for( int i = 0; i < (NumVertices * 2); i += 2 )
    {
    	verts[i] = Vertices[i];
    	verts[i+1] = Vertices[i] + (Normals[i] * scale);
    }


    glDisableClientState( GL_TEXTURE_COORD_ARRAY );
    glDisableClientState( GL_NORMAL_ARRAY );
    glDisable( GL_TEXTURE_2D );
    glVertexPointer( 3, GL_FLOAT, 0, verts );
    glDrawArrays( GL_LINES,0, NumVertices * 2 );
	
    delete[] verts;
	
	
}
