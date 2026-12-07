/******************************************************************************
*******************************************************************************

	CONVEX WARS
	
	Polygon2D Class
	 
	Relminator 2012
	Richard Eric M. Lope BSN RN

	http://rel.phatcode.net


*******************************************************************************
******************************************************************************/

#ifndef POLYGON2D_H
#define POLYGON2D_H

#include <cmath>
#include <vector>
#include <GL/gl.h>

#include "Util.h"
#include "Vector2D.h"
#include "Matrix2D.h"
#include "libraries/include/gl2d.h"


class Polygon2D 
{

public:
	struct Projection
	{
		float Min;
		float Max;
	};
	
	Polygon2D();
	Polygon2D( int NumVerts, float Radius );
	Polygon2D( int NumVerts, Vector2D *Vertices );
	~Polygon2D();

	Vector2D Normal( int Index ) const;
	Vector2D Vertex( int Index ) const;
	
	void Create( int NumVerts, float Radius, float ScaleX = 1.0f, float ScaleY = 1.0f );
	void Create( int NumVerts, Vector2D *Vertices );
	void Reload( int NumVerts, Vector2D *Vertices );
	void ReloadScreenCoords( int NumVerts, Vector2D *Vertices, bool RecalcNormals = false );
	
	void Translate( float x, float y );
	void Rotate( int Degrees );
	void Scale( float x, float y );
	void Transform();
	void Reset();
	void Draw( int LineWidth, GLuint Color ) const; 
	void DrawNormals( float Length, GLuint Color ) const; 
	
	Projection Project( const Vector2D &Axis ) const;
	bool Collide( const Polygon2D &P2 ) const;
	
private:
	
	int	NumVertices;
	
	float CenterX;
	float CenterY;
	
	
	std::vector<Vector2D> VerticesLocal;
	std::vector<Vector2D> VerticesScreen;
	std::vector<Vector2D> NormalsLocal;
	std::vector<Vector2D> NormalsScreen;
	
	Matrix2D Transformation;
};

inline Vector2D Polygon2D::Normal( int Index ) const
{
	return NormalsScreen[Index % NumVertices];
}

inline Vector2D Polygon2D::Vertex( int Index ) const
{
	return VerticesScreen[Index % NumVertices];
}	

#endif // POLYGON2D_H
