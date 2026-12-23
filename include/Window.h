// Windows of the menu and their controls, with the interface that scripts use on them.
// File name: string - the script tables 0x65d058..0x65d350 register "Window", "Button", "ListBox" and others.
#ifndef WINDOW_H
#define WINDOW_H

#include "GameString.h"
#include "LuaObject.h"
#include "LuaTable.h"
#include "Memory.h"
#include "VectorMath.h"
#include <deque>
#include <string>

class Window;

// name: inferred - 0x4e7910 stores the four bytes one by one, 0x4e4bf0 builds the whole value
class Color
{
public:
	Color() {}
	Color(int r, int g, int b, int a) { m_value = (a << 24) | ((r & 0xFF) << 16) | ((g & 0xFF) << 8) | (b & 0xFF); }

	// name: inferred - 0x4df1c0 packs the parts first and takes them out again
	void Set(unsigned int argb)
	{
		m_red = argb >> 16;
		m_green = argb >> 8;
		m_blue = argb;
		m_alpha = argb >> 24;
	}
	void Set(int r, int g, int b, int a)
	{
		m_alpha = a;
		m_red = r;
		m_green = g;
		m_blue = b;
	}

	union
	{
		unsigned int m_value;	// +0x00
		struct
		{
			unsigned char m_blue;	// +0x00
			unsigned char m_green;	// +0x01
			unsigned char m_red;	// +0x02
			unsigned char m_alpha;	// +0x03
		};
	};
};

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
	int m_unk10 : 1;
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
	WINDOW_LISTBOX = 15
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
	EVENT_STATUS_TEXT = 0x0C,	// the data is the text
	EVENT_CALL_SCRIPT = 0x0F,	// the data is the name of a script function, for example "onChange"
	EVENT_SET_FOCUS = 0x10,
	EVENT_SHOW_WINDOW = 0x11,
	EVENT_HIDE_WINDOW = 0x12,
	EVENT_ATTACH_RESOURCE = 0x13
};

// name: inferred - the 12 bytes that 0x4de570 copies as one piece
struct EventData
{
	const void *m_data;	// +0x00, a resource or the name of a script function
	int m_unk4;			// +0x04
	int m_unk8;			// +0x08
};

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

// name: inferred - 0x4ddc80 compares the string at +0x00 with the name given to SetWindowStyle
// Incomplete: only the name is known.
struct WindowStyle
{
	const char *m_name;	// +0x00
};

// VTABLE: FLATOUT 0x0066528c
// name: inferred - part of every window at +0xCC, it has a virtual destructor of its own (table 0x66528c)
class WindowArea
{
public:
	WindowArea() : m_position(0.0f, 0.0f), m_size(0.0f, 0.0f) {}
	virtual ~WindowArea() {}

	int IsOutside(const WindowArea &other) const;

	Vector2 m_position;	// +0x04
	Vector2 m_size;		// +0x0C
};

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

