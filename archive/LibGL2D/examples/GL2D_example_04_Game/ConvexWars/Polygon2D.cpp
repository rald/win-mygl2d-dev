/******************************************************************************
*******************************************************************************

	CONVEX WARS
	
	Polygon2D Class
	 
	Relminator 2012
	Richard Eric M. Lope BSN RN

	http://rel.phatcode.net


*******************************************************************************
******************************************************************************/
#include "Polygon2D.h"

Polygon2D::Polygon2D()
{
}

Polygon2D::Polygon2D( int NumVerts, float Radius )
{
	
	VerticesLocal.clear();
	VerticesScreen.clear();
	NormalsLocal.clear();
	NormalsScreen.clear();
	
	NumVertices = NumVerts;
	
	VerticesLocal.reserve( NumVerts );
	VerticesScreen.reserve( NumVerts );
	NormalsLocal.reserve( NumVerts );
	NormalsScreen.reserve( NumVerts );
	
	// Verts
	for( int i = 0; i < NumVertices; i++ )
	{
		float angle = DEG2RAD( 360.0f / (float)NumVertices * i );
		Vector2D v( cos(angle) * Radius, sin(angle) * Radius );
		VerticesLocal.push_back( v );
		VerticesScreen.push_back( v );
	}
	
	
	// Normals
	for( int i = 0; i < NumVertices; i++ )
	{
		int j = (i+1) % NumVertices;	
		Vector2D v( VerticesLocal[j] - VerticesLocal[i] );
		v = v.GetNormal();
		v.Normalize();
		NormalsLocal.push_back( v );
		NormalsScreen.push_back( v );
	}
	
	
}

Polygon2D::Polygon2D( int NumVerts, Vector2D *Vertices )
{
	

	VerticesLocal.clear();
	VerticesScreen.clear();
	NormalsLocal.clear();
	NormalsScreen.clear();
	
	NumVertices = NumVerts;
	
	VerticesLocal.reserve( NumVerts );
	VerticesScreen.reserve( NumVerts );
	NormalsLocal.reserve( NumVerts );
	NormalsScreen.reserve( NumVerts );
	
	// Verts
	for( int i = 0; i < NumVertices; i++ )
	{
		Vector2D v( Vertices[i] );
		VerticesLocal.push_back( v );
		VerticesScreen.push_back( v );
	}
	
	
	// Normals
	for( int i = 0; i < NumVertices; i++ )
	{
		int j = (i+1) % NumVertices;	
		Vector2D v( VerticesLocal[j] - VerticesLocal[i] );
		v = v.GetNormal();
		v.Normalize();
		NormalsLocal.push_back( v );
		NormalsScreen.push_back( v );
	}
	
	
}
	
Polygon2D::~Polygon2D()
{
	
	VerticesLocal.clear();
	VerticesScreen.clear();
	NormalsLocal.clear();
	NormalsScreen.clear();
	
	NumVertices = 0;
}


void Polygon2D::Create( int NumVerts, float Radius, float ScaleX, float ScaleY )
{
	
	VerticesLocal.clear();
	VerticesScreen.clear();
	NormalsLocal.clear();
	NormalsScreen.clear();
	
	NumVertices = NumVerts;
	
	VerticesLocal.reserve( NumVerts );
	VerticesScreen.reserve( NumVerts );
	NormalsLocal.reserve( NumVerts );
	NormalsScreen.reserve( NumVerts );
	
	// Verts
	for( int i = 0; i < NumVertices; i++ )
	{
		float angle = DEG2RAD( 360.0f / (float)NumVertices * i );
		Vector2D v( cos(angle) * Radius * ScaleX, sin(angle) * Radius * ScaleY );
		VerticesLocal.push_back( v );
		VerticesScreen.push_back( v );
	}
	
	
	// Normals
	for( int i = 0; i < NumVertices; i++ )
	{
		int j = (i+1) % NumVertices;	
		Vector2D v( VerticesLocal[j] - VerticesLocal[i] );
		v = v.GetNormal();
		v.Normalize();
		NormalsLocal.push_back( v );
		NormalsScreen.push_back( v );
	}
	
	
}

void Polygon2D::Create( int NumVerts, Vector2D *Vertices )
{
	

	VerticesLocal.clear();
	VerticesScreen.clear();
	NormalsLocal.clear();
	NormalsScreen.clear();
	
	NumVertices = NumVerts;
	
	VerticesLocal.reserve( NumVerts );
	VerticesScreen.reserve( NumVerts );
	NormalsLocal.reserve( NumVerts );
	NormalsScreen.reserve( NumVerts );
	
	
	// Verts
	for( int i = 0; i < NumVertices; i++ )
	{
		Vector2D v( Vertices[i] );
		VerticesLocal.push_back( v );
		VerticesScreen.push_back( v );
	}
	
	
	// Normals
	for( int i = 0; i < NumVertices; i++ )
	{
		int j = (i+1) % NumVertices;	
		Vector2D v( VerticesLocal[j] - VerticesLocal[i] );
		v = v.GetNormal();
		v.Normalize();
		NormalsLocal.push_back( v );
		NormalsScreen.push_back( v );
	}
	
	
}

