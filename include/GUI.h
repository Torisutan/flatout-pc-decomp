// The menu and its script interface.
// File name: string - "GUI" 0x66195c is the name under which 0x461690 registers the class for Lua.
#ifndef GUI_H
#define GUI_H

#include "LuaObject.h"
#include "LuaScript.h"
#include "File.h"
#include "GameString.h"
#include "Timer.h"
#include <windows.h>
#include <string>

enum
{
	MAX_CONTROLLERS = 4		// name: inferred - number of flags cleared in 0x4641d0
};

class Menu;
class MenuScene;
class VideoPlayer;

// name: inferred - owner of a film: 0x43cfa0 makes the player when it constructs this member of the GUI, 0x43d030 calls the destructor
class Video
{
public:
	~Video();
	int Open(const char *fileName, int unk);
	void CloseFile();

	VideoPlayer *m_player;	// +0x00
};

// name: inferred - the picture behind the menu, LoadBackground 0x463ce0 fills and clears it
class Background
{
public:
	void Load(const char *name);	// 0x0045fe80
	void Clear()
	{
		m_file.Close();
		m_unk0 = 0;
		m_unk4 = 0;
		m_unk24 = 0;
	}

	int m_unk0;						// +0x00
	int m_unk4;						// +0x04
	int m_unk8[7];					// +0x08
	int m_unk24;					// +0x24
	int m_unk28[18];				// +0x28
	File m_file;					// +0x70
	int m_unk98[5];					// +0x98
};

// name: string - "GUI" 0x66195c, registered in 0x461690
// Incomplete: only members used by written functions have names.
class GUI : public ScriptObject<GUI>
{
public:
	static const char *s_className;	// 0x006c525c

	void Register();		// 0x00461690
	void InitMenuLoop();
	void DeinitMenuLoop();			// 0x00462010
	int MenuLoop();					// 0x00462930
	int MenuLoopIngame();			// 0x00463180
	void LoadResources();			// 0x00462150
	void FreeResources();			// 0x00462460
	int ConfirmationDialog(const wchar_t *text);	// 0x00463250
	void CheckDisconnect();
	void PlayCredits();				// 0x00457a10
	void ResetMenuTimer();
	void ShowMessage(const wchar_t *text, float time)
	{
		m_unk114 = 1;
		m_inMessageDialog = 1;
		m_message = text;
		m_messageEndTime = m_unk18 + time;
	}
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

	int m_unk0;						// +0x000
	void *m_unk4;					// +0x004
	void *m_unk8;					// +0x008
	int m_unkC;						// +0x00C
	String *m_unk10;				// +0x010
	int m_unk14;					// +0x014
	float m_unk18;					// +0x018
	int m_unk1C;					// +0x01C
	Timer m_timer;					// +0x020
	Menu *m_menu;					// +0x040
	int m_videoPlaying;				// +0x044
	Video m_video;					// +0x048
	int m_renderScene;				// +0x04C
	MenuScene *m_menuScene;			// +0x050
	Background m_background;		// +0x054
	int m_unk100;					// +0x100
	int m_unk104[2];				// +0x104
	float m_messageEndTime;			// +0x10C
	int m_inMessageDialog;			// +0x110
	int m_unk114;					// +0x114
	int m_unk118;					// +0x118
	int m_unk11C[2];				// +0x11C
	int m_checkDisconnect;			// +0x124
	int m_unk128;					// +0x128
	int m_disconnected;				// +0x12C, the controller of the menu is gone
	WideString m_message;			// +0x130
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
int UpdateWindows();	// 0x00462900
int GetControllerFeedback(lua_State *L);
int GetControllerName(lua_State *L);
int GetControllerGuid(lua_State *L);
int LoadActionMap(lua_State *L);
int SaveActionMap(lua_State *L);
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
