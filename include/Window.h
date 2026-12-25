// Windows of the menu and their controls, with the interface that scripts use on them.
// File name: string - the script tables 0x65d058..0x65d350 register "Window", "Button", "ListBox" and others.
#ifndef WINDOW_H
#define WINDOW_H

#include "Color.h"
#include "Font.h"
#include "GameString.h"
#include "KeyInput.h"
#include "LuaObject.h"
#include "LuaTable.h"
#include "Memory.h"
#include "Phrases.h"
#include "Timer.h"
#include "VectorMath.h"
#include <deque>
#include <stdio.h>
#include <string>

class Window;
class Resource;
class FullScreenImage;
class WindowManager;

extern WindowManager *g_windowManager;	// 0x006c5248

// name: inferred - expanded in 0x4e26f0
inline float Min(float a, float b) { return a < b ? a : b; }

// name: inferred - +0xE4 of a window. 0x4e4450 copies the fields one by one, which shows their widths and signs.
struct WindowFlags
{
	int m_hasMouseOverText : 1;	// bit 0, set by SetMouseOverText 0x4e4f80
	int m_hasToolTip : 1;
	int m_borders : 1;
	int m_unk3 : 1;
	int m_callParentOnAction : 1;
	int m_drawBackgroundColor : 1;
	int m_sound : 1;			// bit 6, set by SetSound 0x4e54e0
	int m_unk7 : 1;
	int m_unk8 : 1;
	int m_unk9 : 1;
	int m_wordWrap : 1;
	unsigned int m_layer : 3;
	unsigned int m_titleCentering : 2;
};

// name: inferred - third argument of the base constructor 0x4e3070 in the constructors of the classes below
enum WindowType
{
	WINDOW_FRAME = 1,
	WINDOW_LIST = 2,
	WINDOW_BUTTON = 3,	// also passed by ColorButton 0x4ea8b0
	WINDOW_STATUSBAR = 4,
	WINDOW_CHECKBOX = 5,
	WINDOW_PROGRESSBAR = 7,
	WINDOW_EDITTEXT = 8,
	WINDOW_SLIDER = 9,
	WINDOW_STATICTEXT = 10,
	WINDOW_BUTTONGROUP = 11,
	WINDOW_MENUITEM = 12,
	WINDOW_LISTBOX = 15,
	WINDOW_INPUTHANDLER = 16
};

// name: inferred - first argument of SetProperty (slot 0xB4) in the script functions of these names
enum WindowProperty
{
	PROPERTY_MOUSE_OVER_TEXT = 0,
	PROPERTY_TOOL_TIP = 1,
	PROPERTY_BORDERS = 2,
	PROPERTY_CALL_PARENT_ON_ACTION = 4,
	PROPERTY_DRAW_BACKGROUND_COLOR = 5,
	PROPERTY_SOUND = 6,
	PROPERTY_LAYER = 7,
	PROPERTY_TITLE_CENTERING = 8
};

// name: inferred - type of an event, from the script functions that send them
enum WindowEventType
{
	EVENT_MOUSE_1 = 1,		// 1 to 5 go to the slots 0x64 to 0x74
	EVENT_MOUSE_2 = 2,
	EVENT_MOUSE_3 = 3,
	EVENT_MOUSE_4 = 4,
	EVENT_MOUSE_5 = 5,
	EVENT_KEY_PRESSED = 6,
	EVENT_KEY_RELEASED = 7,
	EVENT_EXECUTE_ACTION = 8,	// calls the script function "ExecuteAction" with the name of a window
	EVENT_CALL_AND_QUIT = 9,	// calls a script function with a text, then ends the menu
	EVENT_SET_CURSOR = 0x0A,	// the data is a resource
	EVENT_TOOL_TIP = 0x0B,		// the data is the text
	EVENT_STATUS_TEXT = 0x0C,	// the data is the text
	EVENT_QUIT_MENU = 0x0D,		// the data points to the result
	EVENT_CHILD_ACTION = 0x0E,
	EVENT_CALL_SCRIPT = 0x0F,	// the data is the name of a script function, for example "onChange"
	EVENT_SET_FOCUS = 0x10,
	EVENT_SHOW_WINDOW = 0x11,
	EVENT_HIDE_WINDOW = 0x12,
	EVENT_ATTACH_RESOURCE = 0x13,
	EVENT_FREE_RESOURCE = 0x14,
	EVENT_SOUND_1 = 0x15,		// both go to the sound callback of the window manager
	EVENT_SOUND_0 = 0x16
};

// name: inferred - the 12 bytes that 0x4de570 copies as one piece
union EventData
{
	struct
	{
		const void *m_data;	// +0x00, a resource or the name of a script function
		int m_unk4;			// +0x04
		int m_unk8;			// +0x08
	};
	KeyInput m_key;			// +0x00
	float m_position[2];	// +0x00, of the mouse
};

// INSTANCE: FLATOUT 0x004e5670 ??_GEvent@@UAEPAXI@Z
// VTABLE: FLATOUT 0x00665b0c
// name: inferred - queued by the window manager, most are taken from g_eventPool
class Event
{
public:
	Event()
	{
		m_unk14 = 0;
		m_window = NULL;
		m_type = 0;
	}
	virtual ~Event() {}

	EventData m_data;	// +0x04
	Window *m_window;	// +0x10
	int m_unk14;		// +0x14
	int m_type;			// +0x18
};

// name: script - "wmNewWindowStyle" 0x665b3c creates one, 0x4ddc80 looks for its name
struct WindowStyle
{
	WindowStyle(const char *name);	// 0x004e5b30
	~WindowStyle();					// 0x004e5c40
	void Draw(Window *window) const;	// 0x004e5ca0

	char *m_name;				// +0x00
	Color m_color;				// +0x04
	Color m_unk8;				// +0x08
	bool m_unkC;				// +0x0C
	Resource *m_images[9];		// +0x10, eight pieces of the border and the background
	bool m_unk34;				// +0x34
	Resource *m_unk38[8];		// +0x38
};


// INSTANCE: FLATOUT 0x004df660 ??_GWindowArea@@UAEPAXI@Z
// VTABLE: FLATOUT 0x0066528c
// name: inferred - part of every window at +0xCC, it has a virtual destructor of its own (table 0x66528c)
class WindowArea
{
public:
	WindowArea()
	{
		SetPosition(0.0f, 0.0f);
		SetSize(0.0f, 0.0f);
	}
	virtual ~WindowArea() {}

	int IsOutside(const WindowArea &other) const;

	// name: inferred - the middle of the area. 0x4e7d30 and 0x4e8a30 compare only x, but drop the unused y of both points from the FPU
	Vector2 GetCenter() const { return Vector2(m_size.x * 0.5f + m_position.x, m_size.y * 0.5f + m_position.y); }
	// name: inferred - both expanded in 0x4e5ca0, like the functions of the window with these names
	void SetPosition(float x, float y)
	{
		m_position.x = x;
		m_position.y = y;
	}
	void SetSize(float width, float height)
	{
		m_size.x = width;
		m_size.y = height;
	}

