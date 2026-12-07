/******************************************************************************
*******************************************************************************

	CONVEX WARS
	
	Vector3D Class
	 
	Relminator 2012
	Richard Eric M. Lope BSN RN

	http://rel.phatcode.net


*******************************************************************************
******************************************************************************/

#ifndef VECTOR3D_H
#define VECTOR3D_H

#include <math.h>

class Vector3D 
{

public:
	union
	{
		struct
		{
			float x;
			float y;
			float z;
		};
		float v[3];
	};
	
	// Constructors
	inline Vector3D(){};
	inline Vector3D( float a ) : x(a), y(a), z(a) {};
	inline Vector3D( float a, float b, float c ) : x(a), y(b), z(c) {};
	inline Vector3D( const Vector3D &v ) : x(v.x), y(v.y), z(v.z) {};
	inline Vector3D( const float *va ) :  x(va[0]), y(va[1]), z(va[2]) {};
	
	// Destructor
	inline ~Vector3D(){};

	// Operators
	
	// Assignments
	inline const Vector3D &operator = ( const Vector3D &v )
	{
		x = v.x;
		y = v.y;
		z = v.z;
		return *this;
	}
	
	inline const Vector3D &operator = ( const float s )
	{
		x = s;
		y = s;
		z = s;
		return *this;
	}
	
	inline Vector3D &operator *= ( const float s )	
	{ 
		x *= s; 
		y *= s;
		z *= s;
		return *this;
	}
	
	inline Vector3D &operator /= ( const float s )
	{ 
		x /= s; 
		y /= s;
		z /= s;
		return *this;
	}

	inline Vector3D &operator += ( const Vector3D &v )
	{ 
		x += v.x;	
		y += v.y;
		z += v.z;
		return *this; 
	}

	inline Vector3D &operator -= ( const Vector3D &v )
	{ 
		x -= v.x;	
		y -= v.y;
		z -= v.z;
		return *this;	
	}
	
	// Arithmetic
	
	inline float operator % ( const Vector3D &v ) const   // Dot
	{
		return ( x * v.x + y * v.y + z * v.z );
	}
	
	inline Vector3D operator ^ ( const Vector3D &v ) const   // Cross
	{
		return Vector3D( y*v.z - z*v.y, z*v.x - x*v.z, x*v.y - y*v.x);
	}
	
	inline Vector3D operator * ( float  s ) const	
	{	
		return Vector3D( x*s, y*s, z*s  ); 
	}
	
	inline Vector3D operator / ( float  s ) const	
	{	
		return Vector3D( x / s, y / s, z / s ); 
	}
	
	inline Vector3D operator + ( const Vector3D &v ) const	
	{	
		return Vector3D( x+ v.x, y + v.y, z + v.z ); 
	}
		
	inline Vector3D operator - ( const Vector3D &v ) const	
	{	
		return Vector3D( x - v.x, y - v.y, z - v.z ); 
	}

	
	// Logical
	inline bool operator != (const Vector3D &v) const
	{
		const float	Epsilon = 0.0001f;

		if ( (fabs(v.x - x) > Epsilon) || (fabs(v.y - y) > Epsilon)  || (fabs(v.z - z) > Epsilon) )
		{
			return true;
		}

		return false;
	}
	
	inline bool	operator == (const Vector3D &v) const 
	{ 
		return !( (*this) != v );
	}
	
	
	//unary
	inline Vector3D operator - () const 
	{
		return Vector3D( -x, -y, -z );
	}
	
	inline Vector3D operator + () const 
	{
		return *this;
	}
	

	// Methods
	inline float Dot( const Vector3D &v ) const
	{
		return ( x * v.x + y * v.y + z * v.z );
	}
	
	inline Vector3D Cross( const Vector3D &v ) const
	{
		return Vector3D( y*v.z - z*v.y, z*v.x - x*v.z, x*v.y - y*v.x);
	}
	
	inline float Magnitude() const
	{
		return  sqrt( x * x + y * y + z * z );
	}
	
	inline float MagnitudeSquared() const
	{
		return  ( x * x + y * y + z * z );
	}
	
	inline float Normalize() 
	{
		float Length = Magnitude();
		
		if (Length == 0.0f) return 0.0f;
		
		float InvMag = 1 / Length; 
		x *= InvMag;
		y *= InvMag;
		z *= InvMag;
		
		return Length;
	}
	
	inline void Scale( float s ) 
	{
		x *= s;
		y *= s;
		z *= s;
	}
	
	float ComputeTriangleNormal( const Vector3D &V0, const Vector3D &V1, const Vector3D &V2 )
	{
		Vector3D E = V1; E -= V0;
		Vector3D F = V2; F -= V1;

		(*this)  = E ^ F;
		
		return (*this).Normalize();
	}
	

};

#endif // VECTOR3D_H