// VTABLE: FLATOUT 0x00665820
// name: script - the functions of table 0x65d058 are called on it, the class of the derived windows' base constructor 0x4e3070
class Window
{
public:
	virtual ~Window();	// slot 0x00
	virtual float GetWidth() { return m_area.m_size.x; }	// slot 0x04
	virtual float GetHeight() { return m_area.m_size.y; }	// slot 0x08
	virtual Vector2 GetScreenPosition();	// slot 0x0C
	virtual Vector2 GetPosition() { return m_area.m_position; }	// slot 0x10
	virtual Vector2 GetSize() { return m_area.m_size; }	// slot 0x14
	virtual void SetPosition(const Vector2 &position);	// slot 0x18
	virtual void SetPosition(float x, float y);	// slot 0x1C
	virtual void SetSize(const Vector2 &size);	// slot 0x20
	virtual void SetSize(float width, float height);	// slot 0x24
	virtual void AddChild(Window *child);	// slot 0x28
	virtual void RemoveChild(Window *child);	// slot 0x2C
	virtual int HasChild(Window *child);	// slot 0x30
	virtual void RemoveAllChildren();	// slot 0x34
	virtual void Unk38();	// slot 0x38
	virtual void Unk3C();	// slot 0x3C
	virtual void Unk40();	// slot 0x40
	virtual void FreeResource(void *resource);	// slot 0x44
	virtual int HandleEvent(Event *event, int unk);	// slot 0x48
	virtual int SendToChildren(Event *event, int unk);	// slot 0x4C
	virtual void Unk50();	// slot 0x50
	virtual void Draw(unsigned int layer);	// slot 0x54
	virtual void Unk58();	// slot 0x58
	virtual void Unk5C();	// slot 0x5C
	virtual void Unk60();	// slot 0x60
	virtual void Unk64();	// slot 0x64
	virtual void Unk68();	// slot 0x68
	virtual void Unk6C();	// slot 0x6C
	virtual void Unk70();	// slot 0x70
	virtual void Unk74();	// slot 0x74
	virtual void OnFocus() { m_focused = true; }	// slot 0x78
	virtual void OnFocusLost() { m_focused = false; }	// slot 0x7C
	virtual void Show();	// slot 0x80
	virtual void Hide();	// slot 0x84
	virtual void Unk88();	// slot 0x88
	virtual void OnSelected();	// slot 0x8C
	virtual void OnDeselected();	// slot 0x90
	virtual void OnInit();	// slot 0x94
	virtual void CallScript(const char *function, int unk);	// slot 0x98
	virtual void SetSelected(Window *child);	// slot 0x9C
	virtual void SetColor(const Color &color);	// slot 0xA0
	virtual void SetColors(const Color &color0, const Color &color1, const Color &color2, const Color &color3);	// slot 0xA4
	virtual void SetTitle(const wchar_t *title) { m_title = title; }	// slot 0xA8
	// slot 0xAC
	virtual void SetToolTip(const char *text)
	{
		m_toolTip = text;
		m_flags.m_hasToolTip = true;
	}
	virtual void ResetFlags();	// slot 0xB0
	virtual void SetProperty(int property, int value);	// slot 0xB4
	virtual int GetProperty(int property);	// slot 0xB8
	virtual void SetCallback0(void *callback, void *data);	// slot 0xBC
	virtual void SetCallback1(void *callback, void *data);	// slot 0xC0
	virtual void SetMouseOverCallback(void *callback, void *data);	// slot 0xC4
	virtual void SetDrawCallback(void *callback, void *data);	// slot 0xC8
	virtual void Init(lua_State *L);	// slot 0xCC
	virtual void UnkD0();	// slot 0xD0
	virtual int CreateClone(lua_State *L);	// slot 0xD4

	Window(int type);

	WindowArea GetArea() const { return m_area; }
	void CopyFlags(const WindowFlags &flags);	// 0x004e4450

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
	int m_showPending : 1;
	int m_focused : 1;
	int m_isSelected : 1;
	int m_unkE0_5 : 1;
	WindowFlags m_flags;			// +0xE4
	WindowStyle *m_style;			// +0xE8
	int m_unkEC;					// +0xEC
	void *m_callback0;				// +0xF0
	void *m_mouseOverCallback;		// +0xF4
	DrawCallback m_drawCallback;	// +0xF8
	void *m_callback1;				// +0xFC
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

extern float g_textScaleX;	// 0x00694398
extern float g_textScaleY;	// 0x0069439c

// name: inferred - what a text control draws with, GetTitleWidth 0x4e6b60 measures text with the object at +0x08
struct TextRenderer
{
	int m_unk0[3];		// +0x00
	float m_lineHeight;	// +0x0C
	int m_unk10[9];		// +0x10
	float m_scaleX;		// +0x34
	float m_scaleY;		// +0x38
};

float GetTextWidth(TextRenderer *renderer, const wchar_t *text);	// 0x004f1210

// name: inferred - behind a pointer in the resources that hold an image, 0x4e2320 and 0x4e2370 read its size
struct ImageData
{
	int m_unk0[14];			// +0x00
	unsigned int m_width;	// +0x38
	unsigned int m_height;	// +0x3C
};

struct Image
{
	ImageData *m_data;	// +0x00
};

// name: script - "Resource" in the names NewResource and DeleteResource of the functions that work on it
// Incomplete: only members used by written functions have names.
class Resource
{
public:
	Resource(const char *name, int type, const char *fileName, int unk4, const void *data);	// 0x004e2160
	virtual ~Resource();
	float GetWidth() const;		// 0x004e2320
	float GetHeight() const;	// 0x004e2370