	Vector2 m_position;	// +0x04
	Vector2 m_size;		// +0x0C
};

// name: script - "BITMAP" and the others are constants for the types of resources, set in 0x4e2060; the prefix is ours
enum ResourceType
{
	RESOURCE_BITMAP = 0,
	RESOURCE_BITMAP_ACTIVE = 1,
	RESOURCE_BITMAP_INACTIVE = 2,
	RESOURCE_BITMAP_LARGE = 3,
	RESOURCE_COLOR = 4,
	RESOURCE_FONT = 6,
	RESOURCE_TEXTURE = 7,		// name: inferred - 0x4e23e0 makes an image of a texture that is already loaded
	RESOURCE_SUBBITMAP = 8
};

enum
{
	RESOURCE_LOADED = 3		// name: inferred - 0x4e23e0 leaves this value in Resource::m_loadState
};

void RegisterResourceTypes();	// 0x004e2060

// name: script - constants for SetTitleCentering, set in 0x4dd820
enum TitleCentering
{
	TITLE_CENTER_NONE = 0,
	TITLE_CENTER_X = 1,
	TITLE_CENTER_Y = 2,
	TITLE_CENTER_XY = 3
};

// name: inferred - called by UpdateMouseOver 0x4e39c0, returns whether the point is over the window
typedef bool (*MouseOverCallback)(const Vector2 &position, Window *window, void *data);

// name: inferred - called by Window::Draw 0x4e3cd0
typedef void (*DrawCallback)(Vector2 *position, Window *window, void *data);

inline Window **FindInList(const PointerList<Window *> &list, Window *const &window)
{
	Window **position;
	for (position = list.Begin(); position != list.End(); position++)
	{
		if (*position == window)
			break;
	}
	return position;
}

// INSTANCE: FLATOUT 0x004e3190 ??_GWindow@@UAEPAXI@Z
// VTABLE: FLATOUT 0x00665820
// name: script - the functions of table 0x65d058 are called on it, the class of the derived windows' base constructor 0x4e3070
class Window
{
public:
	// name: inferred - expanded in the constructor 0x4edc90: both calls go through the table there, which a constructor does not do in its own body
	void SetArea(const WindowArea &area)
	{
		SetPosition(area.m_position);
		SetSize(area.m_size);
	}
	virtual ~Window();	// slot 0x00
	virtual float GetWidth();	// slot 0x04
	virtual float GetHeight();	// slot 0x08
	virtual Vector2 GetScreenPosition();	// slot 0x0C
	virtual Vector2 GetPosition();	// slot 0x10
	virtual Vector2 GetSize();	// slot 0x14
	virtual void SetPosition(const Vector2 &position);	// slot 0x1C
	virtual void SetPosition(float x, float y);	// slot 0x18, 0x004eaf00
	virtual void SetSize(const Vector2 &size);	// slot 0x20
	virtual void SetSize(float width, float height);	// slot 0x24
	virtual void AddChild(Window *child);	// slot 0x28
	virtual void RemoveChild(Window *child);	// slot 0x2C
	virtual int HasChild(Window *child);	// slot 0x30
	virtual void RemoveAllChildren();	// slot 0x34
	virtual int Unk38() { return 0; }	// slot 0x38
	virtual int UpdateMouseOver(const Vector2 &position);	// slot 0x3C
	virtual void AttachResource(Resource *resource) {}	// slot 0x40
	virtual void FreeResource(Resource *resource) {}	// slot 0x44
	virtual int HandleEvent(Event *event, int unk);	// slot 0x48
	virtual int SendToChildren(Event *event, int unk);	// slot 0x4C
	virtual int DrawBackground(unsigned int layer);	// slot 0x50
	virtual void Draw(unsigned int layer);	// slot 0x54
	virtual void OnAction() {}	// slot 0x58
	virtual bool OnKeyPressed(int character, int key, int flags);	// slot 0x5C
	virtual bool OnKeyReleased(int character, int key, int flags) { return false; }	// slot 0x60
	virtual void OnMouse1(unsigned int x, unsigned int y) {}	// slot 0x64
	virtual void OnMouse2(unsigned int x, unsigned int y);	// slot 0x68
	virtual void OnMouse4(unsigned int x, unsigned int y) {}	// slot 0x6C
	virtual void OnMouse3(unsigned int x, unsigned int y) {}	// slot 0x70
	virtual void OnMouse5(unsigned int x, unsigned int y) {}	// slot 0x74
	virtual void OnFocus();	// slot 0x78
	virtual void OnFocusLost();	// slot 0x7C
	virtual void Show();	// slot 0x80
	virtual void Hide();	// slot 0x84
	virtual void OnChildAction(const void *child) {}	// slot 0x88
	virtual void OnSelected();	// slot 0x8C
	virtual void OnDeselected();	// slot 0x90
	virtual void OnInit();	// slot 0x94
	virtual void CallScript(const char *function, int unk);	// slot 0x98
	virtual void SetSelected(Window *child);	// slot 0x9C
	virtual void SetColor(const Color &color);	// slot 0xA0
	virtual void SetColors(const Color &color0, const Color &color1, const Color &color2, const Color &color3);	// slot 0xA4
	virtual void SetTitle(const wchar_t *title);	// slot 0xA8
	virtual void SetToolTip(const char *text);	// slot 0xAC
	virtual void ResetFlags();	// slot 0xB0
	virtual void SetProperty(int property, int value);	// slot 0xB4
	virtual int GetProperty(int property);	// slot 0xB8
	virtual void SetCallback0(MouseOverCallback callback, void *data);	// slot 0xBC
	virtual void SetCallback1(MouseOverCallback callback, void *data);	// slot 0xC0
	virtual void SetMouseOverCallback(MouseOverCallback callback, void *data);	// slot 0xC4
	virtual void SetDrawCallback(void *callback, void *data);	// slot 0xC8
	virtual void Init(lua_State *L);	// slot 0xCC
	virtual int SetField(const char *key, const LuaValue &value);	// slot 0xD0
	virtual int CreateClone(lua_State *L);	// slot 0xD4

	Window(WindowType type);	// 0x004e3070
	Window(int type);			// 0x004e31b0

	WindowArea GetArea() const;	// 0x004df630
	void CopyFlags(const WindowFlags &flags);	// 0x004e4450
	void SetFields(const LuaValue &table);		// 0x004e4590
	void DrawResource(Resource *resource, const Color *color, int stretch, float scaleX, float scaleY);	// 0x004e26f0
	void SetName(const char *name)
	{
		strcpy(m_name, name);
		m_nameHash = Crc32(m_name, strlen(m_name), NULL);
	}

	static unsigned int s_nextHandle;	// 0x006c0070

