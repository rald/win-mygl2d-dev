/******************************************************************************
*******************************************************************************

	CONVEX WARS
	
	KeyBoard Class
	 
	Relminator 2012
	Richard Eric M. Lope BSN RN

	http://rel.phatcode.net


*******************************************************************************
******************************************************************************/
#include "libraries/include/GL/glfw.h"

#ifndef KEYBOARD_H
#define KEYBOARD_H

const bool PRESSED = true; 
const bool NOT_PRESSED = false; 

const int MIN_IDX = 0;
const int MAX_IDX = 511;

class Keyboard 
{

public:
	Keyboard();
	~Keyboard();
	
	inline bool IsHeld( int idx ) const
	{
		return glfwGetKey( idx );
	}
	
	inline bool IsPressed( int idx )
	{
		idx = ( idx & MAX_IDX );
		Button_KP[idx] = Button_KC[idx]; 
		Button_KC[idx] = glfwGetKey( idx );
		
		return ( Button_KC[idx] != 0 ) && ( Button_KP[idx] == 0 ) ? idx : NOT_PRESSED;
			
	}
	
private:

	
	int Button_KP[512];   	// Pressed key
	int Button_KC[512];	 	// Current key
	
};

#endif // KEYBOARD_H
