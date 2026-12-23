// The list of buttons that the menu scripts fill and walk through.
// File name: inferred ("Menu" is the name of the script class, 0x4df700).
#ifndef MENU_H
#define MENU_H

#include "LuaObject.h"
#include "Array.h"
#include "VectorMath.h"
#include "Window.h"
#include "LuaScript.h"

// name: inferred - "orientation" 0x665658 of the menu options, the constants "MENU_VERTICAL" and "MENU_HORIZONTAL" have these values
enum MenuOrientation
{
	MENU_HORIZONTAL = 0,
	MENU_VERTICAL = 1
};

// name: inferred - one entry of the script table "items" 0x665664
// INSTANCE: FLATOUT 0x004e1f50 ??0MenuItem@@QAE@ABU0@@Z
struct MenuItem
{
	int m_unk0;				// +0x00
	int m_unk4;				// +0x04
	int m_unk8;				// +0x08
	int m_unkC;				// +0x0C, 0x4dfa90 sets m_activeTime when it is set
	int m_unk10;			// +0x10
	Window *m_window;		// +0x14
	int m_distance;			// +0x18, from the active item
	float m_alpha;			// +0x1C, name: inferred - 0x4dfd30 puts it into the color of the window
	float m_resourceAlpha;	// +0x20, name: inferred - 0x4e0040 draws the resource with it
	int m_unk24[2];			// +0x24
	Vector2 m_position;		// +0x2C
	Vector2 m_moveStart;	// +0x34
	Vector2 m_moveEnd;		// +0x3C
	Vector2 m_size;			// +0x44
	Resource *m_resource;	// +0x4C
	float m_activeTime;		// +0x50, name: inferred - start of the blinking when the item became the active one
	int m_unk54;			// +0x54
	const wchar_t *m_text;	// +0x58
};

// name: string - "Menu" 0x661528
class Menu : public ScriptObject<Menu>
{
public:
	Menu();		// 0x004df700
	~Menu();	// 0x004df800

	void Reset();						// 0x004df860
	void SetActiveItem(int item);		// 0x004df990
	void PlaceItems();					// 0x004e02e0
	void Update(float time, float frameTime);	// 0x004dfa90
	void DrawItems();					// 0x004dfd30
	void DrawResources();				// 0x004e0040
	void DrawTitle();					// 0x004e0140
	void CallBackAction();				// 0x004e0b90
	void CallUpdateFunction(float time);	// 0x004e0fc0
	void CallItemAction();				// 0x004e1140
	void OnUp();						// 0x004e0500
	void OnDown();						// 0x004e0620
	void OnLeft();						// 0x004e0760
	void OnRight();						// 0x004e0960
	void CallDeinitFunction();			// 0x004e0c60
	void CallUpFunction();				// 0x004e0ce0
	void CallDownFunction();			// 0x004e0d70
	void CallButtonChangeFunction(int oldItem, int newItem);	// 0x004e0e00
	void CallInitFunction();			// 0x004e0ec0
	void CallPreinitFunction();			// 0x004e0f40
	void CallItemEnter();				// 0x004e1200
	void CallItemLeave();				// 0x004e12d0

	static const char *s_className;	// 0x006c52c0

	int m_unk0;						// +0x00
	int m_buttonsEnabled;			// +0x04
	int m_buttonChangeLocked;		// +0x08
	float m_time;					// +0x0C, the starts of the movements are copies of it
	int m_firstItem;				// +0x10
	int m_activeItem;				// +0x14
	float m_shownItem;				// +0x18, name: inferred - follows m_activeItem step by step in 0x4dfa90
	const char *m_name;				// +0x1C, global table of the script
	int m_unk20;					// +0x20
	int m_unk24;					// +0x24
	int m_unk28;					// +0x28
	float m_unk2C;					// +0x2C, time of the last change of the active item
	const wchar_t *m_title;			// +0x30
	const wchar_t *m_subTitle;		// +0x34
	int m_unk38;					// +0x38
	int m_unk3C;					// +0x3C
	Vector2 m_unk40;				// +0x40
	Vector2 m_unk48;				// +0x48
	Vector2 m_unk50;				// +0x50
	float m_titleAlpha;				// +0x58, name: inferred - 0x4e0140 draws the title and the subtitle with these
	float m_subTitleAlpha;			// +0x5C
	float m_unk60;					// +0x60, a time
	float m_unk64;					// +0x64, a time
	Font *m_font;					// +0x68, of the title
	Vector2 m_position;				// +0x6C
	Vector2 m_spacing;				// +0x74, between two items
	Vector2 m_defaultSpacing;		// +0x7C
	int m_orientation;				// +0x84
	Array<MenuItem> m_items;		// +0x88
	int m_unk94;					// +0x94
	Resource *m_buttonImage;		// +0x98
	Resource *m_background;			// +0x9C
};

extern const luaL_reg g_menuFunctions[];	// 0x0065d000

#endif