	int m_type;						// +0x04
	WideString m_title;			// +0x08
	String m_toolTip;			// +0x24
	String m_mouseOverText;	// +0x40
	Window *m_selected;				// +0x5C
	char m_name[64];				// +0x60
	unsigned int m_nameHash;		// +0xA0
	unsigned int m_handle;			// +0xA4
	int m_unkA8;					// +0xA8
	Color m_unkAC;					// +0xAC
	Color m_color;					// +0xB0
	int m_unkB4;					// +0xB4
	Color m_colors[4];				// +0xB8
	Window *m_parent;				// +0xC8
	WindowArea m_area;				// +0xCC
	int m_unkE0 : 1;				// first bit at +0xE0
	int m_visible : 1;
	int m_mouseOver : 1;
	int m_focused : 1;
	int m_isSelected : 1;
	int m_unkE0_5 : 1;
	WindowFlags m_flags;			// +0xE4
	WindowStyle *m_style;			// +0xE8
	int m_unkEC;					// +0xEC
	MouseOverCallback m_callback0;		// +0xF0
	MouseOverCallback m_mouseOverCallback;	// +0xF4
	DrawCallback m_drawCallback;	// +0xF8
	MouseOverCallback m_callback1;		// +0xFC
	void *m_callbackData0;			// +0x100
	void *m_callbackData1;			// +0x104
	void *m_mouseOverData;			// +0x108
	void *m_drawData;				// +0x10C
	PointerList<Window *> m_children;		// +0x110
	int m_unk11C[3];				// +0x11C

	// called by scripts
	static int Type(lua_State *L);
	static int SetDrawBackgroundColor(lua_State *L);
	static int SetColor(lua_State *L);
	static int GetColor(lua_State *L);
	static int SetFocus(lua_State *L);
	static int GetFocus(lua_State *L);
	static int SetTitle(lua_State *L);
	static int GetTitle(lua_State *L);
	static int SetToolTip(lua_State *L);
	static int SetMouseOverText(lua_State *L);
	static int SetTitleCentering(lua_State *L);
	static int SetSelected(lua_State *L);
	static int GetSelected(lua_State *L);
	static int IsSelected(lua_State *L);
	static int CallParentOnAction(lua_State *L);
	static int AttachResource(lua_State *L);
	static int FreeResource(lua_State *L);
	static int SetPosition(lua_State *L);
	static int SetSize(lua_State *L);
	static int ShowWindow(lua_State *L);
	static int HideWindow(lua_State *L);
	static int ShowBorders(lua_State *L);
	static int SetWindowStyle(lua_State *L);
	static int SetMouseOverCallback(lua_State *L);
	static int AddChild(lua_State *L);
	static int RemoveChild(lua_State *L);
	static int GetParent(lua_State *L);
	static int SetDrawCallback(lua_State *L);
	static int SetSound(lua_State *L);
	static int SetLayer(lua_State *L);
	static int Clone(lua_State *L);
	static int IsVisible(lua_State *L);
	static int GetHandle(lua_State *L);
};

// FUNCTION: FLATOUT 0x004dcff0
// name: inferred - the script function SetToolTip calls it
inline void Window::SetToolTip(const char *text)
{
	m_toolTip = text;
	m_flags.m_hasToolTip = true;
}

// FUNCTION: FLATOUT 0x004dd030
// name: inferred - the script function SetTitle calls it
inline void Window::SetTitle(const wchar_t *title)
{
	m_title = title;
}

// FUNCTION: FLATOUT 0x004dd060
// name: inferred - see OnFocus
inline void Window::OnFocusLost()
{
	m_focused = false;
}

// FUNCTION: FLATOUT 0x004dd070
// name: inferred - the window manager calls it for the window that gets the focus
inline void Window::OnFocus()
{
	m_focused = true;
}

// FUNCTION: FLATOUT 0x004dd080
// name: inferred - the script function SetSize sets it
inline Vector2 Window::GetSize()
{
	return m_area.m_size;
}

// FUNCTION: FLATOUT 0x004dd0a0
// name: inferred - the script function SetPosition sets it
inline Vector2 Window::GetPosition()
{
	return m_area.m_position;
}

// FUNCTION: FLATOUT 0x004dd0c0
// name: inferred - see GetSize
inline float Window::GetHeight()
{
	return m_area.m_size.y;
}

// FUNCTION: FLATOUT 0x004dd0d0
// name: inferred - see GetSize
inline float Window::GetWidth()
{
	return m_area.m_size.x;
}

// FUNCTION: FLATOUT 0x004df630
// name: inferred - position and size
inline WindowArea Window::GetArea() const
{
	return m_area;
}

// FUNCTION: FLATOUT 0x004e3e10
// name: inferred - gets the event EVENT_KEY_PRESSED, nothing to do here
inline bool Window::OnKeyPressed(int character, int key, int flags)
{
	return false;
}

extern const char *g_borderImages[9];	// 0x006943a0
extern float g_textScaleX;	// 0x00694398
extern float g_textScaleY;	// 0x0069439c

// VTABLE: FLATOUT 0x006657b4
// INSTANCE: FLATOUT 0x004e2290 ??_GResource@@UAEPAXI@Z
// name: script - "Resource" in the names NewResource and DeleteResource of the functions that work on it
// Incomplete: only members used by written functions have names.
class Resource
{
public:
	Resource(const char *name, int type, const char *fileName, int loadState, const void *data);	// 0x004e2160
	virtual ~Resource();
	int Load(int unused = 0);	// 0x004e23e0
	int Unload();				// 0x004e2640
	float GetWidth() const;		// 0x004e2320
	float GetHeight() const;	// 0x004e2370
	void Draw(const WindowArea &area, const Color *color, float scaleX, float scaleY) const;	// 0x004e2a30
	void Draw(const WindowArea &area, const WindowArea &source, const Color *color) const;	// 0x004e2cd0

	int m_loadState;			// +0x04, name: inferred - 0x4e23e0 does nothing if it is RESOURCE_LOADED
	union
	{
		Font *m_renderer;	// +0x08, for a font
		Material *m_image;
		FullScreenImage *m_fullScreen;	// for RESOURCE_BITMAP_LARGE
	};
	Texture *m_texture;			// +0x0C, the image shows this one if the type was RESOURCE_TEXTURE
	String m_name;			// +0x10
	String m_fileName;			// +0x2C
	int m_ownsImage;			// +0x48, name: inferred - 0x4e22b0 only then deletes the image
	int m_hasSubCoordinates;	// +0x4C
	WindowArea m_subArea;		// +0x50
	float m_originalWidth;		// +0x64
	float m_originalHeight;		// +0x68
	Color m_color;				// +0x6C
	int m_type;					// +0x70
	int m_fading;				// +0x74
	float m_fadeStart;			// +0x78, in seconds
};

void DrawTextInArea(Font *font, const wchar_t *text, const Color *color, const WindowArea &area, int wordWrap);	// 0x004e2ff0
void DrawImage(const WindowArea &target, const WindowArea &source, Material *image, const Color *color);	// 0x004e2ee0
void DrawRectangle(const WindowArea &area, const Color *color);	// 0x004e2eb0

extern const Color *g_cornerColors;	// 0x006c0068
extern int g_useCornerColors;		// 0x006c006c

