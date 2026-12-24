// The menu and its script interface.
// File name: string - "GUI" 0x66195c is the name under which 0x461690 registers the class for Lua.
#ifndef GUI_H
#define GUI_H

#include "LuaObject.h"
#include "LuaScript.h"
#include "Controller.h"
#include "File.h"
#include "FullScreenImage.h"
#include "GameString.h"
#include "IndexList.h"
#include "Material.h"
#include "Timer.h"
#include <windows.h>
#include <string>

enum
{
	MUSIC_INFO_DURATION = 5000,	// name: inferred - milliseconds, 0x462930
	MAX_CONTROLLERS = 4		// name: inferred - number of flags cleared in 0x4641d0
};

class LoadingScreen;
class Menu;
class MenuScene;
class RenderDevice;
class VideoPlayer;

// name: inferred - owner of a film: 0x43cfa0 makes the player when it constructs this member of the GUI, 0x43d030 calls the destructor
class Video
{
public:
	Video();	// in VideoPlayer.h
	~Video();
	int Open(const char *fileName, int unk);
	void CloseFile();

	VideoPlayer *m_player;	// +0x00
};

enum
{
	NUM_BACKGROUND_IMAGES = 2,				// name: inferred - 0x45fda0 makes two
	BACKGROUND_BUFFER_SIZE = 0x130000		// name: inferred - room for one file, 0x45fda0
};

// name: inferred - values of Background::m_state and m_fileState, 0x45fe80 and 0x45ff50 set them
enum BackgroundState
{
	BACKGROUND_NONE = 0,
	BACKGROUND_LOADING = 1,
	BACKGROUND_LOADED = 2
};

// name: inferred - a picture that stays in memory with the name of its file
struct BackgroundImage
{
	BackgroundImage() : m_image(NULL) {}
	~BackgroundImage()
	{
		delete m_image;
		m_image = NULL;
	}

	String m_name;					// +0x00
	FullScreenImage *m_image;		// +0x1C
};

// name: inferred - the picture behind the menu, LoadBackground 0x463ce0 fills and clears it
class Background
{
public:
	Background();					// 0x0045fba0
	~Background();					// 0x0045fc50
	void Init();					// 0x0045fda0
	void Release();					// 0x0045fdf0
	int FindImage(const char *name) const;	// 0x0045fe40
	void Load(const char *name);	// 0x0045fe80
	void Update();					// 0x0045ff50
	FullScreenImage *TakeImage();	// 0x0045ffb0
	void Clear()
	{
		m_file.Close();
		m_state = BACKGROUND_NONE;
		m_fileState = BACKGROUND_NONE;
		m_unk24 = 0;
	}

	int m_state;					// +0x00
	int m_fileState;				// +0x04, stays 0 when the picture is still in memory
	String m_fileName;				// +0x08
	int m_unk24;					// +0x24
	void *m_buffer;					// +0x28
	BackgroundImage m_images[NUM_BACKGROUND_IMAGES];	// +0x2C
	int m_current;					// +0x6C
	File m_file;					// +0x70
	IndexList m_order;				// +0x98, the picture used last is at the end
};

// name: string - "GUI" 0x66195c, registered in 0x461690
// Incomplete: only members used by written functions have names.
// The constructor and the destructor are made by the compiler: all they do is to construct and destroy the members.
// INSTANCE: FLATOUT 0x0043cfa0 ??0GUI@@QAE@XZ
// INSTANCE: FLATOUT 0x0043d030 ??1GUI@@QAE@XZ
class GUI : public ScriptObject<GUI>
{
public:
	static const char *s_className;	// 0x006c525c
	static unsigned int s_restTime;	// 0x006c0004, name: inferred - the menu makes steps of 10 milliseconds and keeps the rest
	static RenderDevice *s_lostDevice;	// 0x006c0008

	void Register();		// 0x00461690
	void InitMenuLoop();
	void DeinitMenuLoop();			// 0x00462010
	int MenuLoop();					// 0x00462930
	int MenuLoopIngame();			// 0x00463180
	int HandleInput();				// 0x00462560
	void DrawDisconnected(int controller);	// 0x00462fb0
	void DrawDarkScreen();			// 0x004637e0
	void DrawMessage();				// 0x004638a0
	void DrawMusicInfo(int time, int duration);	// 0x00464bf0
	void LoadCredits();				// 0x004576f0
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
	// name: inferred - buttons of the chosen controller, of all controllers when none is chosen. Expanded in 0x462560.
	int IsMenuActionPressed(int action) const
	{
		if (m_menuController)
			return g_controllerManager->m_controllers[m_menuController - 1]->IsMenuActionPressed(action);
		return g_controllerManager->IsMenuActionPressed(action);
	}
	void SetRenderScene(unsigned int render)
	{
		m_renderScene = render != 0;
		m_unk100 = render != 0;
	}
	void ResetAllowedControllers()
	{
		for (int i = 0; i < MAX_CONTROLLERS; i++)
			m_controllerAllowed[i] = 1;
	}
	void SetControllerAllowed(unsigned int controller, bool allowed) { m_controllerAllowed[controller - 1] = allowed; }	// scripts count from 1

	int m_unk0;						// +0x000
	wchar_t *m_creditsText;			// +0x004, name: string - "data/language/credits.txt"
	wchar_t **m_creditsLines;		// +0x008
	int m_numCreditsLines;			// +0x00C
	String *m_creditsPictures;		// +0x010, name: string - "Pictures" in data/menu/credits.bed
	int m_numCreditsPictures;		// +0x014
	float m_unk18;					// +0x018
	int m_unk1C;					// +0x01C
	Timer m_timer;					// +0x020
	Menu *m_menu;					// +0x040
	int m_videoPlaying;				// +0x044
	Video m_video;					// +0x048
	int m_renderScene;				// +0x04C
	MenuScene *m_menuScene;			// +0x050
	Background m_background;		// +0x054
	Material *m_emptyMaterial;		// +0x0FC, "menuempty"
	int m_unk100;					// +0x100
	int m_unk104[2];				// +0x104
	float m_messageEndTime;			// +0x10C
	int m_inMessageDialog;			// +0x110
	int m_unk114;					// +0x114
	int m_unk118;					// +0x118
	int m_unk11C;					// +0x11C
	int m_unk120;					// +0x120
	int m_checkDisconnect;			// +0x124
	int m_unk128;					// +0x128
	int m_disconnected;				// +0x12C, the controller of the menu is gone
	WideString m_message;			// +0x130
	int m_unk14C;					// +0x14C
	float m_fadeTime;				// +0x150, name: inferred - grows by the time of the frame, a fade takes 0.3 seconds
	float m_fade;					// +0x154
	float m_fadeStart;				// +0x158
	float m_fadeTarget;				// +0x15C
	int m_fading;					// +0x160
	float m_unk164;					// +0x164
	int m_fadeOnRequested;			// +0x168
	FullScreenImage *m_backgroundImage;	// +0x16C
	int m_backgroundVisible;		// +0x170
	String m_backgroundName;		// +0x174
	Material m_musicBar;			// +0x190, "data/global/overlay/musicbar.tga"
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
extern int g_unk695948;	// 0x00695948, only GUI::LoadResources writes it, always 0

// name: inferred - number of line ends in a text, expanded in 0x463250
inline int CountLines(const wchar_t *text)
{
	int lines = 0;
	while (*text)
	{
		int length = 0;
		while (text[length] != L'\n' && text[length])
			length++;
		if (text[length] == L'\n')
			lines++;
		if (!text[length])
			break;
		text += length + 1;
	}
	return lines;
}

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
