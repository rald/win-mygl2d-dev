/******************************************************************************
*******************************************************************************

	CONVEX WARS
	
	Global Manager Class
	 
	Relminator 2012
	Richard Eric M. Lope BSN RN

	http://rel.phatcode.net


*******************************************************************************
******************************************************************************/

#ifndef GLOBALMANAGER_H
#define GLOBALMANAGER_H

class GlobalManager 
{

	static GlobalManager* ms_instance;

public:
	static GlobalManager* Instance();
	static void Release();

	void Init();
	void SetScreenDimensions( int width, int height );
	
	inline int GetScreenWidth() const
	{
		return ScreenWidth;
	}
	
	inline int GetScreenHeight() const 
	{
		return ScreenHeight;
	}
	
private:
	GlobalManager();
	~GlobalManager();

	int ScreenWidth;
	int ScreenHeight;
	
};

#endif // GLOBALMANAGER_H