// INSTANCE: FLATOUT 0x004e6500 ??_GStaticText@@UAEPAXI@Z
// VTABLE: FLATOUT 0x00665d00
// name: script - "StaticText" 0x665de4
class StaticText : public Window
{
public:
	StaticText(lua_State *L) : Window(WINDOW_STATICTEXT)
	{
		m_font = NULL;
		m_flags.m_borders = false;
		s_ownedByScripts = 0;
		Init(L);
	}
	static const char *s_className;	// 0x006c52c4
	static int s_ownedByScripts;	// 0x00695e6c
	static void Register(lua_State *L);

	virtual ~StaticText() { m_font = NULL; }
	virtual void AttachResource(Resource *resource)
	{
		if (resource->m_type == RESOURCE_FONT)
			m_font = resource;
	}
	virtual void FreeResource(Resource *resource);
	virtual void Draw(unsigned int layer);
	virtual int SetField(const char *key, const LuaValue &value);

	void WordWrap();			// 0x004e6860
	float GetTitleWidth()
	{
		if (!m_font)
			return 0.0f;
		Font *font = m_font->m_renderer;
		font->m_scaleX = g_textScaleX;
		font->m_scaleY = g_textScaleY;
		return font->GetTextWidth(m_title.c_str());
	}

	Resource *m_font;		// +0x128

	// called by scripts
	static int WordWrap(lua_State *L);
	static int GetTitleWidth(lua_State *L);
};

// INSTANCE: FLATOUT 0x004e73d0 ??_GButton@@UAEPAXI@Z
// VTABLE: FLATOUT 0x00665e00
// name: script - "Button" registered at 0x4e7297
class Button : public Window
{
public:
	Button(lua_State *L);			// 0x004e7340
	static const char *s_className;	// 0x006c52c8
	static int s_ownedByScripts;	// 0x00695e70
	static void Register(lua_State *L);

	virtual ~Button()
	{
		m_font = NULL;
		m_activeBitmap = NULL;
		m_inactiveBitmap = NULL;
	}
	virtual void AttachResource(Resource *resource);
	virtual void FreeResource(Resource *resource);
	virtual void Draw(unsigned int layer);
	virtual void OnAction();
	virtual int SetField(const char *key, const LuaValue &value);
	virtual int CreateClone(lua_State *L);

	Resource *m_font;		// +0x128
	Resource *m_activeBitmap;	// +0x12C
	Resource *m_inactiveBitmap;	// +0x130
	Color m_inactiveColor;	// +0x134
	Color m_activeColor;	// +0x138

	// called by scripts
	static int SetActiveColor(lua_State *L);
	static int GetActiveColor(lua_State *L);
	static int SetInactiveColor(lua_State *L);
	static int GetInactiveColor(lua_State *L);
};

// INSTANCE: FLATOUT 0x004e7d00 ??_GButtonGroup@@UAEPAXI@Z
// VTABLE: FLATOUT 0x00665f28
// name: script - "ButtonGroup" 0x666040
class ButtonGroup : public Window
{
public:
	ButtonGroup(lua_State *L);		// 0x004e7c80
	virtual ~ButtonGroup() {}	// evidence: the exe stores the table of this class first, as only a declared destructor does
	static const char *s_className;	// 0x006c52cc
	static int s_ownedByScripts;	// 0x00695e74
	static void Register(lua_State *L);

	virtual int Unk38() { return 1; }
	virtual void OnAction();	// 0x004e7610, same code as the one of Button
	virtual bool OnKeyPressed(int character, int key, int flags);
	virtual void Show();
	virtual void Hide();
	virtual void OnChildAction(const void *child);
	virtual void SetSelected(Window *child);
	virtual void Draw(unsigned int layer);	// 0x004e8d10, same code as the one of ListBox
	void SelectNext();			// 0x004e8130
	void SelectPrevious();		// 0x004e8190

	int m_unk128;			// +0x128
	Window **m_current;		// +0x12C, position in m_children
	float m_startTime;		// +0x130, in seconds
	int m_unk134;			// +0x134
	int m_unk138;			// +0x138
	int m_unk13C;			// +0x13C
	int m_moveIn;			// +0x140
	int m_moveOut;			// +0x144
	Vector2 m_startPosition;	// +0x148
	Vector2 m_targetPosition;	// +0x150

	// called by scripts
	static int SetSelectedChild(lua_State *L);
};

// INSTANCE: FLATOUT 0x004e8500 ??_GFrame@@UAEPAXI@Z
// VTABLE: FLATOUT 0x00666060
// name: script - "Frame" registered at 0x4e8407
class Frame : public Window
{
public:
	Frame(lua_State *L);			// 0x004e84b0
	static const char *s_className;	// 0x006c52d0
	static int s_ownedByScripts;	// 0x00695e78
	static void Register(lua_State *L);

	virtual ~Frame()
	{
		if (m_background)
			m_background = NULL;
		if (m_font)
			m_font = NULL;
	}
	virtual void AttachResource(Resource *resource);
	virtual void FreeResource(Resource *resource);
	virtual void Draw(unsigned int layer);

	Resource *m_background;	// +0x128
	Resource *m_font;		// +0x12C

	// called by scripts
	static int AlignChild(lua_State *L);
};

// INSTANCE: FLATOUT 0x004e8a00 ??_GListBox@@UAEPAXI@Z
// VTABLE: FLATOUT 0x00666150
// name: script - "ListBox" 0x6662a4
class ListBox : public Window
{
public:
	ListBox(lua_State *L);			// 0x004e8950
	virtual ~ListBox() {}	// evidence: the exe stores the table of this class first, as only a declared destructor does
	static const char *s_className;	// 0x006c52d4
	static int s_ownedByScripts;	// 0x00695e7c
	static void Register(lua_State *L);

	virtual int Unk38() { return 1; }
	virtual void OnAction();	// 0x004e7610, same code as the one of Button
	virtual bool OnKeyPressed(int character, int key, int flags);
	virtual void Show();
	virtual void Hide();
	virtual void OnChildAction(const void *child);	// 0x004e81f0, same code as the one of ButtonGroup
	virtual void CallScript(const char *function, int row);
	virtual void SetSelected(Window *child);	// 0x004e80e0, same code as the one of ButtonGroup
	virtual void Draw(unsigned int layer);

	// name: inferred - number of children that show a row
	int GetNumVisible() const
	{
		int count = m_children.GetCount();
		if (count < m_numRows)
			return count;
		return m_numRows;
	}
	int GetCurrentIndex() const
	{
		if (m_children.IsEmpty())
			return -1;
		return m_current - m_children.Begin();
	}
	void SelectNext();								// 0x004e93b0
	void SelectPrevious();							// 0x004e93f0
	void SetNumRows(int numRows);					// 0x004e8fd0
	void SelectRow(int row, int position);		// 0x004e9220
	void ScrollNext();								// 0x004e9430
	void Refresh();									// 0x004e9480
	Window *GetRowWindow(int row);			// 0x004e94f0
	LuaValue PushFunction(const LuaState &lua, const char *name);	// 0x004e9540
	void SendNeedData(int row);
	void ShowScrollDownArrow();
	void ShowScrollUpArrow();
	void HideScrollDownArrow();
	void HideScrollUpArrow();
	void SendSelectedRowChanged(int row);