void Polygon2D::Reload( int NumVerts, Vector2D *Vertices )
{
	

	NumVertices = NumVerts;
	
	
	// Verts
	for( int i = 0; i < NumVertices; i++ )
	{
		Vector2D v( Vertices[i] );
		VerticesLocal[i] = v;
	}
	
	
	// Normals
	for( int i = 0; i < NumVertices; i++ )
	{
		int j = (i+1) % NumVertices;	
		Vector2D v( VerticesLocal[j] - VerticesLocal[i] );
		v = v.GetNormal();
		v.Normalize();
		NormalsLocal[i] = v;
	}
	
	
}

void Polygon2D::ReloadScreenCoords( int NumVerts, Vector2D *Vertices, bool RecalcNormals )
{
	

	NumVertices = NumVerts;
	
	// Verts
	for( int i = 0; i < NumVertices; i++ )
	{
		VerticesScreen[i] = Vertices[i];
	}
	
	
	// Normals
	if( RecalcNormals )
	{
		for( int i = 0; i < NumVertices; i++ )
		{
			int j = (i+1) % NumVertices;	
			Vector2D v( VerticesScreen[j] - VerticesScreen[i] );
			v = v.GetNormal();
			v.Normalize();
			NormalsScreen.push_back( v );
		}
	}
	
	
}

void Polygon2D::Translate( float x, float y )
{
	 CenterX = x;
	 CenterY = y;
	 
	 Transformation.Translate( x, y );
	
}

void Polygon2D::Rotate( int Degrees )
{
	
	Transformation.Rotate( Degrees ); 
	
	// Rotate Normals
	Matrix2D M2;
	M2.LoadIndentity();
	M2.LoadRotation( Degrees );
		
	for( int i = 0; i < NumVertices; i++ )
	{
		Vector2D v = M2.TransformPoint( NormalsLocal[i] );
		NormalsScreen[i] =  v;
	}
	
}

void Polygon2D::Scale( float x, float y )
{

	Transformation.Scale( x, y );
	
}

void Polygon2D::Transform()
{

	for( int i = 0; i < NumVertices; i++ )
	{
		Vector2D v = Transformation.TransformPoint( VerticesLocal[i] );
		VerticesScreen[i] =  v;
	}
	
}

void Polygon2D::Reset()
{
	Transformation.LoadIndentity();
}

void Polygon2D::Draw( int LineWidth, GLuint Color ) const 
{
	
	for( int i = 0; i < NumVertices; i++ )
	{
		int j = (i+1) % NumVertices;	
		int x1 = VerticesScreen[i].x;
		int y1 = VerticesScreen[i].y;
		int x2 = VerticesScreen[j].x;
		int y2 = VerticesScreen[j].y;
		
		glLineGlow( x1, y1, x2, y2, LineWidth, Color );
		
	}
	
	
}

void Polygon2D::DrawNormals( float Length, GLuint Color ) const
{
	
	// normals
	for( int i = 0; i < NumVertices; i++ )
	{
		int j = (i+1) % NumVertices;	
		Vector2D Midpoint = UtilVector2D::GetMidPoint( VerticesScreen[i], VerticesScreen[j] );
		glLine( Midpoint.x, Midpoint.y, Midpoint.x + NormalsScreen[i].x * Length, Midpoint.y + NormalsScreen[i].y * Length, Color );
	}
		
}


Polygon2D::Projection Polygon2D::Project( const Vector2D &Axis ) const
{
	
	Projection Proj;
	float min, max;
	float p;
	
	// Get initial projection on first vertex
	// and set min and max values to initial projection value
	p = UtilVector2D::Dot( VerticesScreen[0], Axis);
	min = p;
	max = p;
	
	// Loop through all the verts of the poly 
	// and find out if new projections of vertex
	// is the new min or max as we need only the 
	// min and max points to test for 1d intesection
	for( int i = 1; i < NumVertices; i++ )
	{
		p = UtilVector2D::Dot( VerticesScreen[i], Axis);
		if( p < min ) min = p;
		if( p > max ) max = p;
	}
	
	// Copy and return
	Proj.Min = min;
	Proj.Max = max;
	
	return Proj;
	
	
}


bool Polygon2D::Collide( const Polygon2D &P2 ) const
{	
	Projection proj1;
	Projection proj2;
	Vector2D axis;
	float d1, d2;
	
	// project all the verts of the poly to each axis (normal)
	// of the poly we are testing and find out if the projections
	// overlap (ie: length if proj1 and proj2 are intersecting).
	// if they are intersecting, there is an axis (line perpendicular 
	// to the axis tested or the "edge" of the poly where the normal connects)
	// that separates the two polygons so we do an early out from the function.
	
	
	// polygon1
	for( int i = 0; i < NumVertices; i++ )
	{
		
		axis = Normal(i);
		proj1 = Project(axis);
		proj2 = P2.Project(axis);
		d1 = (proj1.Min - proj2.Max);
	    d2 = (proj2.Min - proj1.Max);
	    if( (d1 > 0) || (d2 > 0) ) return false;	 // there's a separating axis so get out early
	        
	}
	
	
	// polygon2
	for( int i = 0; i < P2.NumVertices; i++ )
	{
		
		axis = P2.Normal(i);
		proj1 = Project(axis);
		proj2 = P2.Project(axis);
		d1 = (proj1.Min - proj2.Max);
	    d2 = (proj2.Min - proj1.Max);
	    if( (d1 > 0) || (d2 > 0) ) return false;	 // there's a separating axis so get out early
	        
	}
	
	
	// No separating axis found so p1 and p2 are colliding
	return true;
	
}