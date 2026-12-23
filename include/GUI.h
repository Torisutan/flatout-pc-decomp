// The menu and its script interface.
// File name: string - "GUI" 0x66195c is the name under which 0x461690 registers the class for Lua.
#ifndef GUI_H
#define GUI_H

#include "LuaScript.h"
#include <windows.h>
#include <string>

enum
{
	MAX_CONTROLLERS = 4		// name: inferred - number of flags cleared in 0x4641d0
};

// name: inferred - measures the time between two calls in milliseconds, 0x4ef390 and 0x4ef2d0 work on the same layout
class Timer
{
public:
	void Reset()
	{
		if (s_frequency)
			QueryPerformanceCounter((LARGE_INTEGER *)&m_lastCount);
		else
			m_lastCount = timeGetTime();
		m_remainder = 0;
		m_time = 0;
		m_frameTime = 0;
		m_frameSeconds = 0.0f;
	}

	static unsigned __int64 s_frequency;	// 0x006c0090

	unsigned __int64 m_lastCount;	// +0x00
	unsigned __int64 m_remainder;	// +0x08
	unsigned int m_time;			// +0x10
	unsigned int m_frameTime;		// +0x14
	float m_frameSeconds;			// +0x18
};

// name: string - "GUI" 0x66195c, registered in 0x461690
// Incomplete: only members used by written functions have names.
class GUI
{
public:
	static const char *s_className;	// 0x006c525c

	void InitMenuLoop();
	void ResetMenuTimer();
	void StartFadeOff();
	void StartFadeOn();
	void SetRenderScene(bool render)
	{
		m_renderScene = render;
		m_unk100 = render;
	}
	void ResetAllowedControllers()
	{
		for (int i = 0; i < MAX_CONTROLLERS; i++)
			m_controllerAllowed[i] = 1;
	}
	void SetControllerAllowed(unsigned int controller, bool allowed) { m_controllerAllowed[controller - 1] = allowed; }	// scripts count from 1

	int m_unk0[6];					// +0x000
	float m_unk18;					// +0x018
	int m_unk1C;					// +0x01C
	Timer m_timer;					// +0x020
	int m_unk40;					// +0x040
	int m_videoPlaying;				// +0x044
	int m_unk48;					// +0x048
	int m_renderScene;				// +0x04C
	int m_unk50[44];				// +0x050
	int m_unk100;					// +0x100
	int m_unk104[2];				// +0x104
	float m_messageEndTime;			// +0x10C
	int m_inMessageDialog;			// +0x110
	int m_unk114[4];				// +0x114
	int m_checkDisconnect;			// +0x124
	int m_unk128[2];				// +0x128
	std::wstring m_message;			// +0x130
	int m_unk14C;					// +0x14C
	float m_fadeSpeed;				// +0x150
	float m_fade;					// +0x154
	float m_fadeStart;				// +0x158
	float m_fadeTarget;				// +0x15C
	int m_fading;					// +0x160
	int m_unk164;					// +0x164
	int m_fadeOnRequested;			// +0x168
	int m_unk16C;					// +0x16C
	int m_backgroundVisible;		// +0x170
	std::string m_backgroundName;	// +0x174
	int m_unk190[40];				// +0x190
	int m_unk230;					// +0x230
	int m_showMusicInfo;			// +0x234
	unsigned int m_musicInfoTime;	// +0x238
	int m_controllerAllowed[MAX_CONTROLLERS];	// +0x23C
	int m_lastActiveController;		// +0x24C
	int m_menuController;			// +0x250
	unsigned int m_raceController;	// +0x254
};

// name: inferred - passed to luaL_openlib in 0x461690
extern const luaL_reg g_guiFunctions[];	// 0x00659a80

// name: inferred - functions of the Lua table "Input" that 0x461740 fills one by one
int GetControllerType(lua_State *L);
int GetNumControllers(lua_State *L);
int GetControllerFeedback(lua_State *L);
int GetButtonName(lua_State *L);
int RemapBegin(lua_State *L);
int Remap(lua_State *L);
int RemapEnd(lua_State *L);
int GetSensitivity(lua_State *L);
int SetSensitivity(lua_State *L);
int GetDeadZone(lua_State *L);
int SetDeadZone(lua_State *L);
int ResetActionMap(lua_State *L);

#endif