	int m_unk128;			// +0x128
	Window **m_current;		// +0x12C, position in m_children
	float m_startTime;		// +0x130, in seconds
	int m_unk134;			// +0x134
	int m_unk138;			// +0x138
	int m_unk13C;			// +0x13C
	int m_moveIn;			// +0x140
	int m_moveOut;			// +0x144
	Vector2 m_startPosition;	// +0x148
	Vector2 m_targetPosition;	// +0x150
	int m_numRows;			// +0x158
	int m_selectedRow;		// +0x15C, from 0, scripts count from 1
	bool m_scrollUpArrow;	// +0x160
	bool m_scrollDownArrow;	// +0x161

	// called by scripts
	static int SetSelectedChild(lua_State *L);
	static int SetNumRows(lua_State *L);
	static int SetSelectedRow(lua_State *L);
	static int GetSelectedRow(lua_State *L);
	static int GetSelectedRowString(lua_State *L);
	static int MoveNext(lua_State *L);
	static int MovePrev(lua_State *L);
	static int Refresh(lua_State *L);
	static int ScrollNext(lua_State *L);
	static int ScrollPrev(lua_State *L);
};

// name: inferred - the moving part of a slider, 0x4eecd0 sends "onChange" when its value changes
class SliderBar : public Window
{
public:
	void SetValue(int value);	// 0x004eecd0

	int m_minimum;			// +0x128
	int m_maximum;			// +0x12C
	int m_value;			// +0x130
	int m_increment;		// +0x134
	Window *m_slider;		// +0x138, receives the event
};

// name: inferred - place of an item on the page of a list
struct ListCell
{
	int m_row;			// +0x00
	int m_column;		// +0x04
	float m_x;			// +0x08, relative to the list
	float m_y;			// +0x0C
	float m_width;		// +0x10
	float m_height;		// +0x14
	Window *m_window;	// +0x18
};

// INSTANCE: FLATOUT 0x004eae50 ??_GList@@UAEPAXI@Z
// VTABLE: FLATOUT 0x00666678
// name: script - "List" registered at 0x4eacf7
class List : public Window
{
public:
	List(lua_State *L);				// 0x004eada0
	static const char *s_className;	// 0x006c52e0
	static int s_ownedByScripts;	// 0x00695e88
	static void Register(lua_State *L);

	virtual ~List();		// 0x004eae70
	virtual void SetPosition(float x, float y);
	virtual void SetSize(float width, float height);
	virtual int UpdateMouseOver(const Vector2 &position);
	virtual void AttachResource(Resource *resource);
	virtual void FreeResource(Resource *resource);
	virtual int HandleEvent(Event *event, int unk);
	virtual void Draw(unsigned int layer);

	virtual int AddItem(Window *item);								// slot 0xD8, always returns 0
	virtual void SetLayout(int numColumns, int numRows, Vector2 itemSize);	// slot 0xDC
	virtual void SetPage(int page);									// slot 0xE0
	virtual int GetPage();											// slot 0xE4

	PointerList<Window *> m_items;	// +0x128
	SliderBar *m_slider;	// +0x134, its value is the page
	Resource *m_activeBitmap;	// +0x138
	Resource *m_inactiveBitmap;	// +0x13C
	int m_itemsOnLastPage;	// +0x140
	int m_itemsPerPage;		// +0x144
	int m_numPages;			// +0x148
	int m_page;				// +0x14C
	int m_numRows;			// +0x150
	int m_numColumns;		// +0x154
	Vector2 m_padding;		// +0x158
	ListCell *m_cells;		// +0x160

	// called by scripts
	static int SetPadding(lua_State *L);
	static int ListAddItem(lua_State *L);
	static int SetItemsPerPage(lua_State *L);
	static int GetPage(lua_State *L);
	static int SetPage(lua_State *L);
	static int SetLayout(lua_State *L);
};

// INSTANCE: FLATOUT 0x004ea920 ??_GColorButton@@UAEPAXI@Z
// VTABLE: FLATOUT 0x00666590
// name: script - "ColorButton" 0x66666c
class ColorButton : public Window
{
public:
	ColorButton(lua_State *L);		// 0x004ea8b0
	static const char *s_className;	// 0x006c52dc
	static int s_ownedByScripts;	// 0x00695e84
	static void Register(lua_State *L);

	virtual ~ColorButton() { m_font = NULL; }
	virtual void AttachResource(Resource *resource);
	virtual void FreeResource(Resource *resource)
	{
		if (resource == m_font)
			m_font = NULL;
	}
	virtual void Draw(unsigned int layer);
	virtual void OnMouse2(unsigned int x, unsigned int y);

	Resource *m_font;		// +0x128
	Color m_inactiveColor;	// +0x12C, set like the one of Button
	Color m_activeColor;	// +0x130
};

// INSTANCE: FLATOUT 0x004edd60 ??_GStatusBar@@UAEPAXI@Z
// VTABLE: FLATOUT 0x00666b60
// name: script - "StatusBar" 0x666c38
class StatusBar : public Window
{
public:
	StatusBar(lua_State *L);		// 0x004edc90
	virtual ~StatusBar() {}	// evidence: the exe stores the table of this class first, as only a declared destructor does
	static const char *s_className;	// 0x006c52f0
	static int s_ownedByScripts;	// 0x00695e98
	static void Register(lua_State *L);

	virtual void Draw(unsigned int layer);
};

// INSTANCE: FLATOUT 0x004ee070 ??_GProgressBar@@UAEPAXI@Z
// VTABLE: FLATOUT 0x00666c48
// name: script - "ProgressBar" 0x666d20
class ProgressBar : public Window
{
public:
	ProgressBar(lua_State *L);		// 0x004ee010
	virtual ~ProgressBar() {}	// evidence: the exe stores the table of this class first, as only a declared destructor does
	static const char *s_className;	// 0x006c52f4
	static int s_ownedByScripts;	// 0x00695e9c
	static void Register(lua_State *L);

	virtual void Draw(unsigned int layer);

	int m_tickEnd;					// +0x128, one more than the tick count
	int m_value;					// +0x12C
	float m_unk130;					// +0x130
	int m_unk134;					// +0x134
	Color m_gradientColors[4];	// +0x138

	// called by scripts
	static int SetTickCount(lua_State *L);
	static int GetTickCount(lua_State *L);
	static int SetValue(lua_State *L);
	static int GetValue(lua_State *L);
	static int SetGradientColor(lua_State *L);
};

// INSTANCE: FLATOUT 0x004ebb10 ??_GSlider@@UAEPAXI@Z
// VTABLE: FLATOUT 0x006667b0
// name: script - "Slider" registered at 0x4eba67
class Slider : public Window
{
public:
	Slider(lua_State *L) : Window(WINDOW_SLIDER)
	{
		s_ownedByScripts = 0;
		Init(L);
	}
	static const char *s_className;	// 0x006c52e4
	static int s_ownedByScripts;	// 0x00695e8c
	static void Register(lua_State *L);

