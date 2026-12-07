/******************************************************************************
*******************************************************************************
	
	Relminator (Richard Eric M. Lope BSN RN)
	Http://Rel.Phatcode.Net
	
	Matrix 2D Class (Not OpenGL compliant)
	
	Row-Major-Order
	3x3
	Only 2D
	Non-Stack based so mathematically correct but can't be used with GL
	Reversed Order of Operations than GL 
	
*******************************************************************************
******************************************************************************/ 

#include <cmath>

#include "Util.h"
#include "Vector2D.h"

#ifndef MATRIX2D_H
#define MATRIX2D_H

class Matrix2D 
{

public:
	Matrix2D()
	{
	}

	~Matrix2D()
	{
	}
	
	void LoadIndentity()
	{
		// [1,0,0]
		// [0,1,0]
		// [0,0,1]

		Elements[0][0] = 1.0f;
		Elements[0][1] = 0.0f;
		Elements[0][2] = 0.0f;
		Elements[1][0] = 0.0f;
		Elements[1][1] = 1.0f;
		Elements[1][2] = 0.0f;
		Elements[2][0] = 0.0f;
		Elements[2][1] = 0.0f;
		Elements[2][2] = 1.0f;
		
	}

	void LoadTranslation( float tx, float ty )
	{
		// scale translate
		// [sx,0 ,tx]
		// [0 ,sy,ty]
		
		Elements[0][0] = 1.0f;
		Elements[0][1] = 0.0f;
		Elements[0][2] = tx;
		Elements[1][0] = 0.0f;
		Elements[1][1] = 1.0f;
		Elements[1][2] = ty;
		Elements[2][0] = 0.0f;
		Elements[2][1] = 0.0f;
		Elements[2][2] = 1.0f;
		
			
	}
	
	void LoadScaling( float sx, float sy )
	{
		// scale translate
		// [sx,0 ,tx]
		// [0 ,sy,ty]
		
		Elements[0][0] = sx;
		Elements[0][1] = 0.0f;
		Elements[0][2] = 0.0f;
		Elements[1][0] = 0.0f;
		Elements[1][1] = sy;
		Elements[1][2] = 0.0f;
		Elements[2][0] = 0.0f;
		Elements[2][1] = 0.0f;
		Elements[2][2] = 1.0f;
		
	}
	
	void LoadRotation( int Degrees )
	{
		// rotation
		// [ca,-sa,0]
		// [sa, ca,0]
		
		float sa = sin( DEG2RAD(Degrees) );
		float ca = cos( DEG2RAD(Degrees) );
		
		Elements[0][0] = ca;
		Elements[0][1] = -sa;
		Elements[0][2] = 0.0f;
		Elements[1][0] = sa;
		Elements[1][1] = ca;
		Elements[1][2] = 0.0f;
		Elements[2][0] = 0.0f;
		Elements[2][1] = 0.0f;
		Elements[2][2] = 1.0f;
		
		
	}
	
	void Copy( const Matrix2D &Matrix )
	{
		for( int i = 0; i < 3; i++ )
		{
			for( int j = 0; j < 3; j++ )
			{
				Elements[i][j] = Matrix.Elements[i][j];
			}
		}
	}
	
	void Copy( const float Array[3][3] )
	{
		for( int i = 0; i < 3; i++ )
		{
			for( int j = 0; j < 3; j++ )
			{
				Elements[i][j] = Array[i][j];
			}
		}
	}
	
	void Multiply( const Matrix2D &Matrix )
	{
		// Combines 2 matrices this() and matrix()
		// ie. Result = matrix x this
		// Warning matrix multiplication is not commutative.
		// matrix x this != this x matrix
		
		float Result[3][3];
		for( int i = 0; i < 3; i++ )
		{
			for( int j = 0; j < 3; j++ )
			{
				Result[i][j] = 0;
				for( int k = 0; k < 3; k++ )
				{
					Result[i][j] = Result[i][j] + (Matrix.Elements[i][k] * Elements[k][j]);  
				}
			}
		}
	
		Copy( Result );
		
	}
	
	
	Vector2D TransformPoint( const Vector2D &P )
	{
		Vector2D Out;
		Out.x = (P.x * Elements[0][0]) +  
			    (P.y * Elements[0][1]) + 
			    Elements[0][2];
	
		Out.y = (P.x * Elements[1][0]) +  
		        (P.y * Elements[1][1]) + 
			    Elements[1][2];
	
		return Out;
	}
	
	void Rotate( int Degrees )
	{
		Matrix2D M2;
		
		M2.LoadRotation( Degrees );
		
		this->Multiply( M2 );
		
	}
	
	void Translate( float tx, float ty )
	{
		Matrix2D M2;
		
		M2.LoadTranslation( tx, ty );
		
		this->Multiply( M2 );
		
	}
	
	void Scale( float sx, float sy )
	{
		Matrix2D M2;
		
		M2.LoadScaling( sx, sy );
		
		this->Multiply( M2 );
		
	}
	
private:

	float Elements[3][3];		// [x][y]
	
};

#endif // MATRIX2D_H