	int m_unk4;					// +0x04
	union
	{
		TextRenderer *m_renderer;	// +0x08, for a font
		Image *m_image;
	};
	int m_unkC;					// +0x0C
	String m_name;			// +0x10
	String m_fileName;			// +0x2C
	int m_unk48;				// +0x48
	int m_hasSubCoordinates;	// +0x4C
	WindowArea m_subArea;		// +0x50
	float m_originalWidth;		// +0x64
	float m_originalHeight;		// +0x68
	Color m_color;				// +0x6C
	int m_type;					// +0x70
	int m_fading;				// +0x74
	float m_fadeStart;			// +0x78, in seconds
};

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

	void WordWrap();			// 0x004e6860
	float GetTitleWidth()
	{
		if (!m_font)
			return 0.0f;
		TextRenderer *renderer = m_font->m_renderer;
		renderer->m_scaleX = g_textScaleX;
		renderer->m_scaleY = g_textScaleY;
		return GetTextWidth(renderer, m_title.c_str());
	}

	Resource *m_font;		// +0x128

	// called by scripts
	static int WordWrap(lua_State *L);
	static int GetTitleWidth(lua_State *L);
};

// VTABLE: FLATOUT 0x00665e00
// name: script - "Button" registered at 0x4e7297
class Button : public Window
{
public:
	Button(lua_State *L);			// 0x004e7340
	static const char *s_className;	// 0x006c52c8
	static int s_ownedByScripts;	// 0x00695e70
	static void Register(lua_State *L);

	int m_unk128;			// +0x128
	int m_unk12C;			// +0x12C
	int m_unk130;			// +0x130
	Color m_inactiveColor;	// +0x134
	Color m_activeColor;	// +0x138

	// called by scripts
	static int SetActiveColor(lua_State *L);
	static int GetActiveColor(lua_State *L);
	static int SetInactiveColor(lua_State *L);
	static int GetInactiveColor(lua_State *L);
};

// VTABLE: FLATOUT 0x00665f28
// name: script - "ButtonGroup" 0x666040
class ButtonGroup : public Window
{
public:
	ButtonGroup(lua_State *L);		// 0x004e7c80
	static const char *s_className;	// 0x006c52cc
	static int s_ownedByScripts;	// 0x00695e74
	static void Register(lua_State *L);

	int m_unk128;			// +0x128
	Window **m_current;		// +0x12C, position in m_children
	int m_unk130;			// +0x130
	int m_unk134;			// +0x134
	int m_unk138;			// +0x138
	int m_unk13C;			// +0x13C
	int m_unk140;			// +0x140
	int m_unk144;			// +0x144
	int m_unk148[4];		// +0x148

	// called by scripts
	static int SetSelectedChild(lua_State *L);
};

// VTABLE: FLATOUT 0x00666060
// name: script - "Frame" registered at 0x4e8407
class Frame : public Window
{
public:
	Frame(lua_State *L);			// 0x004e84b0
	static const char *s_className;	// 0x006c52d0
	static int s_ownedByScripts;	// 0x00695e78
	static void Register(lua_State *L);

	int m_unk128;			// +0x128
	int m_unk12C;			// +0x12C

	// called by scripts
	static int AlignChild(lua_State *L);
};

// VTABLE: FLATOUT 0x00666150
// name: script - "ListBox" 0x6662a4
class ListBox : public Window
{
public:
	ListBox(lua_State *L);			// 0x004e8950
	static const char *s_className;	// 0x006c52d4
	static int s_ownedByScripts;	// 0x00695e7c
	static void Register(lua_State *L);