	virtual ~Slider()
	{
		if (m_bar)
		{
			delete m_bar;
			m_bar = NULL;
		}
	}
	virtual void SetPosition(float x, float y);
	virtual void SetSize(float width, float height);
	virtual int UpdateMouseOver(const Vector2 &position);
	virtual int HandleEvent(Event *event, int unk);
	virtual void Draw(unsigned int layer);

	SliderBar *m_bar;		// +0x128

	// called by scripts
	static int SetMinimum(lua_State *L);
	static int GetMinimum(lua_State *L);
	static int SetMaximum(lua_State *L);
	static int GetMaximum(lua_State *L);
	static int SetValue(lua_State *L);
	static int GetValue(lua_State *L);
	static int SetIncrement(lua_State *L);
	static int GetIncrement(lua_State *L);
};

// INSTANCE: FLATOUT 0x004ec210 ??_GCheckBox@@UAEPAXI@Z
// VTABLE: FLATOUT 0x006668f8
// name: script - "CheckBox" registered at 0x4ec0f7
class CheckBox : public Window
{
public:
	CheckBox(lua_State *L);			// 0x004ec1a0
	static const char *s_className;	// 0x006c52e8
	static int s_ownedByScripts;	// 0x00695e90
	static void Register(lua_State *L);

	virtual ~CheckBox()
	{
		m_background = NULL;
		m_activeBitmap = NULL;
		m_inactiveBitmap = NULL;
		m_font = NULL;
	}
	virtual void AttachResource(Resource *resource);
	virtual void FreeResource(Resource *resource);
	virtual void Draw(unsigned int layer);
	virtual void OnMouse2(unsigned int x, unsigned int y);

	int m_checked;			// +0x128
	Resource *m_background;	// +0x12C
	Resource *m_activeBitmap;	// +0x130
	Resource *m_inactiveBitmap;	// +0x134
	Resource *m_font;		// +0x138

	// called by scripts
	static int GetChecked(lua_State *L);
	static int SetChecked(lua_State *L);
};

// INSTANCE: FLATOUT 0x004ec960 ??_GEditText@@UAEPAXI@Z
// VTABLE: FLATOUT 0x006669f8
// name: script - "EditText" registered at 0x4ec7d7
class EditText : public Window
{
public:
	EditText(lua_State *L);			// 0x004ec880
	~EditText();
	static const char *s_className;	// 0x006c52ec
	static int s_ownedByScripts;	// 0x00695e94
	static void Register(lua_State *L);

	virtual void AttachResource(Resource *resource)
	{
		if (resource->m_type == RESOURCE_FONT)
			m_font = resource;
	}
	virtual void FreeResource(Resource *resource);
	virtual void Draw(unsigned int layer);
	virtual bool OnKeyPressed(int character, int key, int flags);
	virtual bool OnKeyReleased(int character, int key, int flags) { return true; }	// table 0x6669f8

	void InsertCharacter(int character, int unk);	// 0x004ed350
	void HandleKey(int key, int unk);				// 0x004ed0c0

	void ResetTextBuffer();						// 0x004ed040
	void SetTextBufferSize(int size);			// 0x004ecec0
	void SetTextBuffer(const wchar_t *text);	// 0x004ecf30
	const char *GetTextBuffer();				// 0x004ecf90

	// name: inferred - the use of the members in 0x4ed0c0 and 0x4eca50, a deleted selection leaves the cursor at its start
	Resource *m_font;			// +0x128
	bool m_hasSelection;				// +0x12C
	int m_selectionStart;				// +0x130
	int m_selectionEnd;				// +0x134
	std::wstring m_text;		// +0x138
	int m_cursor;				// +0x154
	int m_textBufferSize;		// +0x158
	std::wstring m_textBuffer;	// +0x15C
	String m_textBufferAnsi;		// +0x178
	unsigned int m_blinkTime;				// +0x194

	// called by scripts
	static int ResetTextBuffer(lua_State *L);
	static int SetTextBufferSize(lua_State *L);
	static int GetTextBufferSize(lua_State *L);
	static int SetTextBuffer(lua_State *L);
	static int GetTextBuffer(lua_State *L);
	static int GetTextBufferUnicode(lua_State *L);
};

// FUNCTION: FLATOUT 0x004ec980
// name: inferred - destructor, stores the virtual table 0x6669f8
inline EditText::~EditText()
{
}

// INSTANCE: FLATOUT 0x004ee910 ??_GMenuItemWindow@@UAEPAXI@Z
// VTABLE: FLATOUT 0x00666d60
// name: inferred - 0x4e1780 creates one for every item of the menu
class MenuItemWindow : public Window
{
public:
	MenuItemWindow();		// 0x004ee890
	virtual ~MenuItemWindow()
	{
		m_font = NULL;
		m_bitmap = NULL;
	}
	virtual void AttachResource(Resource *resource);
	virtual void FreeResource(Resource *resource);
	virtual void Draw(unsigned int layer);
	virtual void OnAction();
	virtual bool OnKeyPressed(int character, int key, int flags);
	virtual void Show();
	virtual void Hide();
	virtual void OnSelected() {}	// this one and the next two: the table 0x666d60 has an empty function there, the items have no object in the scripts
	virtual void OnDeselected() {}
	virtual void OnInit() {}

	Resource *m_font;		// +0x128
	Resource *m_bitmap;		// +0x12C
};

// INSTANCE: FLATOUT 0x004e61d0 ??_GRootWindow@@UAEPAXI@Z
// VTABLE: FLATOUT 0x00665c18
// name: string - 0x4e6160 gives it the name "Root" 0x665cf4
class RootWindow : public Window
{
public:
	RootWindow();			// 0x004e6160
	virtual ~RootWindow() {}	// evidence: the exe stores the table of this class first, as only a declared destructor does

	virtual int UpdateMouseOver(const Vector2 &position);
	virtual void AttachResource(Resource *resource);
	virtual void FreeResource(Resource *resource);
	virtual void Draw(unsigned int layer);

	int m_mouseOverChild : 1;	// first bit at +0x128
	Resource *m_background;		// +0x12C
};

// INSTANCE: FLATOUT 0x004eecb0 ??_GEventHandler@@UAEPAXI@Z
// VTABLE: FLATOUT 0x00666e38
// name: inferred - base of the four objects that 0x4dd0e0 creates for the window manager, each takes some of the event types
class EventHandler
{
public:
	virtual ~EventHandler() {}
	virtual int HandleEvent(Window *window, Event *event) = 0;
};

// VTABLE: FLATOUT 0x00665b10
// name: inferred - events of the window manager itself
class SystemEventHandler : public EventHandler
{
public:
	virtual int HandleEvent(Window *window, Event *event);	// 0x004e56e0
};

// VTABLE: FLATOUT 0x00665b28
// name: inferred - key events
class KeyEventHandler : public EventHandler
{
public:
	virtual int HandleEvent(Window *window, Event *event);	// 0x004e58a0
};

