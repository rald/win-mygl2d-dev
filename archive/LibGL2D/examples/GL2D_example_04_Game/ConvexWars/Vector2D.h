/******************************************************************************
*******************************************************************************

	CONVEX WARS
	
	Vector2D Class
	 
	Relminator 2012
	Richard Eric M. Lope BSN RN

	http://rel.phatcode.net


*******************************************************************************
******************************************************************************/
#ifndef VECTOR2D_H
#define VECTOR2D_H

#include <cmath>


class Vector2D 
{

public:
	union
	{
		struct
		{
			float x;
			float y;
		};
		float v[2];
	};
	
	// ***************************** Constructors *****************************
	inline Vector2D(){};
	inline Vector2D( float a ) : x(a), y(a) {};
	inline Vector2D( float a, float b ) : x(a), y(b) {};
	inline Vector2D( const Vector2D &v ) : x(v.x), y(v.y) {};
	inline Vector2D( const float *va ) :  x(va[0]), y(va[1]) {};
	
	// Destructor
	inline ~Vector2D(){};

	// ***************************** Operators *****************************
	
	// Assignments
	inline const Vector2D &operator = ( const Vector2D &v )
	{
		x = v.x;
		y = v.y;
		return *this;
	}
	
	inline const Vector2D &operator = ( const float s )
	{
		x = s;
		y = s;
		return *this;
	}
	
	inline Vector2D &operator *= ( const float s )	
	{ 
		x *= s; 
		y *= s;
		return *this;
	}
	
	inline Vector2D &operator /= ( const float s )
	{ 
		x /= s; 
		y /= s;
		return *this;
	}

	inline Vector2D &operator += ( const Vector2D &v )
	{ 
		x += v.x;	
		y += v.y;
		return *this; 
	}

	inline Vector2D &operator -= ( const Vector2D &v )
	{ 
		x -= v.x;	
		y -= v.y;
		return *this;	
	}
	
	// Arithmetic
	
	inline float operator % ( const Vector2D &v ) const   // Dot
	{
		return ( x * v.x + y * v.y );
	}
	
	inline Vector2D operator ^ ( const Vector2D &v ) const   // Cross
	{
		return Vector2D( (x * v.y) - (y * v.x) );
	}
	
	inline Vector2D operator * ( float  s ) const	
	{	
		return Vector2D( x*s, y*s ); 
	}
	
	inline Vector2D operator * ( const Vector2D &v ) const	
	{	
		return Vector2D( x * v.x, y * v.y ); 
	}
	
	inline Vector2D operator / ( float  s ) const	
	{	
		return Vector2D( x / s, y / s ); 
	}
	
	inline Vector2D operator / ( const Vector2D &v ) const	
	{	
		return Vector2D( x / v.x, y / v.y ); 
	}
	
	inline Vector2D operator + ( const Vector2D &v ) const	
	{	
		return Vector2D( x + v.x, y + v.y ); 
	}
		
	inline Vector2D operator - ( const Vector2D &v ) const	
	{	
		return Vector2D( x - v.x, y - v.y ); 
	}

	
	// Logical
	inline bool operator != (const Vector2D &v) const
	{
		const float	Epsilon = 0.0001f;

		if ((fabs(v.x - x) > Epsilon) || (fabs(v.y - y) > Epsilon) )
		{
			return true;
		}

		return false;
	}
	
	inline bool	operator == (const Vector2D &v) const 
	{ 
		return !( (*this) != v );
	}
	
	//unary
	inline Vector2D operator - () const 
	{
		return Vector2D( -x, -y );
	}
	
	inline Vector2D operator + () const 
	{
		return *this;
	}
	
	// ***************************** Methods *****************************
	inline float Dot( const Vector2D &v ) const
	{
		return ( x * v.x + y * v.y );
	}
	
	inline Vector2D Cross( const Vector2D &v ) const
	{
		return Vector2D( (x * v.y) - (y * v.x) );
	}
	
	inline float Magnitude() const
	{
		return  sqrtf( x * x + y * y );
	}
	
	inline float MagnitudeSquared() const
	{
		return  ( x * x + y * y );
	}
	