	int GetPosition() const
	{
		if (m_children.End() == m_children.Begin())
			return -1;
		return m_current - m_children.Begin();
	}
	void SetNumRows(int numRows);					// 0x004e8fd0
	void SelectRow(int row, int position);		// 0x004e9220
	void ScrollNext();								// 0x004e9430
	void Refresh();									// 0x004e9480
	void SendNeedData(int row);
	void ShowScrollDownArrow();
	void ShowScrollUpArrow();
	void HideScrollDownArrow();
	void HideScrollUpArrow();
	void SendSelectedRowChanged(int row);

	int m_unk128;			// +0x128
	Window **m_current;		// +0x12C, position in m_children
	int m_unk130;			// +0x130
	int m_unk134;			// +0x134
	int m_unk138;			// +0x138
	int m_unk13C;			// +0x13C
	int m_unk140;			// +0x140
	int m_unk144;			// +0x144
	int m_unk148[4];		// +0x148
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

// VTABLE: FLATOUT 0x00666678
// name: script - "List" registered at 0x4eacf7
class List : public Window
{
public:
	List(lua_State *L);				// 0x004eada0
	static const char *s_className;	// 0x006c52e0
	static int s_ownedByScripts;	// 0x00695e88
	static void Register(lua_State *L);

	virtual void AddItem(List *item);								// slot 0xD8
	virtual void SetLayout(int unk0, int unk1, Vector2 unk2);		// slot 0xDC
	virtual void SetPage(int page);									// slot 0xE0

	int m_unk128;			// +0x128
	int m_unk12C;			// +0x12C
	int m_unk130;			// +0x130
	int m_unk134;			// +0x134
	int m_unk138;			// +0x138
	int m_unk13C;			// +0x13C
	int m_unk140;			// +0x140
	int m_itemsPerPage;		// +0x144
	int m_unk148;			// +0x148
	int m_page;				// +0x14C
	int m_unk150[2];		// +0x150
	Vector2 m_padding;		// +0x158
	int m_unk160;			// +0x160

	// called by scripts
	static int SetPadding(lua_State *L);
	static int ListAddItem(lua_State *L);
	static int SetItemsPerPage(lua_State *L);
	static int GetPage(lua_State *L);
	static int SetPage(lua_State *L);
	static int SetLayout(lua_State *L);
};

// VTABLE: FLATOUT 0x00666590
// name: script - "ColorButton" 0x66666c
class ColorButton : public Window
{
public:
	ColorButton(lua_State *L);		// 0x004ea8b0
	static const char *s_className;	// 0x006c52dc
	static int s_ownedByScripts;	// 0x00695e84
	static void Register(lua_State *L);

	int m_unk128;			// +0x128
	Color m_inactiveColor;	// +0x12C, set like the one of Button
	Color m_activeColor;	// +0x130
};

// VTABLE: FLATOUT 0x00666b60
// name: script - "StatusBar" 0x666c38
class StatusBar : public Window
{
public:
	StatusBar(lua_State *L);		// 0x004edc90
	static const char *s_className;	// 0x006c52f0
	static int s_ownedByScripts;	// 0x00695e98
	static void Register(lua_State *L);
};

// VTABLE: FLATOUT 0x00666c48
// name: script - "ProgressBar" 0x666d20
class ProgressBar : public Window
{
public:
	ProgressBar(lua_State *L);		// 0x004ee010
	static const char *s_className;	// 0x006c52f4
	static int s_ownedByScripts;	// 0x00695e9c
	static void Register(lua_State *L);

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

// VTABLE: FLATOUT 0x006668f8
// name: script - "CheckBox" registered at 0x4ec0f7
class CheckBox : public Window
{
public:
	CheckBox(lua_State *L);			// 0x004ec1a0
	static const char *s_className;	// 0x006c52e8
	static int s_ownedByScripts;	// 0x00695e90
	static void Register(lua_State *L);

	int m_checked;			// +0x128
	int m_unk12C;			// +0x12C
	int m_unk130;			// +0x130
	int m_unk134;			// +0x134
	int m_unk138;			// +0x138