// VTABLE: FLATOUT 0x00665b30
// name: inferred - mouse events
class MouseEventHandler : public EventHandler
{
public:
	virtual int HandleEvent(Window *window, Event *event);	// 0x004e58f0
};

// INSTANCE: FLATOUT 0x004e5a10 ??_GWindowEventHandler@@UAEPAXI@Z
// VTABLE: FLATOUT 0x00665b38
// name: inferred - events that change a window. Its table has only the destructor, so it does not share the base class.
class WindowEventHandler
{
public:
	virtual ~WindowEventHandler() {}
	int HandleEvent(Window *window, Event *event);			// 0x004e5a30
};

// name: inferred - counts the users of the only window manager, see Create 0x464e40. An empty base class before ScriptObject: the scripts get the
// address of the byte at +0x09 and the timer aligns the class to 8 bytes, so the base classes start at +0x08.
class WindowManagerUsers
{
public:
	static unsigned int s_numUsers;				// 0x006c5260
};

// INSTANCE: FLATOUT 0x004dd2a0 ??_GWindowManager@@UAEPAXI@Z
// VTABLE: FLATOUT 0x00665290
// name: inferred - the scripts call it "wm" (0x65b018), 0x4e5230 queues events in it
// Incomplete: only members used by written functions have names.
class WindowManager : public WindowManagerUsers, public ScriptObject<WindowManager>
{
public:
	WindowManager();							// 0x004dd0e0
	virtual ~WindowManager();					// 0x004dd2c0

	static void Create();						// 0x00464e40
	static void Destroy()	// name: inferred - expanded in 0x462010
	{
		if (s_numUsers > 0)
			s_numUsers--;
		if (g_windowManager && s_numUsers == 0)
		{
			delete g_windowManager;
			g_windowManager = NULL;
		}
	}
	void Init(lua_State *L, int unk);			// 0x004dd570

	WindowStyle *FindStyle(const char *name);	// 0x004ddc80
	void AttachResource(Window *window, void *resource);	// 0x004ddb00
	void HandleEvent(Event *event, int unk);	// 0x004ddd00
	static WindowManager *Get();
	void PostEvent(Window *window, Event *event, int unk = 0);

	void RemoveWindow(Window *window);			// 0x004dd9a0
	Window *GetWindowByName(const char *name);	// 0x004dda00
	void SetFocus(Window *window);				// 0x004dda50
	void DeleteResource(Resource *resource);	// 0x004ddb70
	int LoadResources(int unused);		// 0x004ddc40
	Resource *FindResourceByName(const char *name);	// 0x004ddbd0
	void ActivateWindow(Window *window);		// 0x004de070
	void RemoveEvents(Window *window);			// 0x004de2e0
	void RepostEvent();							// 0x004de570
	void PostKeyEvent(int character, int key, int flags);	// 0x004ddd60
	void DispatchEvents();									// 0x004de0d0
	Resource *AddFont(const char *name, const void *font);	// 0x004dda90
	float GetTime() const;									// 0x004dde30
	void Draw();											// 0x004dde50
	void DrawLayer(int layer);								// 0x004dde70
	void RegisterClasses();						// 0x004dd820

	void Update();	// name: inferred - expanded in 0x462900 and 0x463180, stands in Window.cpp because of the aliasing switch
	void SetSystemFont(const void *font) { m_font = AddFont("SystemFont", font); }	// name: inferred - expanded in 0x461740, which keeps the manager over the call
	// name: inferred - expanded in 0x461740, which reads the height before the width and keeps the address of m_rootWindow
	void SetScreenSize(int width, int height)
	{
		m_rootWindow->SetPosition(0.0f, 0.0f);
		m_rootWindow->SetSize(640.0f, 480.0f);
		g_textScaleX = width * (1.0f / 640.0f);
		g_textScaleY = height * (1.0f / 480.0f);
	}

	void AddResource(Resource *resource)
	{
		if (!FindResourceByName(resource->m_name.c_str()))
			m_resources.Add(resource);
	}
	void EnterMenu(const char *)
	{
		m_menuActive = 1;
		m_menuResult = 0;
		m_menuFinished = 0;
	}
	// name: inferred - 0x462930 loads the value on its own before it compares it, 0x46295b
	int IsMenuActive() const { return m_menuActive; }
	void SetToolTip(const char *text, const Vector2 &position);	// 0x004dd960
	const char *CreateWindowName()
	{
		static char name[32];	// size: inferred
		sprintf(name, "win%05d", ++m_numCreated);
		return name;
	}
	void AddStyle(WindowStyle *style) { m_styles.Add(style); }
	void AddWindow(Window *window)
	{
		if (!GetWindowByName(window->m_name))
			m_windows.Add(window);
	}
	void SetStatusText(const char *text);	// 0x004df680
	void QuitMenu(int result)
	{
		m_menuResult = result;
		m_menuFinished = 1;
		m_menuActive = 0;
		m_focus = m_rootWindow;
	}
	void SetTextInput(const wchar_t *text) { m_textInput = text; }
	Window *GetWindowByHandle(unsigned int handle)
	{
		for (Window **window = m_windows.Begin(); window != m_windows.End(); window++)
		{
			if (handle == (*window)->m_handle)
				return *window;
		}
		return NULL;
	}

	bool HasWindow(Window *const &window) const { return FindInList(m_windows, window) != m_windows.End(); }
	void ResetFocus()
	{
		Window *focus = m_focus;
		if (HasWindow(focus))
			focus->OnFocusLost();
		m_focus = m_rootWindow;
	}

	static const char *s_className;	// 0x006c52bc

	int m_menuResult;					// +0x00C
	int m_menuFinished;					// +0x010
	int m_unk14;						// +0x014
	int m_numCreated;					// +0x018, number in the names of windows without a name
	lua_State *m_L;						// +0x01C
	int m_menuActive;					// +0x020
	int m_unk24;						// +0x024
	int m_showToolTip;					// +0x028
	int m_unk2C;						// +0x02C, not 0: only the first classes are registered
	int m_unk30;						// +0x030
	PointerList<Resource *> m_resources;		// +0x034
	PointerList<Window *> m_windows;			// +0x040
	PointerList<WindowStyle *> m_styles;		// +0x04C
	Window *m_focus;					// +0x058
	Window *m_exclusive;				// +0x05C
	DrawCallback m_soundCallback;		// +0x060, gets the events 0x15 and 0x16
	Window *m_rootWindow;				// +0x064
	const Resource *m_cursor;			// +0x068
	Resource *m_font;					// +0x06C, its height is the height of the status bar 0x4edc90
	Material *m_emptyMaterial;			// +0x070
	String m_toolTip;				// +0x074
	Vector2 m_toolTipPosition;			// +0x090
	Vector2 m_cursorOffset;				// +0x098, subtracted from the position of the mouse in 0x4dde70
	WindowStyle *m_defaultStyle;		// +0x0A0
	SystemEventHandler *m_systemHandler;	// +0x0A4
	KeyEventHandler *m_keyHandler;		// +0x0A8
	MouseEventHandler *m_mouseHandler;	// +0x0AC
	WindowEventHandler *m_windowHandler;	// +0x0B0
	WindowArea m_cursorArea;			// +0x0B4, the position is the one of the last mouse event
	int m_unkC8[2];						// +0x0C8
	int m_unkD0;						// +0x0D0
	int m_unkD4;						// +0x0D4
	Timer m_timer;						// +0x0D8
	WideString m_textInput;			// +0x0F8
	std::deque<Event *> m_events;		// +0x114
	std::deque<Event *> m_repostedEvents;	// +0x128
	Event *m_currentEvent;				// +0x13C
	String m_statusText;				// +0x140

