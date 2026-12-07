/******************************************************************************
*******************************************************************************

	CONVEX WARS
	
	Utility Funks and Macros
	 
	Relminator 2012
	Richard Eric M. Lope BSN RN

	http://rel.phatcode.net


*******************************************************************************
******************************************************************************/

#include "Util.h"

namespace Util
{

float GetDeltaTime( float &FPS, float TimerInSeconds )
{
	
	// vars to be used in calculating FPS
	static float FramesPerSecond = 0.0;
	static float PreviousTime = 0.0; 
	
	// var to save our last time for comparing 
	static float OldTime = 0.0;

	// Get the current time in seconds
	float CurrentTime = TimerInSeconds;             
	
	// Time interval between frames
	float ElapsedTime = CurrentTime - OldTime;
	
	
	// Save the current time for comparing the next frame time
	OldTime = CurrentTime;
	
	// Increase the frame counter
	FramesPerSecond += 1;
	
	// Calculate FPS
	if( (CurrentTime - PreviousTime) > 1.0f  )
	{
	 
		// Save old_time
	    PreviousTime = CurrentTime;

		// duh?		
		FPS = FramesPerSecond;
		
		// Reset the frames counter since 1 second has already elapsed
	   FramesPerSecond = 0;
	}  
	
	return ElapsedTime;
	
}


}   // end namespace

