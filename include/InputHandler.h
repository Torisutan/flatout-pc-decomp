// Window class that hands keys to a script, with the script function that asks for connected controllers.
// File name: script - "InputHandler" 0x666568 is the name under which 0x4ea010 registers the class.
#ifndef INPUTHANDLER_H
#define INPUTHANDLER_H

#include "Window.h"

// name: script - values of the table "KeyCodes" that 0x4ea010 fills
enum KeyCode
{
	BUTTON_A = 0,
	BUTTON_B = 1,
	BUTTON_X = 2,
	BUTTON_Y = 3,
	BUTTON_EXTRA1 = 4,
	BUTTON_EXTRA2 = 5,
	BUTTON_EXTRA3 = 6,
	BUTTON_EXTRA4 = 7,
	BUTTON_START = 8,
	BUTTON_SELECT = 9,
	BUTTON_UP = 10,
	BUTTON_DOWN = 11,
	BUTTON_LEFT = 12,
	BUTTON_RIGHT = 13,
	BUTTON_DIGITAL_UP = 14,
	BUTTON_DIGITAL_DOWN = 15,
	BUTTON_DIGITAL_LEFT = 16,
	BUTTON_DIGITAL_RIGHT = 17,
	BUTTON_LEFT_TRIGGER = 18,
	BUTTON_RIGHT_TRIGGER = 19
};

enum
{
	MAX_QUEUED_KEYS = 16	// name: inferred - 0x4ea3c0 starts again at 0 there
};

// INSTANCE: FLATOUT 0x004ea390 ??_GInputHandler@@UAEPAXI@Z
// VTABLE: FLATOUT 0x00666320
// name: script - "InputHandler" 0x666568
class InputHandler : public Window
{
public:
	InputHandler(lua_State *L);		// 0x004ea340
	virtual ~InputHandler() {}	// evidence: the exe stores the table of this class first, as only a declared destructor does
	static const char *s_className;	// 0x006c52d8
	static int s_ownedByScripts;	// 0x00695e80
	static void Register(lua_State *L);

	virtual bool OnKeyPressed(int character, int key, int flags);
	virtual bool OnKeyReleased(int character, int key, int flags);
	virtual void CallScript(const char *function, int unk);

	KeyInput m_keys[MAX_QUEUED_KEYS];	// +0x128
	int m_nextKey;						// +0x1E8

	// called by scripts
	static int IsControllerConnected(lua_State *L);
};

extern const luaL_reg g_inputHandlerFunctions[];	// 0x0065d230

#endif