	// called by scripts
	static int SetFocus(lua_State *L);
	static int GetFocus(lua_State *L);
	static int SetStatusText(lua_State *L);
	static int NewResource(lua_State *L);
	static int GetResource(lua_State *L);
	static int GetResourceSize(lua_State *L);
	static int SetSubCoordinates(lua_State *L);
	static int SetOriginalImageSize(lua_State *L);
	static int DeleteResource(lua_State *L);
	static int ActivateWindow(lua_State *L);
	static int DeactivateWindow(lua_State *L);
	static int RemoveWindow(lua_State *L);
	static int QuitMenu(lua_State *L);
	static int SetExclusive(lua_State *L);
	static int EnterMenu(lua_State *L);
	static int GetMenuResult(lua_State *L);
	static int GetWindow(lua_State *L);
	static int GetWindowByHandle(lua_State *L);
	static int SetTextInput(lua_State *L);
	static int GetTextInput(lua_State *L);
	static int ResetTextInput(lua_State *L);
	static int GetTextWidth(lua_State *L);
	static int SetResourceFade(lua_State *L);
	static int SetResourceColor(lua_State *L);
	static int RepostEvent(lua_State *L);
};

// FUNCTION: FLATOUT 0x004df680
// name: inferred - the script function SetStatusText sends an event that ends here
inline void WindowManager::SetStatusText(const char *text)
{
	m_statusText = text;
}

extern MemoryPool g_eventPool;			// 0x0069507c

// INSTANCE: FLATOUT 0x004df380 ?push_back@?$deque@PAVEvent@@V?$allocator@PAVEvent@@@std@@@std@@QAEXABQAVEvent@@@Z
// INSTANCE: FLATOUT 0x004df400 ?_Tidy@?$deque@PAVEvent@@V?$allocator@PAVEvent@@@std@@@std@@IAEXXZ
// INSTANCE: FLATOUT 0x004df470 ?_Growmap@?$deque@PAVEvent@@V?$allocator@PAVEvent@@@std@@@std@@IAEXI@Z
// INSTANCE: FLATOUT 0x004f1990 ?_Xlen@?$deque@PAVEvent@@V?$allocator@PAVEvent@@@std@@@std@@IBEXXZ
// INSTANCE: FLATOUT 0x00477a50 ?assign@?$basic_string@GU?$char_traits@G@std@@V?$allocator@G@2@@std@@QAEAAV12@PBGI@Z
// INSTANCE: FLATOUT 0x00477b30 ?assign@?$basic_string@GU?$char_traits@G@std@@V?$allocator@G@2@@std@@QAEAAV12@ABV12@II@Z
// INSTANCE: FLATOUT 0x00477c40 ?erase@?$basic_string@GU?$char_traits@G@std@@V?$allocator@G@2@@std@@QAEAAV12@II@Z
// INSTANCE: FLATOUT 0x004ed810 ?append@?$basic_string@GU?$char_traits@G@std@@V?$allocator@G@2@@std@@QAEAAV12@IG@Z
// INSTANCE: FLATOUT 0x004ed8d0 ?insert@?$basic_string@GU?$char_traits@G@std@@V?$allocator@G@2@@std@@QAEAAV12@IPBGI@Z
// INSTANCE: FLATOUT 0x004eda50 ?insert@?$basic_string@GU?$char_traits@G@std@@V?$allocator@G@2@@std@@QAEAAV12@IABV12@II@Z
// INSTANCE: FLATOUT 0x00477cc0 ?_Copy@?$basic_string@GU?$char_traits@G@std@@V?$allocator@G@2@@std@@IAEXII@Z
// INSTANCE: FLATOUT 0x0062ec70 __ehhandler$?_Copy@?$basic_string@GU?$char_traits@G@std@@V?$allocator@G@2@@std@@IAEXII@Z
// the counter of names in CreateWindowName:
// INSTANCE: FLATOUT 0x006bda40 ?name@?1??CreateWindowName@WindowManager@@QAEPBDXZ@4PADA

Event *MakeEvent(int type, const void *data, int unk8);	// 0x004e5690

// name: inferred - the same for a key event, expanded twice in 0x4ddd60
inline Event *NewKeyEvent(int type, int character, int key, int flags)
{
	Event *event = (Event *)g_eventPool.Alloc();
	event->m_type = type;
	event->m_data.m_key.m_character = character;
	event->m_data.m_key.m_key = key;
	event->m_data.m_key.m_flags = flags;
	return event;
}

// name: inferred - the userdata of a window holds a pointer to it
inline Window *GetWindow(lua_State *L, int index) { return *(Window **)LuaValue(L, index).ToUserData(); }

// name: inferred - inlined in SetFocus, ShowWindow, HideWindow and the functions that send script events
inline WindowManager *WindowManager::Get() { return g_windowManager; }

// FUNCTION: FLATOUT 0x00464e40
// name: inferred - counts its users, the first one creates the object
inline void WindowManager::Create()
{
	if (!g_windowManager && s_numUsers == 0)
		g_windowManager = new WindowManager;
	s_numUsers++;
}

int wmNewWindowStyle(lua_State *L);	// 0x004e6100

extern const char g_windowFunctionsScript[7947];	// 0x0065b018, the file "WindowFunctions.bed" that its first lines name

extern const luaL_reg g_windowManagerFunctions[];	// 0x0065cf28
extern const luaL_reg g_windowFunctions[];	// 0x0065d058
extern const luaL_reg g_staticTextFunctions[];	// 0x0065d178
extern const luaL_reg g_buttonFunctions[];	// 0x0065d190
extern const luaL_reg g_buttonGroupFunctions[];	// 0x0065d1b8
extern const luaL_reg g_frameFunctions[];	// 0x0065d1c8
extern const luaL_reg g_listBoxFunctions[];	// 0x0065d1d8
extern const luaL_reg g_listFunctions[];	// 0x0065d248
extern const luaL_reg g_sliderFunctions[];	// 0x0065d280
extern const luaL_reg g_colorButtonFunctions[];	// 0x0065d240
extern const luaL_reg g_statusBarFunctions[];	// 0x0065d318
extern const luaL_reg g_checkBoxFunctions[];	// 0x0065d2c8
extern const luaL_reg g_editTextFunctions[];	// 0x0065d2e0
extern const luaL_reg g_progressBarFunctions[];	// 0x0065d320

#endif