	// called by scripts
	static int GetChecked(lua_State *L);
	static int SetChecked(lua_State *L);
};

// VTABLE: FLATOUT 0x006669f8
// name: script - "EditText" registered at 0x4ec7d7
class EditText : public Window
{
public:
	EditText(lua_State *L);			// 0x004ec880
	static const char *s_className;	// 0x006c52ec
	static int s_ownedByScripts;	// 0x00695e94
	static void Register(lua_State *L);

	void ResetTextBuffer();						// 0x004ed040
	void SetTextBufferSize(int size);			// 0x004ecec0
	void SetTextBuffer(const wchar_t *text);	// 0x004ecf30
	const char *GetTextBuffer();				// 0x004ecf90

	int m_unk128;				// +0x128
	bool m_unk12C;				// +0x12C
	int m_unk130;				// +0x130
	int m_unk134;				// +0x134
	std::wstring m_unk138;		// +0x138
	int m_unk154;				// +0x154
	int m_textBufferSize;		// +0x158
	std::wstring m_textBuffer;	// +0x15C
	String m_unk178;		// +0x178
	int m_unk194;				// +0x194

	// called by scripts
	static int ResetTextBuffer(lua_State *L);
	static int SetTextBufferSize(lua_State *L);
	static int GetTextBufferSize(lua_State *L);
	static int SetTextBuffer(lua_State *L);
	static int GetTextBuffer(lua_State *L);
	static int GetTextBufferUnicode(lua_State *L);
};

// name: inferred - 0x4ddd00 calls its second virtual function with 0 before every event
class UnkA4
{
public:
	virtual void Unk00();
	virtual void Unk04(int unk);
};

// name: inferred - the scripts call it "wm" (0x65b018), 0x4e5230 queues events in it
// Incomplete: only members used by written functions have names.
class WindowManager
{
public:
	WindowStyle *FindStyle(const char *name);	// 0x004ddc80
	void AttachResource(Window *window, void *resource);	// 0x004ddb00
	void HandleEvent(Event *event, int unk);	// 0x004ddd00
	static WindowManager *Get();
	void PostEvent(Event *event, Window *window);

	void RemoveWindow(Window *window);			// 0x004dd9a0
	Window *GetWindowByName(const char *name);	// 0x004dda00
	void SetFocus(Window *window);				// 0x004dda50
	void DeleteResource(Resource *resource);	// 0x004ddb70
	Resource *GetResource(const char *name);	// 0x004ddbd0
	void ActivateWindow(Window *window);		// 0x004de070
	void RemoveEvents(Window *window);			// 0x004de2e0
	void RepostEvent();							// 0x004de570

	void AddResource(Resource *resource)
	{
		if (!GetResource(resource->m_name.c_str()))
			m_resources.Add(resource);
	}
	void EnterMenu(const char *)
	{
		m_menuActive = 1;
		m_menuResult = 0;
		m_menuFinished = 0;
	}
	void QuitMenu(int result)
	{
		m_menuResult = result;
		m_menuFinished = 1;
		m_menuActive = 0;
		m_focus = m_rootWindow;
	}
	Window *GetWindowByHandle(unsigned int handle)
	{
		for (Window **window = m_windows.Begin(); window != m_windows.End(); window++)
		{
			if ((*window)->m_handle == handle)
				return *window;
		}
		return NULL;
	}

	bool HasWindow(Window *const &window) const { return FindInList(m_windows, window) != m_windows.End(); }
	void ResetFocus()
	{
		if (HasWindow(m_focus))
			m_focus->OnFocusLost();
		m_focus = m_rootWindow;
	}

