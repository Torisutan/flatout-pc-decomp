// Window with a keyboard of letters for players without a real one.
// File name: string - "VirtualKeyboard" 0x665208 is the class name of the scripts.
#ifndef VIRTUALKEYBOARD_H
#define VIRTUALKEYBOARD_H

#include "Window.h"

enum
{
	WINDOW_VIRTUALKEYBOARD = 0x0E,	// name: inferred - passed to the base constructor in 0x4d9f60
	KEYBOARD_ROWS = 4,			// name: inferred - 0x4da060 stores it at +0x420
	KEYBOARD_COLUMNS = 15,		// name: inferred - 0x4da060 stores it at +0x424
	MAX_KEYBOARD_TEXT = 8		// name: inferred - 0x4da3b0 adds no more characters after it
};

// name: inferred - what 0x4da3b0 does for the codes that are no characters
enum KeyboardKeyCode
{
	KEY_NONE = 0,
	KEY_LETTERS = 0x1002,	// 0x4daaa0
	KEY_ACCENTS = 0x1003,	// 0x4dba90
	KEY_DELETE = 0x1006,	// takes the last character away
	KEY_SPACE = 0x1007,
	KEY_DONE = 0x1008		// sends "onAction"
};

// name: inferred - +0x3FC, the lists of letters 0x4daaa0 and 0x4dba90 set it
enum KeyboardLayout
{
	LAYOUT_LETTERS = 0,
	LAYOUT_ACCENTS = 2	// its last row is empty
};

// name: inferred - one field of the grid, a wide key fills several with the same code
struct KeyboardKey
{
	int m_code;				// +0x00
	int m_width;			// +0x04, in fields
	const wchar_t *m_text;	// +0x08
};

// name: inferred - a text that 0x4da520 looks for after each new character
struct CheatCode
{
	const wchar_t *m_text;	// +0x00
	int m_used;				// +0x04
};

extern CheatCode g_cheatCodes[3];	// 0x00694370
extern const wchar_t *g_doneKeyText;		// 0x00694388
extern const wchar_t *g_deleteKeyText;		// 0x0069438c
extern const wchar_t *g_accentsKeyText;		// 0x00694390
extern const wchar_t *g_lettersKeyText;		// 0x00694394

extern const luaL_reg g_virtualKeyboardFunctions[];	// 0x0065b00c

// INSTANCE: FLATOUT 0x004d9fc0 ??_GVirtualKeyboard@@UAEPAXI@Z
// VTABLE: FLATOUT 0x00664fb0
// name: script - "VirtualKeyboard" 0x665208
class VirtualKeyboard : public Window
{
public:
	VirtualKeyboard(lua_State *L);		// 0x004d9f60
	virtual ~VirtualKeyboard() {}
	static const char *s_className;	// 0x006c52b8
	static int s_ownedByScripts;		// 0x00695e68
	static void Register(lua_State *L);

	virtual void AttachResource(Resource *resource);
	virtual void FreeResource(Resource *resource);
	virtual void Draw(unsigned int layer);
	virtual bool OnKeyPressed(int character, int key, int flags);
	virtual bool OnKeyReleased(int character, int key, int flags);
	virtual void OnInit();

	void HandleKey(int key);				// 0x004da200
	void PressKey(int column, int row);		// 0x004da3b0
	void CheckCheatCodes();					// 0x004da520
	void DrawKeys();						// 0x004da5b0
	void SetLetters();						// 0x004daaa0
	void SetAccents();						// 0x004dba90
	int GetPreviousColumn(int column) const;	// 0x004dca40
	int GetNextColumn(int column) const;	// 0x004dca90

	const KeyboardKey &GetKey(int row, int column) const { return m_keys[row][column]; }

	// name: inferred - the same stores for every key in 0x4daaa0 and 0x4dba90, row and column serve as the position;
	// the callers step on to the next column, but not after the last key of a row
	void SetKey(int code, const wchar_t *text, int width)
	{
		m_keys[m_row][m_column].m_code = code;
		m_keys[m_row][m_column].m_text = text;
		m_keys[m_row][m_column].m_width = width;
	}

	int m_unk128;				// +0x128
	KeyboardKey m_keys[KEYBOARD_ROWS][KEYBOARD_COLUMNS];	// +0x12C
	int m_layout;				// +0x3FC
	int m_unk400;				// +0x400
	int m_unk404;				// +0x404
	float m_time;				// +0x408, in seconds, for the blinking cursor
	int m_unk40C;				// +0x40C
	int m_length;				// +0x410, of the text
	int m_unk414;				// +0x414
	int m_row;					// +0x418
	int m_column;				// +0x41C
	int m_numRows;				// +0x420
	int m_numColumns;			// +0x424
	Resource *m_font;			// +0x428
	Resource *m_keyImage;		// +0x42C, "nappi"
	Resource *m_keyImageSelected;		// +0x430
	Resource *m_wideKeyImage;			// +0x434, "isonappi"
	Resource *m_wideKeyImageSelected;	// +0x438
	Resource *m_spaceImage;				// +0x43C
	Resource *m_spaceImageSelected;		// +0x440
	Resource *m_arrowImage;				// +0x444, "nuolinappi"
	Resource *m_arrowImageSelected;		// +0x448
	int m_unk44C[2];			// +0x44C
	Resource *m_nameImage;		// +0x454, "nimi", behind the text
	WideString m_text;			// +0x458
};

// INSTANCE: FLATOUT 0x004dcc70 ??$CreateObject@VVirtualKeyboard@@@@YAHPAUlua_State@@@Z
// INSTANCE: FLATOUT 0x004dcd80 ??$DestroyObject@VVirtualKeyboard@@@@YAHPAUlua_State@@@Z
// INSTANCE: FLATOUT 0x004dcae0 ?insert@?$basic_string@GU?$char_traits@G@std@@V?$HeapAllocator@G@@@std@@QAEAAV12@IPBGI@Z
// INSTANCE: FLATOUT 0x004dcdb0 ?insert@?$basic_string@GU?$char_traits@G@std@@V?$HeapAllocator@G@@@std@@QAEAAV12@IABV12@II@Z
// INSTANCE: FLATOUT 0x004dcf70 ?compare@?$basic_string@GU?$char_traits@G@std@@V?$HeapAllocator@G@@@std@@QBEHIIPBGI@Z


#endif