	inline float Normalize() 
	{
		const float	Epsilon = 0.0001f;
		
		float Length = Magnitude();
		
		if( Length <= Epsilon ) return 0.0f;
		
		float InvMag = 1 / (float)Length; 
		x *= InvMag;
		y *= InvMag;
	
		return Length;
	}
	
	inline void Scale( float s ) 
	{
		x *= s;
		y *= s;
	}
	
	inline Vector2D GetNormal( bool side = true ) const
	{
		return ( side == false ) ?  Vector2D( -y, x ) : Vector2D( y, -x );
	}
	
	inline float AngleBetween( const Vector2D &v ) const
	{
		return (float)atan2( v.y - y, v.x - x);
	}
	
	inline Vector2D Reflect( const Vector2D &n ) const
	{
		// Assumes normal(n) is normalized
		// -2 * (V dot N) * N + V
		
		// Or
		// -2 * (V dot N)/|N| *N + V
		
		return (n * -2.0f * Dot( n )) + v;
	
	}
	
	inline Vector2D Random( float MaxX, float MaxY )
	{
		return Vector2D( Util::Random(MaxX), Util::Random(MaxY) );
	}
	
	inline Vector2D Random( float MinX, float MinY, float MaxX, float MaxY )
	{
		return Vector2D( Util::Random(MinX, MaxX), Util::Random(MinY, MaxY) );
	}
	
	
	
	

};

// ***************************** Misc *****************************

namespace UtilVector2D
{

inline float Dot( const Vector2D &a, const Vector2D &b )
{
	return a % b;
}


inline Vector2D Cross( const Vector2D &a, const Vector2D &b )
{ 
	return a ^ b; 
}

inline Vector2D Normalize( Vector2D &v )
{ 
	return v.Normalize(); 
}

inline const float Distance( const Vector2D &a, const Vector2D &b )
{
	Vector2D D( a - b );
	return D.Magnitude();
}

inline float Magnitude( const Vector2D &v )
{
	return  sqrt( v.x * v.x + v.y * v.y );
}

inline float MagnitudeSquared( const Vector2D &v )
{
	return  ( v.x * v.x + v.y * v.y );
}

inline float AngleBetween( const Vector2D &v1, const Vector2D &v2 )
{
	return (float)atan2( v2.y - v1.y, v2.x - v1.x);
}
	
inline Vector2D GetNormal( const Vector2D &v1, const Vector2D &v2, bool side = false )
{
	Vector2D v( v2 - v1 );
	return ( side == false ) ?  Vector2D( -v.y, v.x ) : Vector2D( v.y, -v.x );
}


inline Vector2D Projection( const Vector2D &u, const Vector2D &v )
{
	return u * ( Dot( u, v ) / Dot( u, u ) ) ;
}

inline Vector2D Reflect( const Vector2D &v, const Vector2D &n )
{
	// N(n) is line normal V(v) gett reflected to
	// Assumes normal(n) is normalized
    // -2 * (V dot N) * N + V
	
	// Or
	// -2 * (V dot N)/|N| *N + V
	
	return v + (n * -2.0f * Dot( v, n ));
	
}

inline Vector2D Reflect( float x1, float y1, float x2, float y2, const Vector2D &v )
{
	Vector2D n = Vector2D( (y2 - y1), -(x2 - x1) );
	n.Normalize();
	return Vector2D( v +  n * ( v.Dot(n) * -2.0f) );
}

inline Vector2D GetMidPoint( const Vector2D &a, const Vector2D &b )
{
	return Vector2D( (a + b) / 2.0f );
}

inline Vector2D GetMidPoint( float x1, float y1, float x2, float y2 )
{
	return Vector2D( x1 + (x2-x1)/2.0f, y1 + (y2-y1)/2.0f );
}

inline Vector2D Random( float MaxX, float MaxY )
{
	return Vector2D( Util::Random(MaxX), Util::Random(MaxY) );
}

inline Vector2D Random( float MinX, float MinY, float MaxX, float MaxY )
{
	return Vector2D( Util::Random(MinX, MaxX), Util::Random(MinY, MaxY) );
}

}   // end namespace

#endif // VECTOR2D_H
