/******************************************************************************
*******************************************************************************

	CONVEX WARS
	
	Utility Funks and Macros
	 
	Relminator 2012
	Richard Eric M. Lope BSN RN

	http://rel.phatcode.net


*******************************************************************************
******************************************************************************/

#ifndef UTIL_H
#define UTIL_H

#include <cstdlib>
#include <cmath>

namespace Util
{

#define SWAP(a, b) (((a) ^= (b)), ((b) ^= (a)), ((a) ^= (b)))

#define MAX(a,b) ((a)<(b)) ? (b) : (a)
#define MIN(a,b) ((a)<(b)) ? (a) : (b)

#define PI			( 3.14159265359f )
#define TWOPI		( PI * 2 )
#define DEG2RAD(a)	( PI/180.0f*(a) )
#define RAD2DEG(a)	( 180.0f/PI*(a) )


//--------------------------------------
//	
//--------------------------------------
float GetDeltaTime( float &FPS, float Timer );

//--------------------------------------
//	
//--------------------------------------
static inline float Random( float range )
{
	return range * (rand() / (float)RAND_MAX);
}

static inline int Random( int range )
{
	return range * (rand() / (float)RAND_MAX);
}


//--------------------------------------
//	
//--------------------------------------
static inline float Random( float min, float max )
{
	float range = fabs(min - max);
	return min + Random(range);
}

static inline int Random( int min, int max )
{
	int range = abs(min - max);
	return min + Random(range);
}

//--------------------------------------
//	
//--------------------------------------
static inline float Lerp( float start, float end, float t )
{
	
	float d = ( end - start );
	return ( start + ( d *t ) );
	
}


//--------------------------------------
//	
//--------------------------------------
static inline void Swap( float &a, float &b )
{
	float c = a;
	a = b;
	b = c;
}

static inline void Swap( int &a, int &b )
{
	int c = a;
	a = b;
	b = c;
}

//--------------------------------------
//	
//--------------------------------------
static inline float Clamp( float a, float min, float max )
{	
	return (a < min) ? min : (a > max) ? max : a;
}

static inline int Clamp( int a, int min, int max )
{	
	return (a < min) ? min : (a > max) ? max : a;
}

//--------------------------------------
//	
//--------------------------------------
static inline float Wrap( float a, float min, float max )
{
	return (a < min)? (a - min) + max : (a > max) ? (a - max) + min : a;
}

static inline int Wrap( int a, int min, int max )
{
	return (a < min)? (a - min) + max : (a > max) ? (a - max) + min : a;
}


//--------------------------------------
//	
//--------------------------------------
static inline float Min( float a, float b )
{
	 return (a < b) ? a : b;
}

static inline int Min( int a, int b )
{
	 return (a < b) ? a : b;
}

//--------------------------------------
//	
//--------------------------------------
static inline float Max( float a, float b )
{
	 return (a > b) ? a : b;
}

static inline int Max( int a, int b )
{
	 return (a > b) ? a : b;
}

//--------------------------------------
//	
//--------------------------------------
static inline float Sign( float a )
{
	 return ( a < 0.0f ) ? -1.0f : 1.0f;
}

static inline int Sign( int a )
{
	 return -( a < 0 );
}


//--------------------------------------
//	BIT OPS
//--------------------------------------
typedef unsigned char ubyte;

static inline bool BitIsSet( ubyte t, ubyte flag )
{
	if(t & flag)
		return true;
	return false;
}


static inline void BitSet( ubyte& a, ubyte flags )
{
	a |= flags;
}

static inline void BitClear( ubyte& a, ubyte flags )
{
	a &= ~flags;
}

static inline void BitClearAll( ubyte& a )
{
	a=(ubyte)0;
}

static inline void BitToggleAll( ubyte& a, ubyte flags )
{
	a^=flags;	
}

static inline bool BitIsOffAlL( ubyte a )
{
	if( a == ubyte(0) )
		return true;
	return false;
}

static inline bool BitIsOnAll( ubyte a )
{
	if(a == ~ubyte(0) )
		return true;
	return false;
}



}  // end namespace

#endif // UTIL_H