	int m_unk0[3];						// +0x000
	int m_menuResult;					// +0x00C
	int m_menuFinished;					// +0x010
	int m_unk14;						// +0x014
	int m_numCreated;					// +0x018, number in the names of windows without a name
	lua_State *m_L;						// +0x01C
	int m_menuActive;					// +0x020
	int m_unk24[4];						// +0x024
	PointerList<Resource *> m_resources;		// +0x034
	PointerList<Window *> m_windows;			// +0x040
	PointerList<WindowStyle *> m_styles;		// +0x04C
	Window *m_focus;					// +0x058
	Window *m_exclusive;				// +0x05C
	int m_unk60;						// +0x060
	Window *m_rootWindow;				// +0x064
	int m_unk68;						// +0x068
	Resource *m_font;					// +0x06C, its height is the height of the status bar 0x4edc90
	int m_unk70[12];					// +0x070
	WindowStyle *m_defaultStyle;		// +0x0A0
	UnkA4 *m_unkA4;						// +0x0A4
	int m_unkA8[4];						// +0x0A8
	const void *m_unkB8;				// +0x0B8, data of the last event of the types 1 to 5
	int m_unkBC;						// +0x0BC
	int m_unkC0[10];					// +0x0C0
	unsigned int m_time;				// +0x0E8, in milliseconds
	int m_unkEC[3];						// +0x0EC
	WideString m_textInput;			// +0x0F8
	std::deque<Event *> m_events;		// +0x114
	std::deque<Event *> m_repostedEvents;	// +0x128
	Event *m_currentEvent;				// +0x13C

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

// name: inferred - 0x4e4e40 takes entries of 8 bytes
struct StringTableEntry
{
	const wchar_t *m_text;	// +0x00
	int m_unk4;				// +0x04
};

// name: inferred - texts by number, 0x4e4e40 takes entries of 8 bytes behind the count
struct StringTable
{
	unsigned int m_count;		// +0x00
	StringTableEntry m_entries[1];			// +0x04
};

extern WindowManager *g_windowManager;	// 0x006c5248
extern MemoryPool g_eventPool;			// 0x0069507c
extern StringTable *g_stringTable;		// 0x006bffcc
extern const wchar_t *g_missingText;	// 0x0068bbdc

// INSTANCE: FLATOUT 0x004df380 ?push_back@?$deque@PAVEvent@@V?$allocator@PAVEvent@@@std@@@std@@QAEXABQAVEvent@@@Z
// INSTANCE: FLATOUT 0x004df470 ?_Growmap@?$deque@PAVEvent@@V?$allocator@PAVEvent@@@std@@@std@@IAEXI@Z
// INSTANCE: FLATOUT 0x004f1990 ?_Xlen@?$deque@PAVEvent@@V?$allocator@PAVEvent@@@std@@@std@@IBEXXZ
// INSTANCE: FLATOUT 0x00477a50 ?assign@?$basic_string@GU?$char_traits@G@std@@V?$allocator@G@2@@std@@QAEAAV12@PBGI@Z
// INSTANCE: FLATOUT 0x00477b30 ?assign@?$basic_string@GU?$char_traits@G@std@@V?$allocator@G@2@@std@@QAEAAV12@ABV12@II@Z
// INSTANCE: FLATOUT 0x00477c40 ?erase@?$basic_string@GU?$char_traits@G@std@@V?$allocator@G@2@@std@@QAEAAV12@II@Z
// INSTANCE: FLATOUT 0x00477cc0 ?_Copy@?$basic_string@GU?$char_traits@G@std@@V?$allocator@G@2@@std@@IAEXII@Z

Event *CreateEvent(int type, const void *data, int unk8);	// 0x004e5690

// name: inferred - the same steps are expanded in OnInit 0x4e3da0, Hide 0x4e3f30 and others, while Show 0x4e3ec0 calls CreateEvent
inline Event *NewEvent(int type, const void *data, int unk8)
{
	Event *event = (Event *)g_eventPool.Alloc();
	event->m_type = type;
	event->m_data.m_data = data;
	event->m_data.m_unk4 = unk8;
	return event;
}

// name: inferred - the userdata of a window holds a pointer to it
inline Window *GetWindow(lua_State *L, int index) { return *(Window **)lua_touserdata(L, index); }

inline const wchar_t *GetString(unsigned int index)
{
	if (g_stringTable && index < g_stringTable->m_count)
		return g_stringTable->m_entries[index].m_text;
	return g_missingText;
}

// name: inferred - inlined in SetFocus, ShowWindow, HideWindow and the functions that send script events
inline WindowManager *WindowManager::Get() { return g_windowManager; }

inline void WindowManager::PostEvent(Event *event, Window *window)
{
	event->m_window = window;
	event->m_unk14 = 0;
	m_events.push_back(event);
}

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
