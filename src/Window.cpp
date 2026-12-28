// Script functions of the windows and their controls.
// File name: string - "Window" and the control names are class names of the menu scripts; address order 0x4ddb00..0x4ee750.
#include "Window.h"
#include "Application.h"
#include "FullScreenImage.h"
#include "InputHandler.h"
#include "RenderDevice.h"
#include "Sound.h"
#include "Texture.h"
#include "VirtualKeyboard.h"
#include "ScriptHost.h"
#include <math.h>
#include <stdio.h>

float g_textScaleX = 1.0f;
float g_textScaleY = 1.0f;
WindowManager *g_windowManager;
MemoryPool g_eventPool(sizeof(Event), 128, POOL_SAME);
int StaticText::s_ownedByScripts = 1;
int Button::s_ownedByScripts = 1;
int ButtonGroup::s_ownedByScripts = 1;
int Frame::s_ownedByScripts = 1;
int ListBox::s_ownedByScripts = 1;
int ColorButton::s_ownedByScripts = 1;
int List::s_ownedByScripts = 1;
int Slider::s_ownedByScripts = 1;
int CheckBox::s_ownedByScripts = 1;
int EditText::s_ownedByScripts = 1;
int StatusBar::s_ownedByScripts = 1;
int ProgressBar::s_ownedByScripts = 1;
unsigned int Window::s_nextHandle;
const Color *g_cornerColors;
int g_useCornerColors;
const char *g_borderImages[9] =
{
	"border_upleft", "border_up", "border_upright", "border_left", "border_right", "border_downleft", "border_down", "border_downright",
	"window_background"
};
const char *WindowManager::s_className;
unsigned int WindowManagerUsers::s_numUsers;
const char *StaticText::s_className;
const char *Button::s_className;
const char *ButtonGroup::s_className;
const char *Frame::s_className;
const char *ListBox::s_className;
const char *List::s_className;
const char *ColorButton::s_className;
const char *Slider::s_className;
const char *CheckBox::s_className;
const char *EditText::s_className;
const char *StatusBar::s_className;
const char *ProgressBar::s_className;

// EXPANDED: FLATOUT 0x0045e280 0x004df1c0 0x004e4bf0
// name: inferred - packs the four parts; in a file without /Oa: 0x45e280 reads the item text again after a call
Color::Color(int r, int g, int b, int a)
{
	m_value = (a << 24) | ((r & 0xFF) << 16) | ((g & 0xFF) << 8) | (b & 0xFF);
}

// FUNCTION: FLATOUT 0x004dd0e0
// name: inferred - constructor, stores the virtual table 0x665290
WindowManager::WindowManager()
{
	m_menuActive = 0;
	m_cursor = NULL;
	m_font = NULL;
	m_unk24 = 1;
	g_textScaleX = 1.0f;
	g_textScaleY = 1.0f;
	m_numCreated = 0;
	m_unk2C = 0;
	m_unkD0 = 0;
	m_emptyMaterial = NULL;
	m_systemHandler = new SystemEventHandler;
	m_keyHandler = new KeyEventHandler;
	m_mouseHandler = new MouseEventHandler;
	m_windowHandler = new WindowEventHandler;
	m_soundCallback = NULL;
	m_L = NULL;
	m_styles.Clear();
	m_rootWindow = NULL;
	m_focus = NULL;
	m_exclusive = NULL;
	m_defaultStyle = NULL;
	m_statusText = "Ready.";
	m_menuFinished = 0;
	m_menuResult = -1;
	m_cursorOffset = Vector2(0.0f, 0.0f);
}

// FUNCTION: FLATOUT 0x004dd2c0
// name: inferred - destructor
WindowManager::~WindowManager()
{
	lua_State *L = m_L;
	if (L && s_className)
	{
		UnregisterLuaClass(L, s_className);
		lua_pushstring(L, s_className);
		lua_pushnil(L);
		lua_rawset(L, LUA_GLOBALSINDEX);
		s_className = NULL;
	}
	if (m_emptyMaterial)
	{
		delete m_emptyMaterial;
		m_emptyMaterial = NULL;
	}
	delete m_rootWindow;
	for (WindowStyle **style = m_styles.Begin(); style != m_styles.End(); style++)
		delete *style;
	for (Resource **resource = m_resources.Begin(); resource != m_resources.End(); resource++)
		delete *resource;
	while (!m_events.empty())
		m_events.pop_front();
	m_windows.Clear();
	m_resources.Clear();
	m_styles.Clear();
	if (m_defaultStyle)
	{
		delete m_defaultStyle;
		m_defaultStyle = NULL;
	}
	if (m_systemHandler)
	{
		delete m_systemHandler;
		m_systemHandler = NULL;
	}
	if (m_keyHandler)
	{
		delete m_keyHandler;
		m_keyHandler = NULL;
	}
	if (m_mouseHandler)
	{
		delete m_mouseHandler;
		m_mouseHandler = NULL;
	}
	if (m_windowHandler)
	{
		delete m_windowHandler;
		m_windowHandler = NULL;
	}
}

// FUNCTION: FLATOUT 0x004dd570
// name: inferred - gives the scripts the object "wm" and its functions, then makes the first windows and resources
void WindowManager::Init(lua_State *L, int unk)
{
	m_timer.Reset();
	m_unk2C = unk;
	m_L = L;
	LuaState lua(L);
	m_unk14 = lua_gettop(L);
	if (!m_unk2C)
	{
		lua_newtable(L);
		int table = lua_gettop(L);
		lua_pushstring(L, "__mode");
		lua_pushstring(L, "v");
		lua_settable(L, table);
		lua_pushvalue(L, table);
		lua_setmetatable(L, table);
		lua_pushstring(L, "wmWeakRef");
		lua_pushvalue(L, table);
		lua_settable(L, LUA_REGISTRYINDEX);
	}
	RegisterObject(L, "wm");
	AddClassFunctions(L, s_className, g_windowManagerFunctions);

	int top = lua_gettop(L);
	if (!lua.LoadBuffer(g_windowFunctionsScript, sizeof(g_windowFunctionsScript), "WindowFunctions"))
		lua_pcall(L, 0, LUA_MULTRET, 0);
	lua_settop(L, top);
	RegisterClasses();

	m_defaultStyle = new WindowStyle("default");
	m_rootWindow = new RootWindow;
	m_focus = m_rootWindow;
	m_exclusive = NULL;
	m_rootWindow->SetPosition(0.0f, 0.0f);
	m_rootWindow->SetSize(640.0f, 480.0f);
	g_textScaleX = 1.0f;
	g_textScaleY = 1.0f;
	m_emptyMaterial = new Material("empty");
	m_emptyMaterial->m_unk14 = 1;
	m_emptyMaterial->m_flags = 2;
	Resource *cursor = new Resource("mousecursor1", 5, "data/menu/mousecursor.tga", 2, NULL);
	AddResource(cursor);
	m_cursor = cursor;
	m_unk24 = 1;
}

// FUNCTION: FLATOUT 0x004dd820
// name: inferred - registers the script classes of the windows and the constants they use
void WindowManager::RegisterClasses()
{
	RegisterResourceTypes();
	StaticText::Register(m_L);
	Button::Register(m_L);
	ButtonGroup::Register(m_L);
	Frame::Register(m_L);
	ListBox::Register(m_L);
	InputHandler::Register(m_L);
	lua_State *L = m_L;
	SetNumber(L, LUA_GLOBALSINDEX, "TITLE_CENTER_NONE", TITLE_CENTER_NONE);
	SetNumber(L, LUA_GLOBALSINDEX, "TITLE_CENTER_X", TITLE_CENTER_X);
	SetNumber(L, LUA_GLOBALSINDEX, "TITLE_CENTER_Y", TITLE_CENTER_Y);
	SetNumber(L, LUA_GLOBALSINDEX, "TITLE_CENTER_XY", TITLE_CENTER_XY);
	if (!m_unk2C)
	{
		VirtualKeyboard::Register(m_L);
		L = m_L;
		lua_register(L, "wmNewWindowStyle", wmNewWindowStyle);
		ColorButton::Register(m_L);
		List::Register(m_L);
		Slider::Register(m_L);
		CheckBox::Register(m_L);
		EditText::Register(m_L);
		StatusBar::Register(m_L);
		ProgressBar::Register(m_L);
	}
}

// FUNCTION: FLATOUT 0x004dd960
// name: inferred - stores the text and the position that 0x4dde70 draws once
void WindowManager::SetToolTip(const char *text, const Vector2 &position)
{
	m_toolTip = text;
	m_toolTipPosition = position;
	m_showToolTip = 1;
}

// FUNCTION: FLATOUT 0x004dd9a0
// name: inferred - what the script function RemoveWindow calls
void WindowManager::RemoveWindow(Window *window)
{
	if (m_focus == window)
		m_focus = NULL;
	RemoveEvents(window);
	Window **position = FindInList(m_windows, window);
	if (position != m_windows.End())
	{
		m_windows.Erase(position);
	}
}

// FUNCTION: FLATOUT 0x004dda00
// name: inferred - what the script function GetWindow calls, compares check sums of the names
Window *WindowManager::GetWindowByName(const char *name)
{
	if (name)
	{
		unsigned int hash = Crc32(name, strlen(name), NULL);
		for (Window **window = m_windows.Begin(); window != m_windows.End(); window++)
		{
			if (hash == (*window)->m_nameHash)
				return *window;
		}
	}
	return NULL;
}

// FUNCTION: FLATOUT 0x004dda50
// name: inferred - what the script function SetFocus calls
void WindowManager::SetFocus(Window *window)
{
	Window *focus = m_focus;
	if (HasWindow(focus))
		focus->OnFocusLost();
	if (window)
	{
		m_focus = window;
		m_focus->OnFocus();
	}
	else
		m_focus = m_rootWindow;
}

// FUNCTION: FLATOUT 0x004dda90
// name: inferred - adds a font that is loaded already
Resource *WindowManager::AddFont(const char *name, const void *font)
{
	Resource *resource = new Resource(name, RESOURCE_FONT, NULL, 5, font);
	AddResource(resource);
	return resource;
}

// FUNCTION: FLATOUT 0x004ddb00
// name: inferred - body of the script function AttachResource
void WindowManager::AttachResource(Window *window, void *resource)
{
	Event *event = MakeEvent(EVENT_ATTACH_RESOURCE, resource, 0);
	if (!window)
		HandleEvent(event, 0);
	else
		window->HandleEvent(event, 0);
}

// FUNCTION: FLATOUT 0x004ddb70
// name: inferred - what the script function DeleteResource calls
void WindowManager::DeleteResource(Resource *resource)
{
	for (Resource **position = m_resources.Begin(); position != m_resources.End(); position++)
	{
		if (resource == *position)
		{
			m_resources.Erase(position);
			delete resource;
			return;
		}
	}
}

// FUNCTION: FLATOUT 0x004ddbd0
// name: inferred - what the script function GetResource calls
Resource *WindowManager::FindResourceByName(const char *name)
{
	for (Resource **i = m_resources.Begin(); i != m_resources.End(); i++)
	{
		Resource *resource = *i;
		if (strcmp(resource->m_name.c_str(), name) == 0)
			return resource;
	}
	return NULL;
}

// FUNCTION: FLATOUT 0x004ddc40
// name: inferred - loads the resources that wait for it, 0x462150 calls it with 0
int WindowManager::LoadResources(int unused)
{
	for (Resource **resource = m_resources.Begin(); resource != m_resources.End(); resource++)
		if (!(*resource)->Load(unused))
			return 0;
	return 1;
}

// FUNCTION: FLATOUT 0x004ddc80
// name: inferred - returns the style with the given name, the default style if there is none
WindowStyle *WindowManager::FindStyle(const char *name)
{
	if (!name)
		return NULL;
	for (WindowStyle **style = m_styles.Begin(); style != m_styles.End(); style++)
	{
		if ((*style)->m_name && strcmp(name, (*style)->m_name) == 0)
			return *style;
	}
	return m_defaultStyle;
}

// FUNCTION: FLATOUT 0x004ddd00
// name: inferred - event without a window, it goes to the focus window or to the default one
void WindowManager::HandleEvent(Event *event, int unk)
{
	m_systemHandler->HandleEvent(NULL, event);
	if (event->m_type == 1 || event->m_type == 2 || event->m_type == 4 || event->m_type == 3 || event->m_type == 5)
	{
		m_cursorArea.m_position.x = event->m_data.m_position[0];
		m_cursorArea.m_position.y = event->m_data.m_position[1];
	}
	if (m_exclusive)
		m_exclusive->HandleEvent(event, unk);
	else
		m_rootWindow->HandleEvent(event, unk);
}

// FUNCTION: FLATOUT 0x004ddd60
// name: inferred - sends a pressed key to the focus window
void WindowManager::PostKeyEvent(int character, int key, int flags)
{
	if (m_focus)
	{
		Event *event = NewKeyEvent(EVENT_KEY_PRESSED, character, key, flags);
		PostEvent(m_focus, event);
	}
	else
	{
		Event *event = NewKeyEvent(EVENT_KEY_PRESSED, character, key, flags);
		PostEvent(NULL, event);
	}
}

// FUNCTION: FLATOUT 0x004dde30
// name: inferred - time in seconds, the clock runs in milliseconds
float WindowManager::GetTime() const
{
	return m_timer.m_time * 0.001f;
}

// FUNCTION: FLATOUT 0x004dde50
// name: inferred - every window has one of 8 layers
void WindowManager::Draw()
{
	if (!m_menuActive)
		return;
	for (int layer = 0; layer < 8; layer++)
		DrawLayer(layer);
}

// FUNCTION: FLATOUT 0x004dde70
// name: inferred - draws the windows of one layer, the last one also gets the mouse cursor and the tool tip
void WindowManager::DrawLayer(int layer)
{
	if (!m_menuActive)
		return;
	m_rootWindow->Draw(layer);
	if (layer != 7)
		return;
	if (m_cursor && m_unk24)
	{
		WindowArea area;
		area.m_position.x = m_cursorArea.m_position.x - m_cursorOffset.x;
		area.m_position.y = m_cursorArea.m_position.y - m_cursorOffset.y;
		area.m_size.x = m_cursorArea.m_size.x;
		area.m_size.y = m_cursorArea.m_size.y;
		m_cursor->Draw(area, NULL, 1.0f, 1.0f);
	}
	if (m_showToolTip)
	{
		Resource *resource = m_font;
		Font *font = resource->m_renderer;
		WindowArea area;
		area.m_position.x = m_toolTipPosition.x + 6.0f;
		area.m_position.y = m_toolTipPosition.y - 20.0f;
		area.m_size.x = font->GetTextWidth(L"%S", m_toolTip.c_str()) + 12.0f;
		area.m_size.y = 20.0f;
		Color color;
		color.m_value = 0x7F7F7F7F;
		DrawRectangle(area, &color);
		area.m_position.x = (m_toolTipPosition.x + 12.0f) * g_textScaleX;
		area.m_position.y = (m_toolTipPosition.y - 18.0f) * g_textScaleY;
		area.m_size.x *= g_textScaleX;
		area.m_size.y *= g_textScaleX;
		const char *text = m_toolTip.c_str();
		if (resource->m_type == RESOURCE_FONT)
		{
			Font *renderer = resource->m_renderer;
			float scaleX = renderer->m_scaleX;
			float scaleY = renderer->m_scaleY;
			Color textColor = resource->m_color;
			renderer->m_color = textColor;
			renderer->m_scaleX = g_textScaleX;
			renderer->m_scaleY = g_textScaleY;
			g_useCornerColors = 0;
			renderer->DrawFormatted(area.m_position.x, area.m_position.y, L"%S", text);
			renderer->m_scaleX = scaleX;
			renderer->m_scaleY = scaleY;
		}
		m_showToolTip = 0;
	}
}

// FUNCTION: FLATOUT 0x004de070
// name: inferred - what the script function ActivateWindow calls
void WindowManager::ActivateWindow(Window *window)
{
	if (window)
	{
		m_rootWindow->AddChild(window);
		PostEvent(window, MakeEvent(EVENT_SHOW_WINDOW, NULL, 0));
	}
}

// FUNCTION: FLATOUT 0x004de0b0
// name: inferred - puts an event for a window into the queue
void WindowManager::PostEvent(Window *window, Event *event, int unk)
{
	event->m_window = window;
	event->m_unk14 = unk;
	m_events.push_back(event);
}

// EXPANDED: FLATOUT 0x00462900 0x00463180
// name: inferred - updates the timer and hands out the waiting events while a menu is open
void WindowManager::Update()
{
	if (m_menuActive)
	{
		m_timer.Update();
		DispatchEvents();
	}
}

// FUNCTION: FLATOUT 0x004de0d0
// name: inferred - gives the waiting events to their windows, then the reposted ones wait for the next call
void WindowManager::DispatchEvents()
{
	if (!m_menuActive)
		return;
	while (!m_events.empty())
	{
		Event *event = m_events.front();
		m_currentEvent = event;
		m_events.pop_front();
		Window *window = event->m_window;
		int unk = event->m_unk14;
		if (!window)
		{
			m_systemHandler->HandleEvent(NULL, event);
			if (event->m_type == EVENT_MOUSE_1 || event->m_type == EVENT_MOUSE_2 || event->m_type == EVENT_MOUSE_4
				|| event->m_type == EVENT_MOUSE_3 || event->m_type == EVENT_MOUSE_5)
			{
				m_cursorArea.m_position.x = event->m_data.m_position[0];
				m_cursorArea.m_position.y = event->m_data.m_position[1];
			}
			if (m_exclusive)
				m_exclusive->HandleEvent(event, unk);
			else
				m_rootWindow->HandleEvent(event, unk);
		}
		else
		{
			window->HandleEvent(event, unk);
		}
	}
	g_eventPool.Reset();
	m_currentEvent = NULL;
	while (!m_repostedEvents.empty())
	{
		Event *event = m_repostedEvents.front();
		Event *copy = (Event *)g_eventPool.Alloc();
		copy->m_type = event->m_type;
		copy->m_unk14 = event->m_unk14;
		copy->m_window = event->m_window;
		copy->m_data = event->m_data;
		PostEvent(copy->m_window, copy, copy->m_unk14);
		m_repostedEvents.pop_front();
		delete event;
	}
}

// FUNCTION: FLATOUT 0x004de2e0
// name: inferred - takes the events of a window out of both queues, the others keep their order
void WindowManager::RemoveEvents(Window *window)
{
	PointerList<Event *> events;
	while (!m_events.empty())
	{
		Event *event = m_events.front();
		if (event->m_window != window)
			events.Add(event);
		else
			g_eventPool.Free(event);
		m_events.pop_front();
	}
	Event **event;
	for (event = events.Begin(); event != events.End(); event++)
		m_events.push_back(*event);
	events.Clear();
	while (!m_repostedEvents.empty())
	{
		Event *event = m_repostedEvents.front();
		if (event->m_window != window)
			events.Add(event);
		else
			delete event;
		m_repostedEvents.pop_front();
	}
	for (event = events.Begin(); event != events.End(); event++)
		m_repostedEvents.push_back(*event);
}

// FUNCTION: FLATOUT 0x004de570
// name: inferred - what the script function RepostEvent calls
void WindowManager::RepostEvent()
{
	if (m_currentEvent)
	{
		Event *event = new Event;
		event->m_type = m_currentEvent->m_type;
		event->m_unk14 = m_currentEvent->m_unk14;
		event->m_window = m_currentEvent->m_window;
		event->m_data = m_currentEvent->m_data;
		m_repostedEvents.push_back(event);
	}
}

// FUNCTION: FLATOUT 0x004de600
// name: script - "RepostEvent"
int WindowManager::RepostEvent(lua_State *L)
{
	WindowManager::Get()->RepostEvent();
	return 0;
}

// FUNCTION: FLATOUT 0x004de610
// name: script - "SetFocus"
int WindowManager::SetFocus(lua_State *L)
{
	WindowManager *manager = g_windowManager;
	int index = lua_gettop(L);
	if (lua_type(L, index) == LUA_TNIL)
	{
		lua_pushstring(L, "wmDeactivateWindow: Invalid parameter 1");
		lua_error(L);
		return 0;
	}
	Window *window = NULL;
	if (lua_isuserdata(L, index))
		window = ::GetWindow(L, index);
	manager->SetFocus(window);
	return 0;
}

// FUNCTION: FLATOUT 0x004de680
// name: script - "GetFocus"
int WindowManager::GetFocus(lua_State *L)
{
	Window *window = g_windowManager->m_focus;
	if (window)
		PushBoundObject(L, window);
	else
		lua_pushnil(L);
	return 1;
}

// FUNCTION: FLATOUT 0x004de6c0
// name: script - "SetStatusText"
int WindowManager::SetStatusText(lua_State *L)
{
	const char *text = LuaValue(L, 1).ToString();
	g_windowManager->PostEvent(NULL, MakeEvent(EVENT_STATUS_TEXT, text, 0));
	return 0;
}

// FUNCTION: FLATOUT 0x004de740
// name: script - "NewResource"
int WindowManager::NewResource(lua_State *L)
{
	WindowManager *manager = g_windowManager;
	if (lua_gettop(L) < 3)
	{
		lua_pushstring(L, "wmNewResource: Invalid number of arguments");
		lua_error(L);
	}
	int type = LuaValue(L, 1).ToInt();
	const char *name = lua_tostring(L, 2);
	const char *fileName = lua_tostring(L, 3);
	Resource *resource = manager->FindResourceByName(name);
	if (!resource)
	{
		if (type == 4)
		{
			Color color;
			color.m_red = LuaValue(L, 4)[1].ToInt();
			color.m_green = LuaValue(L, 4)[2].ToInt();
			color.m_blue = LuaValue(L, 4)[3].ToInt();
			color.m_alpha = LuaValue(L, 4)[4].ToInt();
			resource = new Resource(name, type, fileName, 2, &color);
		}
		else
			resource = new Resource(name, type, fileName, 0, NULL);
		manager->AddResource(resource);
	}
	lua_pushlightuserdata(L, resource);
	return 1;
}

// FUNCTION: FLATOUT 0x004de940
// name: script - "SetSubCoordinates"
int WindowManager::SetSubCoordinates(lua_State *L)
{
	LuaStackGuard guard(L);
	if (lua_type(L, 1) == LUA_TNIL)
	{
		lua_pushstring(L, "wmSetSubCoordinates: Invalid parameter 1");
		lua_error(L);
		return 0;
	}
	if (lua_isuserdata(L, 1))
	{
		Resource *resource = (Resource *)lua_touserdata(L, 1);
		if (resource && lua_type(L, 2) == LUA_TTABLE)
		{
			LuaValue coordinates(L, 2);
			float x = coordinates[1].ToFloat();
			float y = coordinates[2].ToFloat();
			float width = coordinates[3].ToFloat();
			float height = coordinates[4].ToFloat();
			resource->m_subArea.SetPosition(x, y);
			resource->m_subArea.SetSize(width, height);
		}
	}
	return 0;
}

// FUNCTION: FLATOUT 0x004dea60
// name: script - "SetOriginalImageSize"
int WindowManager::SetOriginalImageSize(lua_State *L)
{
	LuaStackGuard guard(L);
	if (lua_type(L, 1) == LUA_TNIL)
	{
		lua_pushstring(L, "wmSetOriginalImageSize: Invalid parameter 1");
		lua_error(L);
		return 0;
	}
	if (lua_isuserdata(L, 1))
	{
		Resource *resource = (Resource *)LuaValue(L, 1).ToUserData();
		if (resource && lua_type(L, 2) == LUA_TTABLE)
		{
			float width = LuaValue(L, 2)[1].ToFloat();
			float height = LuaValue(L, 2)[2].ToFloat();
			resource->m_originalHeight = height;
			resource->m_originalWidth = width;
		}
	}
	return 0;
}

// FUNCTION: FLATOUT 0x004deb20
// name: script - "GetResource"
int WindowManager::GetResource(lua_State *L)
{
	Resource *resource = g_windowManager->FindResourceByName(lua_tostring(L, 1));
	if (resource)
		lua_pushlightuserdata(L, resource);
	else
		lua_pushnil(L);
	return 1;
}

// FUNCTION: FLATOUT 0x004deb60
// name: script - "GetResourceSize"
int WindowManager::GetResourceSize(lua_State *L)
{
	if (lua_type(L, 1) == LUA_TNIL)
	{
		lua_pushstring(L, "wmGetResourceSize: Invalid parameter 1");
		lua_error(L);
		return 0;
	}
	if (lua_isuserdata(L, 1))
	{
		Resource *resource = (Resource *)lua_touserdata(L, 1);
		lua_newtable(L);
		int table = lua_gettop(L);
		lua_pushnumber(L, 1);
		lua_pushnumber(L, resource->GetWidth());
		lua_settable(L, table);
		lua_pushnumber(L, 2);
		lua_pushnumber(L, resource->GetHeight());
		lua_settable(L, table);
	}
	else
		lua_pushnil(L);
	return 1;
}

// FUNCTION: FLATOUT 0x004dec20
// name: script - "DeleteResource"
int WindowManager::DeleteResource(lua_State *L)
{
	WindowManager *manager = g_windowManager;
	if (lua_type(L, 1) == LUA_TNIL)
	{
		lua_pushstring(L, "wmDeleteResource: Invalid parameter 1");
		lua_error(L);
		return 0;
	}
	if (lua_isuserdata(L, 1))
		manager->DeleteResource((Resource *)lua_touserdata(L, 1));
	return 0;
}

// FUNCTION: FLATOUT 0x004dec80
// name: script - "ActivateWindow"
int WindowManager::ActivateWindow(lua_State *L)
{
	int index = lua_gettop(L);
	if (lua_type(L, index) == LUA_TNIL)
	{
		lua_pushstring(L, "wmActivateWindow: Invalid parameter 1");
		lua_error(L);
		return 0;
	}
	if (lua_isuserdata(L, index))
	{
		Window *window = ::GetWindow(L, index);
		if (window)
			g_windowManager->ActivateWindow(window);
	}
	return 0;
}

// FUNCTION: FLATOUT 0x004decf0
// name: script - "DeactivateWindow"
int WindowManager::DeactivateWindow(lua_State *L)
{
	int index = lua_gettop(L);
	if (lua_type(L, index) == LUA_TNIL)
	{
		lua_pushstring(L, "wmDeactivateWindow: Invalid parameter 1");
		lua_error(L);
		return 0;
	}
	if (lua_isuserdata(L, index))
	{
		Window *window = ::GetWindow(L, index);
		if (window)
			g_windowManager->m_rootWindow->RemoveChild(window);
	}
	return 0;
}

// FUNCTION: FLATOUT 0x004ded60
// name: script - "RemoveWindow"
int WindowManager::RemoveWindow(lua_State *L)
{
	Window *window = ::GetWindow(L, 1);
	if (window)
		g_windowManager->RemoveWindow(window);
	return 0;
}

// FUNCTION: FLATOUT 0x004ded90
// name: script - "QuitMenu"
int WindowManager::QuitMenu(lua_State *L)
{
	WindowManager::Get()->QuitMenu(LuaValue(L, 1).ToInt());
	return 0;
}

// FUNCTION: FLATOUT 0x004dedd0
// name: script - "SetExclusive"
int WindowManager::SetExclusive(lua_State *L)
{
	if (!lua_isuserdata(L, 1))
	{
		WindowManager *manager = g_windowManager;
		if (manager->m_exclusive)
			manager->m_exclusive->m_unkE0_5 = false;
		manager->m_exclusive = NULL;
		return 0;
	}
	WindowManager *manager = g_windowManager;
	if (manager->m_exclusive)
		manager->m_exclusive->m_unkE0_5 = false;
	manager->m_exclusive = ::GetWindow(L, 1);
	g_windowManager->m_exclusive->m_unkE0_5 = true;
	return 0;
}

// FUNCTION: FLATOUT 0x004dee50
// name: script - "EnterMenu"
int WindowManager::EnterMenu(lua_State *L)
{
	WindowManager::Get()->EnterMenu(lua_tostring(L, 1));
	return 0;
}

// FUNCTION: FLATOUT 0x004dee80
// name: script - "GetMenuResult"
int WindowManager::GetMenuResult(lua_State *L)
{
	lua_pushnumber(L, (lua_Number)g_windowManager->m_menuResult);
	return 1;
}

// FUNCTION: FLATOUT 0x004deea0
// name: script - "GetWindow"
int WindowManager::GetWindow(lua_State *L)
{
	Window *window = g_windowManager->GetWindowByName(luaL_checkstring(L, 1));
	if (window)
		PushBoundObject(L, window);
	else
		lua_pushnil(L);
	return 1;
}

// FUNCTION: FLATOUT 0x004deef0
// name: script - "GetWindowByHandle"
int WindowManager::GetWindowByHandle(lua_State *L)
{
	const char *text = luaL_checkstring(L, 1);
	unsigned int handle = strtoul(text, NULL, 10);
	Window *window = g_windowManager->GetWindowByHandle(handle);
	if (window)
		PushBoundObject(L, window);
	else
		lua_pushnil(L);
	return 1;
}

// FUNCTION: FLATOUT 0x004def60
// name: script - "SetTextInput"
int WindowManager::SetTextInput(lua_State *L)
{
	size_t length;
	const wchar_t *text;
	if (lua_type(L, 1) == LUA_TNUMBER)
		text = GetPhrase((unsigned int)lua_tonumber(L, 1));
	else
		text = (const wchar_t *)luaL_checklstring(L, 1, &length);
	WindowManager::Get()->m_textInput = text;
	return 0;
}

// FUNCTION: FLATOUT 0x004defe0
// name: script - "GetTextInput"
int WindowManager::GetTextInput(lua_State *L)
{
	const wchar_t *text = g_windowManager->m_textInput.c_str();
	int size = 0;
	for (int i = 0; text[i]; i++)
		size += sizeof(wchar_t);
	lua_pushlstring(L, (const char *)text, size);
	return 1;
}

// FUNCTION: FLATOUT 0x004df030
// name: script - "ResetTextInput"
int WindowManager::ResetTextInput(lua_State *L)
{
	WindowManager::Get()->SetTextInput(L"");
	return 0;
}

// FUNCTION: FLATOUT 0x004df060
// name: script - "GetTextWidth"
int WindowManager::GetTextWidth(lua_State *L)
{
	WideString text;
	if (lua_type(L, 1) == LUA_TNUMBER)
		text = GetPhrase(LuaValue(L, 1).ToInt());
	else
		text = (const wchar_t *)lua_tostring(L, 1);
	Font *font = ((Resource *)LuaValue(L, 2).ToUserData())->m_renderer;
	LuaState lua(L);
	lua.PushNumber(font->GetTextWidth(text.c_str()));
	return 1;
}

// FUNCTION: FLATOUT 0x004df150
// name: script - "SetResourceFade"
int WindowManager::SetResourceFade(lua_State *L)
{
	Resource *resource = (Resource *)lua_touserdata(L, 1);
	int fading = (unsigned int)luaL_checknumber(L, 2) != 0;
	if (resource)
	{
		resource->m_fading = fading;
		if (fading)
			resource->m_fadeStart = g_windowManager->m_timer.m_time * 0.001f;
	}
	return 0;
}

// FUNCTION: FLATOUT 0x004df1c0
// name: script - "SetResourceColor"
int WindowManager::SetResourceColor(lua_State *L)
{
	Resource *resource = (Resource *)LuaValue(L, 1).ToUserData();
	LuaValue color(L, 2);
	int r = color[1].ToInt();
	int g = color[2].ToInt();
	int b = color[3].ToInt();
	int a = color[4].ToInt();
	resource->m_color.Set(Color(r, g, b, a).m_value);
	return 0;
}

// FUNCTION: FLATOUT 0x004df5c0
// name: inferred - reads the table that BindObject fills
int PushBoundObject(lua_State *L, void *object)
{
	char key[16];
	int top = lua_gettop(L);
	lua_pushliteral(L, "ClassBind");
	lua_rawget(L, LUA_REGISTRYINDEX);
	sprintf(key, "%x", object);
	lua_pushstring(L, key);
	lua_rawget(L, -2);
	lua_remove(L, -2);
	return lua_gettop(L) - top;
}

// FUNCTION: FLATOUT 0x004df6b0
// name: inferred - true when the two areas do not overlap, used before drawing a child
int WindowArea::IsOutside(const WindowArea &other) const
{
	return m_size.x + m_position.x < other.m_position.x
		|| m_size.y + m_position.y < other.m_position.y
		|| other.m_position.x + (other.m_size.x + m_position.x) < m_position.x
		|| other.m_position.y + (other.m_size.y + m_position.y) < m_position.y;
}

// FUNCTION: FLATOUT 0x004e2060
// name: inferred - sets the script constants for the types of resources
void RegisterResourceTypes()
{
	lua_State *L = g_windowManager->m_L;
	SetNumber(L, LUA_GLOBALSINDEX, "BITMAP", RESOURCE_BITMAP);
	SetNumber(L, LUA_GLOBALSINDEX, "BITMAP_ACTIVE", RESOURCE_BITMAP_ACTIVE);
	SetNumber(L, LUA_GLOBALSINDEX, "BITMAP_INACTIVE", RESOURCE_BITMAP_INACTIVE);
	SetNumber(L, LUA_GLOBALSINDEX, "BITMAP_LARGE", RESOURCE_BITMAP_LARGE);
	SetNumber(L, LUA_GLOBALSINDEX, "SUBBITMAP", RESOURCE_SUBBITMAP);
	SetNumber(L, LUA_GLOBALSINDEX, "FONT", RESOURCE_FONT);
	SetNumber(L, LUA_GLOBALSINDEX, "COLOR", RESOURCE_COLOR);
}

// FUNCTION: FLATOUT 0x004e2160
// name: inferred - constructor, stores the virtual table 0x6657b4. A font, a color and an image that is made elsewhere come in data.
Resource::Resource(const char *name, int type, const char *fileName, int loadState, const void *data)
{
	m_type = type;
	m_image = (Material *)data;
	m_name = name;
	m_ownsImage = false;
	m_hasSubCoordinates = false;
	m_texture = NULL;
	m_color.m_value = 0xFFFFFFFF;
	m_subArea.m_position.x = m_subArea.m_position.y = 0.0f;
	m_subArea.m_size.x = m_subArea.m_size.y = 0.0f;
	g_cornerColors = NULL;
	g_useCornerColors = 0;
	m_fading = 0;
	if (fileName)
		m_fileName = fileName;
	else
		m_fileName = "";
	m_loadState = loadState;
	if (m_type == RESOURCE_TEXTURE)
	{
		m_texture = (Texture *)data;
		Load();
		m_type = RESOURCE_BITMAP;
		m_ownsImage = true;
	}
	else if (m_type == RESOURCE_COLOR)
	{
		m_color = *(const Color *)data;
		m_loadState = RESOURCE_LOADED;
	}
	else
	{
		m_color.m_value = 0xFFFFFFFF;
		if (!data)
		{
			Load();
			m_ownsImage = true;
		}
	}
	if (m_type == RESOURCE_SUBBITMAP)
	{
		m_type = RESOURCE_BITMAP;
		m_hasSubCoordinates = true;
	}
}

// FUNCTION: FLATOUT 0x004e22b0
// name: inferred - destructor, stores the virtual table 0x6657b4
Resource::~Resource()
{
	if (m_ownsImage)
		Unload();
}

// FUNCTION: FLATOUT 0x004e2320
// name: inferred - width of the image, first value of GetResourceSize
float Resource::GetWidth() const
{
	float size = 0.0f;
	if (m_image)
	{
		switch (m_type)
		{
		case 0:
		case 1:
		case 2:
		case 5:
			if (m_hasSubCoordinates)
				size = m_originalWidth * m_subArea.m_size.x;
			else
				size = (float)m_image->m_texture->m_width;
			break;
		}
	}
	return size;
}

// FUNCTION: FLATOUT 0x004e2370
// name: inferred - height of the image or of the text, second value of GetResourceSize
float Resource::GetHeight() const
{
	float size = 0.0f;
	if (m_image)
	{
		switch (m_type)
		{
		case 0:
		case 1:
		case 2:
		case 5:
			if (m_hasSubCoordinates)
				size = m_originalHeight * m_subArea.m_size.y;
			else
				size = (float)m_image->m_texture->m_height;
			break;
		case 6:
		{
			Font *font = m_renderer;
			return font->m_scaleY * font->m_lineHeight;
		}
		}
	}
	return size;
}

// FUNCTION: FLATOUT 0x004e23e0
// name: inferred - loads the file or takes the texture
int Resource::Load(int unused)
{
	if (m_loadState != RESOURCE_LOADED)
	{
		switch (m_type)
		{
		case RESOURCE_BITMAP:
		case RESOURCE_BITMAP_ACTIVE:
		case RESOURCE_BITMAP_INACTIVE:
		case 5:
		{
			Material *image = new Material;
			image->m_name = m_name;
			image->m_texture = g_textureManager->Load(m_fileName.c_str(), 0, 0x26);
			image->m_unk40.Set(0.0f, 0.0f, 0.0f, 0.0f);
			image->m_unk50.Set(0.0f, 0.0f, 0.0f, 0.0f);
			image->m_unk14 = 1;
			image->m_flags |= 0x4E;
			g_windowManager->m_unk30 = 1;
			m_image = image;
			break;
		}
		case RESOURCE_BITMAP_LARGE:
			m_fullScreen = new FullScreenImage(m_fileName.c_str(), 1);
			break;
		case RESOURCE_TEXTURE:
		{
			Material *image = new Material;
			image->m_name = m_name;
			image->m_texture = m_texture;
			image->m_unk40.Set(0.0f, 0.0f, 0.0f, 0.0f);
			image->m_unk50.Set(0.0f, 0.0f, 0.0f, 0.0f);
			image->m_unk14 = 1;
			image->m_flags |= 0x4E;
			m_image = image;
			break;
		}
		case RESOURCE_SUBBITMAP:
		{
			Material *image = new Material;
			image->m_name = m_name;
			image->m_texture = g_textureManager->Load(m_fileName.c_str(), 0, 0x26);
			image->m_texture->m_references++;
			image->m_unk40.Set(0.0f, 0.0f, 0.0f, 0.0f);
			image->m_unk50.Set(0.0f, 0.0f, 0.0f, 0.0f);
			image->m_unk14 = 1;
			image->m_flags |= 0x4E;
			m_image = image;
			g_windowManager->m_unk30 = 1;
			break;
		}
		}
		m_loadState = RESOURCE_LOADED;
	}
	return 1;
}

// FUNCTION: FLATOUT 0x004e2640
// name: inferred - deletes what 0x4e23e0 made. Only a part of a bitmap has its own reference to the texture.
int Resource::Unload()
{
	Material *image = m_image;
	if (image && m_ownsImage)
	{
		switch (m_type)
		{
		case RESOURCE_BITMAP:
		case RESOURCE_BITMAP_ACTIVE:
		case RESOURCE_BITMAP_INACTIVE:
		case 5:
			if (m_hasSubCoordinates && image->m_texture)
			{
				image->m_texture->Release();
				image->m_texture = NULL;
			}
			delete image;
			m_image = NULL;
			break;
		case RESOURCE_TEXTURE:
			delete image;
			break;
		case RESOURCE_BITMAP_LARGE:
			delete (FullScreenImage *)image;
			break;
		}
	}
	return 1;
}

// FUNCTION: FLATOUT 0x004e26f0
// name: inferred - draws an image or the title in the area of the window, an image keeps its proportions if stretch is 0
void Window::DrawResource(Resource *resource, const Color *color, int stretch, float scaleX, float scaleY)
{
	if (!this)
		return;
	if (!resource->m_image)
		return;
	g_useCornerColors = GetProperty(10);
	WindowArea area;
	WindowArea target;
	area.m_position = GetScreenPosition();
	area.m_size = GetSize();
	if (g_useCornerColors)
		g_cornerColors = m_colors;
	else
		g_cornerColors = NULL;
	if (!stretch)
	{
		float width = resource->GetWidth();
		float height = resource->GetHeight();
		if (width > area.m_size.x || height > area.m_size.y)
		{
			float scale = area.m_size.x / width;
			float scaleHeight = area.m_size.y / height;
			scale = scale < scaleHeight ? scale : scaleHeight;
			width *= scale;
			height *= scale;
		}
		target.m_position.x = area.m_size.x * 0.5f + area.m_position.x - width * 0.5f;
		target.m_position.y = area.m_size.y * 0.5f + area.m_position.y - height * 0.5f;
		target.m_size.x = width;
		target.m_size.y = height;
	}
	else
	{
		target.m_position.x = area.m_position.x;
		target.m_position.y = area.m_position.y;
		target.m_size.x = area.m_size.x;
		target.m_size.y = area.m_size.y;
	}
	if (resource->m_type == RESOURCE_FONT)
	{
		Font *font = resource->m_renderer;
		font->m_flags &= ~3;
		if (m_flags.m_borders)
		{
			area.m_position.x += 10.0f;
			area.m_position.y += 10.0f;
			area.m_size.x -= 10.0f;
			area.m_size.y -= 10.0f;
		}
		target.m_position.x = g_textScaleX * area.m_position.x;
		target.m_position.y = g_textScaleY * area.m_position.y;
		target.m_size.x = g_textScaleX * area.m_size.x;
		target.m_size.y = g_textScaleY * area.m_size.y;
		float width = 0.0f;
		float height = 0.0f;
		float oldScaleX = font->m_scaleX;
		float oldScaleY = font->m_scaleY;
		font->m_scaleX = g_textScaleX;
		font->m_scaleY = g_textScaleY;
		font->GetTextSize(m_title.c_str(), &width, &height, 0);
		if (m_flags.m_titleCentering & TITLE_CENTER_Y)
			target.m_position.y += (target.m_size.y - height) * 0.5f;
		if (m_flags.m_titleCentering & TITLE_CENTER_X)
			target.m_position.x += (target.m_size.x - width) * 0.5f;
		font->m_scaleX = oldScaleX;
		font->m_scaleY = oldScaleY;
		if (color)
			DrawTextInArea(resource->m_renderer, m_title.c_str(), color, target, GetProperty(13));
		else
			DrawTextInArea(resource->m_renderer, m_title.c_str(), &resource->m_color, target, GetProperty(13));
	}
	else
	{
		resource->Draw(target, color, scaleX, scaleY);
	}
}

// FUNCTION: FLATOUT 0x004e2a30
// name: inferred - without a color the resource uses its own
void Resource::Draw(const WindowArea &area, const Color *color, float scaleX, float scaleY) const
{
	WindowArea target;
	WindowArea source;
	Material *image = m_image;
	if (!image)
		return;
	g_useCornerColors = 0;
	if (m_hasSubCoordinates)
	{
		source.m_position = m_subArea.m_position;
		source.m_size.x = m_subArea.m_size.x + m_subArea.m_position.x;
		source.m_size.y = m_subArea.m_size.y + m_subArea.m_position.y;
	}
	else
	{
		source.m_position.x = 0.0f;
		source.m_position.y = 0.0f;
		source.m_size.x = scaleX;
		source.m_size.y = scaleY;
	}
	switch (m_type)
	{
	case RESOURCE_BITMAP_LARGE:
		m_fullScreen->Draw(1.0f);
		break;
	case RESOURCE_BITMAP:
	case RESOURCE_BITMAP_ACTIVE:
	case RESOURCE_BITMAP_INACTIVE:
	case 7:
	{
		target.m_position.x = g_textScaleX * area.m_position.x;
		target.m_position.y = g_textScaleY * area.m_position.y;
		target.m_size.x = g_textScaleX * area.m_size.x;
		target.m_size.y = g_textScaleY * area.m_size.y;
		Color imageColor;
		if (color)
			imageColor = *color;
		else
			imageColor = m_color;
		DrawImage(target, source, image, &imageColor);
		if (m_fading)
		{
			imageColor.m_value = 0xFFFFFFFF;
			target.m_position = area.m_position;
			if (area.m_size.x == 72.0f && area.m_size.y == 48.0f)
			{
				target.m_size.x = 68.0f;
				target.m_size.y = 44.0f;
			}
			float brightness = cosf((g_windowManager->GetTime() - m_fadeStart) * 5.0f - 1.57079637f) + 1.0f;
			imageColor.m_value = ((unsigned int)((brightness * 0.25f) * 255.0f) << 24) | 0xE1AF00;
			DrawRectangle(target, &imageColor);
		}
		break;
	}
	case 5:
		target.m_position.x = g_textScaleX * area.m_position.x;
		target.m_position.y = g_textScaleY * area.m_position.y;
		target.m_size.x = (float)image->m_texture->m_width;
		target.m_size.y = (float)image->m_texture->m_height;
		if (color)
			DrawImage(target, source, image, color);
		else
			DrawImage(target, source, image, &m_color);
		break;
	case RESOURCE_COLOR:
		if (color)
			DrawRectangle(area, color);
		else
			DrawRectangle(area, &m_color);
		break;
	}
}

// FUNCTION: FLATOUT 0x004e2cd0
// name: inferred - the same with a part of the image, the area on the screen is rounded to whole pixels
void Resource::Draw(const WindowArea &area, const WindowArea &source, const Color *color) const
{
	WindowArea target;
	Material *image = m_image;
	if (!image)
		return;
	g_useCornerColors = 0;
	switch (m_type)
	{
	case RESOURCE_BITMAP_LARGE:
		m_fullScreen->Draw(1.0f);
		break;
	case RESOURCE_BITMAP:
	case RESOURCE_BITMAP_ACTIVE:
	case RESOURCE_BITMAP_INACTIVE:
	case 7:
	{
		target.m_position.x = floorf(g_textScaleX * area.m_position.x + 0.5f);
		target.m_position.y = floorf(g_textScaleY * area.m_position.y + 0.5f);
		target.m_size.x = floorf(g_textScaleX * area.m_size.x + 0.5f);
		target.m_size.y = floorf(g_textScaleY * area.m_size.y + 0.5f);
		Color imageColor;
		if (color)
			imageColor = *color;
		else
			imageColor = m_color;
		DrawImage(target, source, image, &imageColor);
		if (m_fading)
		{
			imageColor.m_value = 0xFFFFFFFF;
			target.m_position = area.m_position;
			if (area.m_size.x == 72.0f && area.m_size.y == 48.0f)
			{
				target.m_size.x = 68.0f;
				target.m_size.y = 44.0f;
			}
			float brightness = cosf((g_windowManager->GetTime() - m_fadeStart) * 5.0f - 1.57079637f) + 1.0f;
			imageColor.m_value = ((unsigned int)((brightness * 0.25f) * 255.0f) << 24) | 0xE1AF00;
			DrawRectangle(target, &imageColor);
		}
		break;
	}
	}
}

// FUNCTION: FLATOUT 0x004e2eb0
// name: inferred - fills an area with the image "white_transparent" 0x6657b8
void DrawRectangle(const WindowArea &area, const Color *color)
{
	g_windowManager->FindResourceByName("white_transparent")->Draw(area, color, 1.0f, 1.0f);
}

// FUNCTION: FLATOUT 0x004e2ee0
// name: inferred - nothing is drawn if the area is outside of the screen
void DrawImage(const WindowArea &target, const WindowArea &source, Material *image, const Color *color)
{
	float left = target.m_position.x;
	float top = target.m_position.y;
	float right = target.m_size.x + target.m_position.x;
	float bottom = target.m_size.y + target.m_position.y;
	RenderDevice *device = g_renderDevice;
	if (left > device->m_width || right < 0.0f || device->m_height < top || bottom < 0.0f)
		return;
	device->Unk40();
	device->SetMaterial(image);
	Quad quad;
	if (g_useCornerColors)
		quad.m_color = g_cornerColors[0];
	else
		quad.m_color = *color;
	quad.m_left = left;
	quad.m_top = top;
	quad.m_right = right;
	quad.m_bottom = bottom;
	quad.m_sourceLeft = source.m_position.x;
	quad.m_sourceTop = source.m_position.y;
	quad.m_sourceRight = source.m_size.x;
	quad.m_sourceBottom = source.m_size.y;
	device->DrawQuad(quad);
	device->Unk44();
}

// FUNCTION: FLATOUT 0x004e2ff0
// name: inferred - draws a text at the position of an area, with word wrap the lines have the width of the area
void DrawTextInArea(Font *font, const wchar_t *text, const Color *color, const WindowArea &area, int wordWrap)
{
	font->m_color = *color;
	float scaleX = font->m_scaleX;
	float scaleY = font->m_scaleY;
	font->m_scaleX = g_textScaleX;
	font->m_scaleY = g_textScaleY;
	if (!wordWrap)
		font->Draw(area.m_position.x, area.m_position.y, 0, 0.0f, text);
	else
		font->DrawWrapped(area.m_position.x, area.m_position.y, area.m_size.x, text);
	font->m_scaleX = scaleX;
	font->m_scaleY = scaleY;
}

// FUNCTION: FLATOUT 0x004e3070
// name: inferred - constructor of all window classes, stores the virtual table 0x665820
Window::Window(WindowType type)
{
	m_type = type;
	m_name[0] = 0;
	m_parent = NULL;
	ResetFlags();
	m_visible = true;
	m_focused = false;
	m_mouseOver = false;
	m_isSelected = false;
	m_unkE0_5 = false;
	m_unkEC = 1;
	SetCallback0(NULL, NULL);
	SetCallback1(NULL, NULL);
	SetMouseOverCallback(NULL, NULL);
	SetDrawCallback(NULL, NULL);
	m_toolTip = "";
	m_color.m_value = 0xFFFFFFFF;
	m_style = g_windowManager->m_defaultStyle;
	m_selected = NULL;
	m_handle = s_nextHandle++;
}

// FUNCTION: FLATOUT 0x004e31b0
// name: inferred - constructor for the windows of the menu items 0x4ee890. It differs from the first one in the bit m_unkE0, which it clears, and in
// m_callback0, which it leaves alone. How its parameters differed is not known, here it is the type of the number.
Window::Window(int type)
{
	m_type = type;
	m_name[0] = 0;
	m_parent = NULL;
	ResetFlags();
	m_visible = true;
	m_unkE0 = false;
	m_focused = false;
	m_mouseOver = false;
	m_isSelected = false;
	m_unkE0_5 = false;
	m_unkEC = 1;
	SetCallback1(NULL, NULL);
	SetMouseOverCallback(NULL, NULL);
	SetDrawCallback(NULL, NULL);
	m_toolTip = "";
	m_color.m_value = 0xFFFFFFFF;
	m_style = g_windowManager->m_defaultStyle;
	m_selected = NULL;
	m_handle = s_nextHandle++;
}

// FUNCTION: FLATOUT 0x004e32c0
// name: inferred - last step of every script constructor: takes the fields of the table on top of the stack, gives a name and joins the parent
void Window::Init(lua_State *L)
{
	SetFields(LuaValue(L));
	if (!m_name[0])
		SetName(g_windowManager->CreateWindowName());
	g_windowManager->AddWindow(this);
	if (m_parent)
		m_parent->AddChild(this);
	OnInit();
}

// FUNCTION: FLATOUT 0x004e33a0
// name: inferred - destructor, called by the deleting destructors of all window classes
Window::~Window()
{
	if (m_focused)
		g_windowManager->ResetFocus();
	RemoveAllChildren();
	if (m_parent)
		m_parent->RemoveChild(this);
	if (m_type)
		g_windowManager->RemoveWindow(this);
}

// FUNCTION: FLATOUT 0x004e34a0
// name: inferred - position on the screen, the position of the window is relative to its parent
Vector2 Window::GetScreenPosition()
{
	Vector2 position(0.0f, 0.0f);
	if (m_parent)
		position.Set(m_parent->GetScreenPosition());
	position += m_area.m_position;
	return position;
}

// FUNCTION: FLATOUT 0x004e3500
// name: inferred - calls the other overload
void Window::SetPosition(const Vector2 &position)
{
	SetPosition(position.x, position.y);
}

// FUNCTION: FLATOUT 0x004e3520
// name: inferred - selects one child, the change is reported to both windows
void Window::SetSelected(Window *child)
{
	if (!child)
	{
		if (m_parent)
			m_parent->SetSelected(this);
		else
			OnSelected();
		return;
	}
	if (m_selected)
	{
		m_selected->m_isSelected = false;
		m_selected->OnDeselected();
	}
	m_selected = child;
	child->m_isSelected = true;
	m_selected->OnSelected();
}

// FUNCTION: FLATOUT 0x004e3590
// name: inferred - calls the other overload
void Window::SetSize(const Vector2 &size)
{
	SetSize(size.x, size.y);
}

// FUNCTION: FLATOUT 0x004e35b0
// name: inferred - stores what GetSize returns
void Window::SetSize(float width, float height)
{
	m_area.SetSize(width, height);
}

// FUNCTION: FLATOUT 0x004e35d0
// name: inferred - script name SetColor
void Window::SetColor(const Color &color)
{
	m_color.m_red = color.m_red;
	m_color.m_green = color.m_green;
	m_color.m_blue = color.m_blue;
	m_color.m_alpha = color.m_alpha;
	if (!m_unkE0)
		m_unkAC = m_color;
	if (m_flags.m_unk7)
		SetColors(color, color, color, color);
}

// FUNCTION: FLATOUT 0x004e3630
// name: inferred - stores four colours
void Window::SetColors(const Color &color0, const Color &color1, const Color &color2, const Color &color3)
{
	m_colors[0] = color0;
	m_colors[1] = color1;
	m_colors[2] = color2;
	m_colors[3] = color3;
}

// FUNCTION: FLATOUT 0x004e3670
// name: inferred - stores a function and its argument
void Window::SetCallback0(MouseOverCallback callback, void *data)
{
	m_callback0 = callback;
	m_callbackData0 = data;
}

// FUNCTION: FLATOUT 0x004e3690
// name: inferred - stores a function and its argument
void Window::SetCallback1(MouseOverCallback callback, void *data)
{
	m_callback1 = callback;
	m_callbackData1 = data;
}

// FUNCTION: FLATOUT 0x004e36b0
// name: inferred - stores a function and its argument
void Window::SetMouseOverCallback(MouseOverCallback callback, void *data)
{
	m_mouseOverCallback = callback;
	m_mouseOverData = data;
}

// FUNCTION: FLATOUT 0x004e36d0
// name: inferred - stores a function and its argument
void Window::SetDrawCallback(void *callback, void *data)
{
	m_drawCallback = (DrawCallback)callback;
	m_drawData = data;
}

// FUNCTION: FLATOUT 0x004e36f0
// name: inferred - offers an event to the window itself and then to its children
int Window::HandleEvent(Event *event, int unk)
{
	int handled = 0;
	WindowManager *manager = g_windowManager;
	if (m_unkEC & 1)
	{
		WindowEventHandler *handler = manager->m_windowHandler;
		handled = handler->HandleEvent(this, event);
		if (handled)
			return 1;
	}
	if (!m_visible)
		return 0;
	// the exe looks at the result only after a call of the mouse handler, so both stand in one condition
	if (!(m_unkEC & 2) || !(handled = manager->m_mouseHandler->HandleEvent(this, event)))
	{
		if ((m_unkEC & 4) && m_visible)
			handled = manager->m_keyHandler->HandleEvent(this, event);
	}
	if (!m_type || !unk || !HasChild((Window *)unk))
		handled |= SendToChildren(event, unk);
	return handled;
}

// FUNCTION: FLATOUT 0x004e37b0
// name: inferred - offers an event to the children until one handles it
int Window::SendToChildren(Event *event, int unk)
{
	int handled = 0;
	for (Window **child = m_children.Begin(); child != m_children.End(); child++)
	{
		Window *window = *child;
		if (g_windowManager->HasWindow(window))
		{
			handled = window->HandleEvent(event, unk);
			if (handled)
				break;
		}
	}
	return handled;
}

// FUNCTION: FLATOUT 0x004e3820
// name: inferred - adds a child window once and becomes its parent
void Window::AddChild(Window *child)
{
	if (!child)
		return;
	if (FindInList(m_children, child) == m_children.End())
	{
		m_children.Add(child);
		child->m_parent = this;
	}
}

// FUNCTION: FLATOUT 0x004e3880
// name: inferred - deletes the child
void Window::RemoveChild(Window *child)
{
	Window **position = FindInList(m_children, child);
	if (position != m_children.End())
	{
		child->m_parent = NULL;
		m_children.Erase(position);
		delete child;
	}
	if (m_selected == child)
		m_selected = NULL;
}

// FUNCTION: FLATOUT 0x004e3900
// name: inferred - checks the list of children
int Window::HasChild(Window *child)
{
	if (!child)
		return 0;
	return FindInList(m_children, child) != m_children.End();
}

// FUNCTION: FLATOUT 0x004e3940
// name: inferred - deletes the children that the window manager still knows
void Window::RemoveAllChildren()
{
	for (Window **child = m_children.Begin(); child != m_children.End(); child++)
	{
		Window *window = *child;
		if (window && g_windowManager->HasWindow(window))
		{
			window->RemoveAllChildren();
			window->m_parent = NULL;
			delete window;
		}
	}
	m_children.Clear();
}

// FUNCTION: FLATOUT 0x004e39c0
// name: inferred - finds out whether the point is over the window, called for all children too
int Window::UpdateMouseOver(const Vector2 &position)
{
	if (!m_visible)
		return 0;
	int before = m_mouseOver;
	m_mouseOver = false;
	if (m_mouseOverCallback)
		m_mouseOver = m_mouseOverCallback(position, this, m_mouseOverData);
	else
	{
		Vector2 origin(0.0f, 0.0f);
		if (m_parent)
			origin.Set(m_parent->GetScreenPosition());
		origin += m_area.m_position;
		if (position.x >= origin.x && position.y >= origin.y && origin.x + m_area.m_size.x >= position.x && origin.y + m_area.m_size.y >= position.y)
			m_mouseOver = true;
	}
	if (m_mouseOver)
	{
		if (m_flags.m_hasToolTip)
			WindowManager::Get()->PostEvent(NULL, MakeEvent(EVENT_TOOL_TIP, m_toolTip.c_str(), 0));
		if (m_flags.m_hasMouseOverText)
		{
			Vector2 corner = GetScreenPosition();
			g_windowManager->SetToolTip(m_mouseOverText.c_str(), corner);
		}
		if (m_flags.m_sound && m_mouseOver != before)
			WindowManager::Get()->HandleEvent(MakeEvent(EVENT_SOUND_1, this, 0), 0);
	}
	for (Window **child = m_children.Begin(); child != m_children.End(); child++)
		m_mouseOver |= (*child)->UpdateMouseOver(position);
	return m_mouseOver;
}

// FUNCTION: FLATOUT 0x004e3be0
// name: inferred - returns 1 if the window has to be drawn in this layer, after its background.
int Window::DrawBackground(unsigned int layer)
{
	if (!m_visible)
		return 0;
	if (m_parent)
	{
		if (m_parent->GetArea().IsOutside(m_area))
			return 0;
		int parent = m_parent->m_flags.m_layer;
		int own = m_flags.m_layer;
		int current = layer;
		if (own >= parent && current != own)
			return 0;
		if (current == own && current < parent)
			return 0;
	}
	else if (layer != m_flags.m_layer)
		return 0;
	if (m_style && m_flags.m_borders)
		m_style->Draw(this);
	return 1;
}

// FUNCTION: FLATOUT 0x004e3cd0
// name: inferred - calls the function given to SetDrawCallback and draws the children
void Window::Draw(unsigned int layer)
{
	if (!m_visible)
		return;
	if (m_parent)
	{
		if (m_parent->GetArea().IsOutside(m_area))
			return;
	}
	if (m_drawCallback && layer == m_flags.m_layer)
	{
		Vector2 position(0.0f, 0.0f);
		m_drawCallback(&position, this, m_drawData);
	}
	for (Window **child = m_children.Begin(); child != m_children.End(); child++)
		(*child)->Draw(layer);
}

// FUNCTION: FLATOUT 0x004e3da0
// name: inferred - sends the script event "onInit" 0x665968
void Window::OnInit()
{
	Event *event = MakeEvent(EVENT_CALL_SCRIPT, "onInit", 0);
	WindowManager::Get()->PostEvent(this, event);
}

// FUNCTION: FLATOUT 0x004e3e20
// name: inferred - mouse event 2, a click: reports the action and asks for the focus
void Window::OnMouse2(unsigned int x, unsigned int y)
{
	if (m_mouseOver)
	{
		if (m_flags.m_sound)
			WindowManager::Get()->HandleEvent(MakeEvent(EVENT_SOUND_0, this, 0), 0);
		if (m_mouseOver)
			OnAction();
	}
	if (!m_focused && m_mouseOver && m_flags.m_unk3)
		WindowManager::Get()->PostEvent(this, MakeEvent(EVENT_SET_FOCUS, this, 0));
}

// FUNCTION: FLATOUT 0x004e3ec0
// name: string - "onShow" 0x665960
void Window::Show()
{
	if (!m_visible)
	{
		m_visible = true;
		m_mouseOver = false;
		m_focused = false;
		WindowManager::Get()->PostEvent(this, MakeEvent(EVENT_CALL_SCRIPT, "onShow", 0));
		SendToChildren(MakeEvent(EVENT_SHOW_WINDOW, NULL, 0), 0);
	}
}

// FUNCTION: FLATOUT 0x004e3f30
// name: string - "onHide" 0x665958
void Window::Hide()
{
	m_visible = false;
	m_mouseOver = false;
	if (m_focused)
		WindowManager::Get()->ResetFocus();
	m_focused = false;
	WindowManager::Get()->PostEvent(this, MakeEvent(EVENT_CALL_SCRIPT, "onHide", 0));
	SendToChildren(MakeEvent(EVENT_HIDE_WINDOW, NULL, 0), 0);
}

// FUNCTION: FLATOUT 0x004e4030
// name: inferred - sends the script event "onSelected" 0x66594c
void Window::OnSelected()
{
	m_isSelected = true;
	HandleEvent(MakeEvent(EVENT_CALL_SCRIPT, "onSelected", 0), 0);
}

// FUNCTION: FLATOUT 0x004e4080
// name: inferred - sends the script event "onDeselected" 0x66593c
void Window::OnDeselected()
{
	m_isSelected = false;
	HandleEvent(MakeEvent(EVENT_CALL_SCRIPT, "onDeselected", 0), 0);
}

// FUNCTION: FLATOUT 0x004e40d0
// name: inferred - calls a function of the script object, the events with the names of script functions end here
void Window::CallScript(const char *function, int unk)
{
	if (function)
	{
		lua_State *L = g_windowManager->m_L;
		int top = lua_gettop(L);
		PushBoundObject(L, this);
		int object = lua_gettop(L);
		lua_pushstring(L, function);
		lua_gettable(L, object);
		if (lua_type(L, lua_gettop(L)) == LUA_TFUNCTION)
		{
			lua_pushvalue(L, object);
			lua_call(L, 1, 0);
		}
		lua_settop(L, top);
	}
}

// FUNCTION: FLATOUT 0x004e4150
// name: inferred - the property numbers are the cases of its switch
void Window::SetProperty(int property, int value)
{
	switch (property)
	{
	case PROPERTY_MOUSE_OVER_TEXT:
		m_flags.m_hasMouseOverText = value;
		break;
	case PROPERTY_TOOL_TIP:
		m_flags.m_hasToolTip = value;
		break;
	case PROPERTY_BORDERS:
		m_flags.m_borders = value;
		break;
	case 3:
		m_flags.m_unk3 = value;
		break;
	case PROPERTY_CALL_PARENT_ON_ACTION:
		m_flags.m_callParentOnAction = value;
		break;
	case PROPERTY_DRAW_BACKGROUND_COLOR:
		m_flags.m_drawBackgroundColor = value;
		break;
	case PROPERTY_SOUND:
		m_flags.m_sound = value;
		break;
	case PROPERTY_LAYER:
		m_flags.m_layer = value;
		break;
	case PROPERTY_TITLE_CENTERING:
		m_flags.m_titleCentering = value;
		break;
	case 10:
		m_flags.m_unk7 = value;
		break;
	case 11:
		m_flags.m_unk8 = value;
		break;
	case 12:
		m_flags.m_unk9 = value;
		break;
	case 13:
		m_flags.m_wordWrap = value;
		break;
	}
}

// FUNCTION: FLATOUT 0x004e4330
// name: inferred - reads what SetProperty stores
int Window::GetProperty(int property)
{
	int value = 0;
	switch (property)
	{
	case PROPERTY_MOUSE_OVER_TEXT:
		value = m_flags.m_hasMouseOverText;
		break;
	case PROPERTY_TOOL_TIP:
		value = m_flags.m_hasToolTip;
		break;
	case PROPERTY_BORDERS:
		value = m_flags.m_borders;
		break;
	case 3:
		value = m_flags.m_unk3;
		break;
	case PROPERTY_CALL_PARENT_ON_ACTION:
		value = m_flags.m_callParentOnAction;
		break;
	case PROPERTY_DRAW_BACKGROUND_COLOR:
		value = m_flags.m_drawBackgroundColor;
		break;
	case PROPERTY_SOUND:
		value = m_flags.m_sound;
		break;
	case PROPERTY_LAYER:
		value = m_flags.m_layer;
		break;
	case PROPERTY_TITLE_CENTERING:
		value = m_flags.m_titleCentering;
		break;
	case 10:
		value = m_flags.m_unk7;
		break;
	case 11:
		value = m_flags.m_unk8;
		break;
	case 12:
		value = m_flags.m_unk9;
		break;
	case 13:
		value = m_flags.m_wordWrap;
		break;
	}
	return value;
}

// FUNCTION: FLATOUT 0x004e4450
// name: inferred - gives a cloned window the flags of its original
void Window::CopyFlags(const WindowFlags &flags)
{
	m_flags.m_hasMouseOverText = flags.m_hasMouseOverText;
	m_flags.m_hasToolTip = flags.m_hasToolTip;
	m_flags.m_borders = flags.m_borders;
	m_flags.m_unk3 = flags.m_unk3;
	m_flags.m_callParentOnAction = flags.m_callParentOnAction;
	m_flags.m_drawBackgroundColor = flags.m_drawBackgroundColor;
	m_flags.m_sound = flags.m_sound;
	m_flags.m_wordWrap = flags.m_wordWrap;
	m_flags.m_unk7 = flags.m_unk7;
	m_flags.m_unk8 = flags.m_unk8;
	m_flags.m_unk9 = flags.m_unk9;
	m_flags.m_layer = flags.m_layer;
	m_flags.m_titleCentering = flags.m_titleCentering;
}

// FUNCTION: FLATOUT 0x004e4570
// name: inferred - the values that SetProperty starts from
void Window::ResetFlags()
{
	m_flags.m_hasMouseOverText = false;
	m_flags.m_hasToolTip = false;
	m_flags.m_unk3 = false;
	m_flags.m_callParentOnAction = false;
	m_flags.m_drawBackgroundColor = false;
	m_flags.m_sound = false;
	m_flags.m_unk7 = false;
	m_flags.m_unk8 = false;
	m_flags.m_unk9 = false;
	m_flags.m_wordWrap = false;
	m_flags.m_layer = 3;
	m_flags.m_titleCentering = 0;
}

// FUNCTION: FLATOUT 0x004e4590
// name: inferred - hands every field of the table that a script passes to a constructor to SetField
void Window::SetFields(const LuaValue &table)
{
	lua_State *L = table.m_state;
	LuaStackGuard guard(L);
	if (table.IsTable())
	{
		lua_pushnil(L);
		while (lua_next(table.m_state, table.m_index))
		{
			LuaValue key(L, lua_gettop(L) - 1);
			LuaValue value(L, lua_gettop(L));
			if (key.IsString())
				SetField(key.ToString(), value);
			else
				SetField(NULL, value);
			lua_pop(L, 1);
		}
	}
}

// FUNCTION: FLATOUT 0x004e4670
// name: inferred - one field of the table that a script passes to a constructor, returns 0 if the name is unknown
int Window::SetField(const char *key, const LuaValue &value)
{
	if (!key)
		return 0;
	LuaStackGuard guard(value.m_state);
	if (strcmp(key, "Name") == 0)
	{
		strncpy(m_name, value.ToString(), sizeof(m_name) - 1);
		m_name[sizeof(m_name) - 1] = 0;
		m_nameHash = Crc32(m_name, strlen(m_name), NULL);
		return 1;
	}
	if (strcmp(key, "Title") == 0)
	{
		if (value.IsNumber())
			m_title = GetPhrase(value.ToInt());
		else if (value.IsString())
			m_title = (const wchar_t *)value.ToString();
		return 1;
	}
	if (strcmp(key, "Color") == 0)
	{
		if (value.IsTable())
		{
			int r = value[1].ToInt();
			int g = value[2].ToInt();
			int b = value[3].ToInt();
			int a = value[4].ToInt();
			Color color(D3DCOLOR_ARGB(a, r, g, b));
			SetColor(color);
		}
		return 0;
	}
	if (strcmp(key, "TitleCentering") == 0)
	{
		m_flags.m_titleCentering = value.ToInt();
		return 1;
	}
	if (strcmp(key, "Position") == 0 && value.IsTable())
	{
		m_area.m_position.x = value[1].ToFloat();
		m_area.m_position.y = value[2].ToFloat();
		return 1;
	}
	if (strcmp(key, "Size") == 0 && value.IsTable())
	{
		m_area.m_size.x = value[1].ToFloat();
		m_area.m_size.y = value[2].ToFloat();
		return 1;
	}
	if (strcmp(key, "ShowBorders") == 0)
	{
		m_flags.m_borders = value.ToInt() != 0;
		return 1;
	}
	if (strcmp(key, "WordWrap") == 0)
	{
		m_flags.m_wordWrap = value.ToInt() != 0;
		return 1;
	}
	if (strcmp(key, "Parent") == 0)
	{
		if (value.IsString())
			m_parent = WindowManager::Get()->GetWindowByName(value.ToString());
		else if (value.IsUserData())
			m_parent = *(Window **)value.ToUserData();
		return 1;
	}
	if (strcmp(key, "DrawBackgroundColor") == 0)
	{
		m_flags.m_drawBackgroundColor = value.ToInt() != 0;
		return 1;
	}
	if (strcmp(key, "Layer") == 0)
	{
		m_flags.m_layer = value.ToInt();
		return 1;
	}
	return 0;
}

// FUNCTION: FLATOUT 0x004e4b60
// name: inferred - body of the script function Clone, only some controls can be cloned
int Window::CreateClone(lua_State *L)
{
	return 0;
}

// FUNCTION: FLATOUT 0x004e4b70
// name: script - registered in table 0x65d058
int Window::Type(lua_State *L)
{
	Window *window = GetWindow(L, 1);
	lua_pushnumber(L, (lua_Number)window->m_type);
	return 1;
}

// FUNCTION: FLATOUT 0x004e4ba0
// name: script - registered in table 0x65d058
int Window::SetDrawBackgroundColor(lua_State *L)
{
	Window *window = GetWindow(L, 1);
	if (window)
		window->SetProperty(PROPERTY_DRAW_BACKGROUND_COLOR, LuaValue(L, 2).ToInt() != 0);
	return 0;
}

// FUNCTION: FLATOUT 0x004e4bf0
// name: script - registered in table 0x65d058
int Window::SetColor(lua_State *L)
{
	Window *window = GetWindow(L, 1);
	if (window)
	{
		int r, g, b, a;
		if (lua_type(L, 2) == LUA_TTABLE)
		{
			LuaValue table(L, 2);
			r = table[1].ToInt();
			g = table[2].ToInt();
			b = table[3].ToInt();
			a = table[4].ToInt();
		}
		else
		{
			r = LuaValue(L, 2).ToInt();
			g = LuaValue(L, 3).ToInt();
			b = LuaValue(L, 4).ToInt();
			a = LuaValue(L, 5).ToInt();
		}
		Color color(r, g, b, a);
		window->SetColor(color);
	}
	return 0;
}

// FUNCTION: FLATOUT 0x004e4d60
// name: script - registered in table 0x65d058
int Window::GetColor(lua_State *L)
{
	Window *window = GetWindow(L, 1);
	if (window)
		lua_pushlightuserdata(L, &window->m_color);
	else
		lua_pushnil(L);
	return 1;
}

// FUNCTION: FLATOUT 0x004e4da0
// name: script - registered in table 0x65d058
int Window::SetFocus(lua_State *L)
{
	Window *window = GetWindow(L, 1);
	if (window)
		WindowManager::Get()->PostEvent(window, MakeEvent(EVENT_SET_FOCUS, NULL, 0));
	return 0;
}

// FUNCTION: FLATOUT 0x004e4df0
// name: script - registered in table 0x65d058
int Window::GetFocus(lua_State *L)
{
	Window *window = GetWindow(L, 1);
	if (window)
		lua_pushboolean(L, window->m_focused != 0);
	else
		lua_pushboolean(L, 0);
	return 1;
}

// FUNCTION: FLATOUT 0x004e4e40
// name: script - registered in table 0x65d058
int Window::SetTitle(lua_State *L)
{
	Window *window = GetWindow(L, 1);
	if (window)
	{
		LuaValue title(L, 2);
		if (lua_type(L, 2) == LUA_TNUMBER)
		{
			const wchar_t *text = GetPhrase(title.ToInt());
			window->SetTitle(text);
		}
		else if (lua_isstring(L, 2))
		{
			const wchar_t *text = (const wchar_t *)lua_tostring(L, 2);
			window->SetTitle(text);
		}
	}
	return 0;
}

// FUNCTION: FLATOUT 0x004e4ef0
// name: script - registered in table 0x65d058
int Window::GetTitle(lua_State *L)
{
	Window *window = GetWindow(L, 1);
	if (window)
	{
		PushWideString(L, window->m_title.c_str());
	}
	return 1;
}

// FUNCTION: FLATOUT 0x004e4f50
// name: script - registered in table 0x65d058
int Window::SetToolTip(lua_State *L)
{
	Window *window = GetWindow(L, 1);
	const char *text = lua_tostring(L, 2);
	if (window)
		window->SetToolTip(text);
	return 0;
}

// FUNCTION: FLATOUT 0x004e4f80
// name: script - registered in table 0x65d058
int Window::SetMouseOverText(lua_State *L)
{
	Window *window = GetWindow(L, 1);
	if (window)
	{
		window->m_mouseOverText = lua_tostring(L, 2);
		window->m_flags.m_hasMouseOverText = true;
	}
	return 0;
}

// FUNCTION: FLATOUT 0x004e4fd0
// name: script - registered in table 0x65d058
int Window::SetTitleCentering(lua_State *L)
{
	Window *window = GetWindow(L, 1);
	window->SetProperty(PROPERTY_TITLE_CENTERING, LuaValue(L, 2).ToInt());
	return 0;
}

// FUNCTION: FLATOUT 0x004e5010
// name: script - registered in table 0x65d058
int Window::SetSelected(lua_State *L)
{
	Window *window = GetWindow(L, 1);
	Window *child = GetWindow(L, 2);
	window->SetSelected(child);
	return 0;
}

// FUNCTION: FLATOUT 0x004e5040
// name: script - registered in table 0x65d058
int Window::GetSelected(lua_State *L)
{
	Window *window = GetWindow(L, 1);
	int count = 0;
	if (window && window->m_selected)
		count = PushBoundObject(L, window->m_selected);
	return count;
}

// FUNCTION: FLATOUT 0x004e5070
// name: script - registered in table 0x65d058
int Window::IsSelected(lua_State *L)
{
	Window *window = GetWindow(L, 1);
	if (window)
		lua_pushboolean(L, window->m_isSelected);
	else
		lua_pushnil(L);
	return 1;
}

// FUNCTION: FLATOUT 0x004e50c0
// name: script - registered in table 0x65d058
int Window::CallParentOnAction(lua_State *L)
{
	Window *window = GetWindow(L, 1);
	if (window)
	{
		int callParent = LuaValue(L, 2).ToBool();
		window->SetProperty(PROPERTY_CALL_PARENT_ON_ACTION, callParent);
	}
	return 0;
}

// FUNCTION: FLATOUT 0x004e5110
// name: script - registered in table 0x65d058
int Window::AttachResource(lua_State *L)
{
	Window *window = GetWindow(L, 1);
	if (lua_isuserdata(L, 2))
	{
		void *resource = lua_touserdata(L, 2);
		WindowManager::Get()->AttachResource(window, resource);
	}
	return 0;
}

// FUNCTION: FLATOUT 0x004e5150
// name: script - registered in table 0x65d058
int Window::FreeResource(lua_State *L)
{
	Window *window = GetWindow(L, 1);
	if (lua_isuserdata(L, 2))
	{
		Resource *resource = (Resource *)lua_touserdata(L, 2);
		window->FreeResource(resource);
	}
	return 0;
}

// FUNCTION: FLATOUT 0x004e5190
// name: script - registered in table 0x65d058
int Window::SetPosition(lua_State *L)
{
	Window *window = GetWindow(L, 1);
	if (window)
	{
		float x = LuaValue(L, 2).ToFloat();
		window->SetPosition(x, LuaValue(L, 3).ToFloat());
	}
	return 0;
}

// FUNCTION: FLATOUT 0x004e51e0
// name: script - registered in table 0x65d058
int Window::SetSize(lua_State *L)
{
	Window *window = GetWindow(L, 1);
	if (window)
	{
		float width = LuaValue(L, 2).ToFloat();
		window->SetSize(width, LuaValue(L, 3).ToFloat());
	}
	return 0;
}

// FUNCTION: FLATOUT 0x004e5230
// name: script - registered in table 0x65d058
int Window::ShowWindow(lua_State *L)
{
	Window *window = GetWindow(L, 1);
	if (window)
		WindowManager::Get()->PostEvent(window, MakeEvent(EVENT_SHOW_WINDOW, NULL, 0));
	return 0;
}

// FUNCTION: FLATOUT 0x004e5280
// name: script - registered in table 0x65d058
int Window::HideWindow(lua_State *L)
{
	Window *window = GetWindow(L, 1);
	if (window)
		WindowManager::Get()->PostEvent(window, MakeEvent(EVENT_HIDE_WINDOW, NULL, 0));
	return 0;
}

// FUNCTION: FLATOUT 0x004e52d0
// name: script - registered in table 0x65d058
int Window::ShowBorders(lua_State *L)
{
	Window *window = GetWindow(L, 1);
	if (window)
		window->SetProperty(PROPERTY_BORDERS, LuaValue(L, 2).ToInt() != 0);
	return 0;
}

// FUNCTION: FLATOUT 0x004e5320
// name: script - registered in table 0x65d058
int Window::SetWindowStyle(lua_State *L)
{
	Window *window = GetWindow(L, 1);
	if (window)
	{
		if (lua_isstring(L, 2))
			window->m_style = WindowManager::Get()->FindStyle(lua_tostring(L, 2));
		else
			window->m_style = NULL;
	}
	return 0;
}

// FUNCTION: FLATOUT 0x004e5380
// name: script - registered in table 0x65d058
int Window::SetMouseOverCallback(lua_State *L)
{
	if (GetWindow(L, 1))
	{
		Window *window = GetWindow(L, 1);
		MouseOverCallback callback = (MouseOverCallback)lua_touserdata(L, 2);
		window->SetMouseOverCallback(callback, lua_touserdata(L, 3));
	}
	return 0;
}

// FUNCTION: FLATOUT 0x004e53d0
// name: script - registered in table 0x65d058
int Window::AddChild(lua_State *L)
{
	Window *window = GetWindow(L, 1);
	if (window)
	{
		Window *child = GetWindow(L, 2);
		if (child)
			window->AddChild(child);
	}
	return 0;
}

// FUNCTION: FLATOUT 0x004e5410
// name: script - registered in table 0x65d058
int Window::RemoveChild(lua_State *L)
{
	Window *window = GetWindow(L, 1);
	if (window)
	{
		Window *child = GetWindow(L, 2);
		if (child)
			window->RemoveChild(child);
	}
	return 0;
}

// FUNCTION: FLATOUT 0x004e5450
// name: script - registered in table 0x65d058
int Window::GetParent(lua_State *L)
{
	Window *window = GetWindow(L, 1);
	if (window && window->m_parent)
	{
		PushBoundObject(L, window->m_parent);
		return 1;
	}
	lua_pushnil(L);
	return 1;
}

// FUNCTION: FLATOUT 0x004e5490
// name: script - registered in table 0x65d058
int Window::SetDrawCallback(lua_State *L)
{
	Window *window = GetWindow(L, 1);
	if (window)
	{
		void *callback = lua_touserdata(L, 2);
		window->SetDrawCallback(callback, lua_touserdata(L, 3));
	}
	return 0;
}

// FUNCTION: FLATOUT 0x004e54e0
// name: script - registered in table 0x65d058
int Window::SetSound(lua_State *L)
{
	Window *window = GetWindow(L, 1);
	window->m_flags.m_sound = LuaValue(L, 2).ToInt() != 0;
	return 0;
}

// FUNCTION: FLATOUT 0x004e5540
// name: script - registered in table 0x65d058
int Window::SetLayer(lua_State *L)
{
	Window *window = GetWindow(L, 1);
	window->SetProperty(PROPERTY_LAYER, LuaValue(L, 2).ToInt());
	return 0;
}

// FUNCTION: FLATOUT 0x004e5580
// name: script - registered in table 0x65d058
int Window::Clone(lua_State *L)
{
	Window *window = GetWindow(L, 1);
	if (!window->CreateClone(L))
	{
		lua_pushnil(L);
		return 1;
	}
	Window *clone = GetWindow(L, lua_gettop(L));
	clone->CopyFlags(window->m_flags);
	if (window->m_parent && !clone->m_parent)
		clone->m_parent = window->m_parent;
	return 1;
}

// FUNCTION: FLATOUT 0x004e5600
// name: script - registered in table 0x65d058
int Window::IsVisible(lua_State *L)
{
	Window *window = GetWindow(L, 1);
	lua_pushboolean(L, window->m_visible);
	return 1;
}

// FUNCTION: FLATOUT 0x004e5630
// name: script - registered in table 0x65d058
int Window::GetHandle(lua_State *L)
{
	char handle[16];
	Window *window = GetWindow(L, 1);
	sprintf(handle, "%u", window->m_handle);
	lua_pushstring(L, handle);
	return 1;
}

// FUNCTION: FLATOUT 0x004e5690
// name: inferred - takes an event from the pool and fills in its three arguments
Event *MakeEvent(int type, const void *data, int unk8)
{
	Event *event = (Event *)g_eventPool.Alloc();
	event->m_type = type;
	event->m_data.m_data = data;
	event->m_data.m_unk4 = unk8;
	return event;
}

// FUNCTION: FLATOUT 0x004e56e0
// name: inferred - passes the events of the window manager on to the scripts, the cursor, the status text and the sounds
int SystemEventHandler::HandleEvent(Window *window, Event *event)
{
	WindowManager *manager = g_windowManager;
	lua_State *L = manager->m_L;
	LuaState state(L);
	switch (event->m_type)
	{
	case EVENT_EXECUTE_ACTION:
		state["ExecuteAction"];
		lua_pushstring(L, ((const Window *)event->m_data.m_data)->m_name);
		lua_call(L, 1, 0);
		break;
	case EVENT_CALL_AND_QUIT:
		if (!(const char *)event->m_data.m_unk4)
			break;
		state[(const char *)event->m_data.m_data];
		lua_pushstring(L, (const char *)event->m_data.m_unk4);
		lua_call(L, 1, 0);
		// the exe goes on with the next case
	case EVENT_QUIT_MENU:
		manager->QuitMenu(*(const int *)event->m_data.m_data);
		break;
	case EVENT_SET_CURSOR:
		manager->m_cursor = (const Resource *)event->m_data.m_data;
		break;
	case EVENT_TOOL_TIP:
	case EVENT_STATUS_TEXT:
		manager->SetStatusText((const char *)event->m_data.m_data);
		break;
	case EVENT_SOUND_0:
		if (manager->m_soundCallback)
			manager->m_soundCallback(&Vector2(0.0f, 0.0f), (Window *)event->m_data.m_data, NULL);
		break;
	case EVENT_SOUND_1:
		if (manager->m_soundCallback)
			manager->m_soundCallback(&Vector2(1.0f, 0.0f), (Window *)event->m_data.m_data, NULL);
		break;
	default:
		return 0;
	}
	return 1;
}

// FUNCTION: FLATOUT 0x004e58a0
// name: inferred - key events
int KeyEventHandler::HandleEvent(Window *window, Event *event)
{
	switch (event->m_type)
	{
	case EVENT_KEY_PRESSED:
		return window->OnKeyPressed(event->m_data.m_key.m_character, event->m_data.m_key.m_key, event->m_data.m_key.m_flags);
	case EVENT_KEY_RELEASED:
		return window->OnKeyReleased(event->m_data.m_key.m_character, event->m_data.m_key.m_key, event->m_data.m_key.m_flags);
	}
	return 0;
}

// FUNCTION: FLATOUT 0x004e58f0
// name: inferred - mouse events, the position is rounded to pixels
int MouseEventHandler::HandleEvent(Window *window, Event *event)
{
	switch (event->m_type)
	{
	case EVENT_MOUSE_1:
		window->OnMouse1((unsigned int)event->m_data.m_position[0], (unsigned int)event->m_data.m_position[1]);
		return 1;
	case EVENT_MOUSE_2:
		window->OnMouse2((unsigned int)event->m_data.m_position[0], (unsigned int)event->m_data.m_position[1]);
		return 1;
	case EVENT_MOUSE_4:
		window->OnMouse4((unsigned int)event->m_data.m_position[0], (unsigned int)event->m_data.m_position[1]);
		return 1;
	case EVENT_MOUSE_3:
		window->OnMouse3((unsigned int)event->m_data.m_position[0], (unsigned int)event->m_data.m_position[1]);
		return 1;
	case EVENT_MOUSE_5:
		window->OnMouse5((unsigned int)event->m_data.m_position[0], (unsigned int)event->m_data.m_position[1]);
		return 1;
	}
	return 0;
}

// FUNCTION: FLATOUT 0x004e5a30
// name: inferred - events that change a window
int WindowEventHandler::HandleEvent(Window *window, Event *event)
{
	if (window && g_windowManager->HasWindow(window))
	{
		switch (event->m_type)
		{
		case EVENT_SET_FOCUS:
			if (!window->m_visible)
				return 0;
			g_windowManager->SetFocus(window);
			return 1;
		case EVENT_ATTACH_RESOURCE:
			window->AttachResource((Resource *)event->m_data.m_data);
			return 1;
		case EVENT_FREE_RESOURCE:
			window->FreeResource((Resource *)event->m_data.m_data);
			return 1;
		case EVENT_CHILD_ACTION:
			window->OnChildAction(event->m_data.m_data);
			return 1;
		case EVENT_CALL_SCRIPT:
			window->CallScript((const char *)event->m_data.m_data, event->m_data.m_unk4);
			return 1;
		case EVENT_SHOW_WINDOW:
			window->Show();
			return 1;
		case EVENT_HIDE_WINDOW:
			window->Hide();
			return 1;
		}
	}
	return 0;
}

// FUNCTION: FLATOUT 0x004e5b30
// name: inferred - constructor, loads the images of the border from data/menu
WindowStyle::WindowStyle(const char *name)
{
	m_name = NULL;
	if (name)
	{
		m_name = (char *)malloc(strlen(name) + 1);
		strcpy(m_name, name);
	}
	m_unkC = true;
	m_unk34 = true;
	for (int i = 0; i < 9; i++)
	{
		char folder[] = "data/menu/";
		char fileName[128];
		sprintf(fileName, "%s%s.tga", folder, g_borderImages[i]);
		m_images[i] = new Resource(g_borderImages[i], RESOURCE_BITMAP, fileName, 2, NULL);
	}
	for (int j = 0; j < 8; j++)
		m_unk38[j] = NULL;
	m_color.Set(255, 137, 251, 255);
	m_unk8.Set(69, 255, 55, 255);
}

// FUNCTION: FLATOUT 0x004e5c40
// name: inferred - destructor
WindowStyle::~WindowStyle()
{
	if (m_name)
	{
		free(m_name);
		m_name = NULL;
	}
	for (int i = 0; i < 9; i++)
	{
		if (m_images[i])
		{
			delete m_images[i];
			m_images[i] = NULL;
		}
	}
	for (int j = 0; j < 8; j++)
	{
		if (m_unk38[j])
		{
			delete m_unk38[j];
			m_unk38[j] = NULL;
		}
	}
}

// FUNCTION: FLATOUT 0x004e5ca0
// name: inferred - draws the border and the background of a window. The corners keep their size, the edges fill what is between them
void WindowStyle::Draw(Window *window) const
{
	if (!m_unkC)
		return;
	Vector2 position, size;
	position = window->GetScreenPosition();
	size = window->GetSize();
	Resource *background = m_images[8];
	Resource *topLeft = m_images[0];
	Resource *top = m_images[1];
	Resource *topRight = m_images[2];
	Resource *left = m_images[3];
	Resource *right = m_images[4];
	Resource *bottomLeft = m_images[5];
	Resource *bottom = m_images[6];
	Resource *bottomRight = m_images[7];
	WindowArea area;
	area.SetPosition(position.x + topLeft->GetWidth(), position.y + topLeft->GetHeight());
	area.SetSize(size.x - topLeft->GetWidth() * 2.0f, size.y - topLeft->GetHeight() * 2.0f);
	if (background)
		background->Draw(area, NULL, 1.0f, 1.0f);

	Vector2 topLeftSize(0.0f, 0.0f);
	Vector2 topRightSize(0.0f, 0.0f);
	Vector2 bottomLeftSize(0.0f, 0.0f);
	Vector2 bottomRightSize(0.0f, 0.0f);
	if (topLeft)
	{
		topLeftSize.x = topLeft->GetWidth();
		topLeftSize.y = topLeft->GetHeight();
	}
	if (topRight)
	{
		topRightSize.x = topRight->GetWidth();
		topRightSize.y = topRight->GetHeight();
	}
	if (bottomLeft)
	{
		bottomLeftSize.x = bottomLeft->GetWidth();
		bottomLeftSize.y = bottomLeft->GetHeight();
	}
	if (bottomRight)
	{
		bottomRightSize.x = bottomRight->GetWidth();
		bottomRightSize.y = bottomRight->GetHeight();
	}
	if (topLeft)
	{
		area.m_position = position;
		area.m_size = topLeftSize;
		topLeft->Draw(area, NULL, 1.0f, 1.0f);
	}
	if (top)
	{
		area.m_position.x = position.x + topLeftSize.x;
		area.m_position.y = position.y;
		area.m_size.x = window->GetWidth() - topLeftSize.x - topRightSize.x;
		area.m_size.y = top->GetHeight();
		top->Draw(area, NULL, 1.0f, 1.0f);
	}
	if (topRight)
	{
		area.m_position.x = position.x + window->GetWidth() - topRightSize.x;
		area.m_position.y = position.y;
		area.m_size = topRightSize;
		topRight->Draw(area, NULL, 1.0f, 1.0f);
	}
	if (left)
	{
		area.m_position.x = position.x;
		area.m_position.y = position.y + topLeftSize.y;
		area.m_size.x = left->GetWidth();
		area.m_size.y = window->GetHeight() - topLeftSize.y - bottomLeftSize.y;
		left->Draw(area, NULL, 1.0f, 1.0f);
	}
	if (right)
	{
		area.m_position.x = position.x + window->GetWidth() - right->GetWidth();
		area.m_position.y = position.y + topRightSize.y;
		area.m_size.x = right->GetWidth();
		area.m_size.y = window->GetHeight() - topRightSize.y - bottomRightSize.y;
		right->Draw(area, NULL, 1.0f, 1.0f);
	}
	if (bottomLeft)
	{
		area.m_position.x = position.x;
		area.m_position.y = position.y + window->GetHeight() - bottomLeftSize.y;
		area.m_size = bottomLeftSize;
		bottomLeft->Draw(area, NULL, 1.0f, 1.0f);
	}
	if (bottom)
	{
		area.m_position.x = position.x + bottomLeftSize.x;
		area.m_position.y = position.y + window->GetHeight() - bottom->GetHeight();
		area.m_size.x = window->GetWidth() - bottomLeftSize.x - bottomRightSize.x;
		area.m_size.y = bottom->GetHeight();
		bottom->Draw(area, NULL, 1.0f, 1.0f);
	}
	if (bottomRight)
	{
		area.m_position.x = position.x + window->GetWidth() - bottomRightSize.x;
		area.m_position.y = position.y + window->GetHeight() - bottomRightSize.y;
		area.m_size = bottomRightSize;
		bottomRight->Draw(area, NULL, 1.0f, 1.0f);
	}
}

// FUNCTION: FLATOUT 0x004e6100
// name: script - "wmNewWindowStyle" 0x665b3c
int wmNewWindowStyle(lua_State *L)
{
	const char *name = lua_tostring(L, 1);
	WindowStyle *style = new WindowStyle(name);
	if (style)
		g_windowManager->AddStyle(style);
	return 0;
}

// FUNCTION: FLATOUT 0x004e6160
// name: inferred - constructor, stores the virtual table 0x665c18
RootWindow::RootWindow() : Window(0)
{
	strcpy(m_name, "Root");
	m_unkEC = 0;
	SetToolTip(" ");
	m_flags.m_borders = false;
	m_flags.m_layer = 0;
	m_mouseOverChild = false;
	m_background = NULL;
}

// FUNCTION: FLATOUT 0x004e6200
// name: inferred - like the one of Window, but whether a child is under the mouse is kept apart
int RootWindow::UpdateMouseOver(const Vector2 &position)
{
	if (!m_visible)
		return 0;
	m_mouseOver = false;
	m_mouseOverChild = false;
	if (m_mouseOverCallback)
		m_mouseOver = m_mouseOverCallback(position, this, m_mouseOverData);
	else
	{
		Vector2 origin(0.0f, 0.0f);
		if (m_parent)
			origin.Set(m_parent->GetScreenPosition());
		origin += m_area.m_position;
		if (position.x >= origin.x && position.y >= origin.y && origin.x + m_area.m_size.x >= position.x && origin.y + m_area.m_size.y >= position.y)
			m_mouseOver = true;
	}
	if (m_mouseOver)
	{
		if (m_flags.m_hasToolTip)
			WindowManager::Get()->PostEvent(NULL, MakeEvent(EVENT_TOOL_TIP, m_toolTip.c_str(), 0));
		for (Window **child = m_children.Begin(); child != m_children.End(); child++)
			m_mouseOverChild |= (*child)->UpdateMouseOver(position);
	}
	return m_mouseOver | m_mouseOverChild;
}

// FUNCTION: FLATOUT 0x004e63d0
// name: inferred - the background is an image
void RootWindow::AttachResource(Resource *resource)
{
	if (resource->m_type == RESOURCE_BITMAP_LARGE || resource->m_type == RESOURCE_BITMAP)
		m_background = resource;
}

// FUNCTION: FLATOUT 0x004e63f0
// name: inferred - forgets the background when its resource goes
void RootWindow::FreeResource(Resource *resource)
{
	if (m_background == resource)
		m_background = NULL;
}

// FUNCTION: FLATOUT 0x004e6410
// name: inferred - slot 0x54, draws the background first
void RootWindow::Draw(unsigned int layer)
{
	if (!DrawBackground(layer))
	{
		Window::Draw(layer);
		return;
	}
	if (m_background)
		DrawResource(m_background, NULL, 1, 1.0f, 1.0f);
	Window::Draw(layer);
}

// FUNCTION: FLATOUT 0x004e6450
// name: inferred - registers the class "StaticText" 0x665de4
void StaticText::Register(lua_State *L)
{
	s_className = "StaticText";
	RegisterLuaClass(L, s_className, CreateObject<StaticText>, DestroyObject<StaticText>);
	AddClassFunctions(L, s_className, g_windowFunctions);
	AddClassFunctions(L, s_className, g_staticTextFunctions);
}

// FUNCTION: FLATOUT 0x004e6530
// name: inferred - see AttachResource
void StaticText::FreeResource(Resource *resource)
{
	if (m_font == resource)
		m_font = NULL;
}

// FUNCTION: FLATOUT 0x004e6550
// name: inferred - draws the title with the font
void StaticText::Draw(unsigned int layer)
{
	if (!Window::DrawBackground(layer))
	{
		Window::Draw(layer);
		return;
	}
	if (m_font)
		DrawResource(m_font, &m_color, 1, 1.0f, 1.0f);
	Window::Draw(layer);
}

// FUNCTION: FLATOUT 0x004e65a0
// name: inferred - the field of a font besides the ones of all windows
int StaticText::SetField(const char *key, const LuaValue &value)
{
	LuaStackGuard guard(value.m_state);
	if (strcmp(key, "Font") == 0)
	{
		Resource *font = NULL;
		if (value.IsString())
			font = WindowManager::Get()->FindResourceByName(value.ToString());
		else if (value.IsUserData())
			font = (Resource *)value.ToUserData();
		AttachResource(font);
		return 1;
	}
	return Window::SetField(key, value);
}

// FUNCTION: FLATOUT 0x004e6860
// name: inferred - see the script function "WordWrap", breaks the title into lines with the width of the window
void StaticText::WordWrap()
{
	if (!m_font)
		return;
	Font *font = m_font->m_renderer;
	WideString wrapped;
	WideString::iterator current = m_title.begin();
	font->m_scaleX = g_textScaleX;
	font->m_scaleY = g_textScaleY;
	float border = m_flags.m_borders ? 10.0f : 0.0f;
	float scaleX = g_textScaleX;
	float width = (GetWidth() - border * 2.0f) * scaleX;
	while (current != m_title.end())
	{
		WideString::iterator wordEnd = FindWordEnd(current, m_title.end());
		WideString line(wrapped);
		line.append(current, wordEnd);
		float lineWidth = 0.0f;
		float lineHeight = 0.0f;
		font->GetTextSize(line.c_str(), &lineWidth, &lineHeight, 0);
		if (lineWidth <= width)
		{
			wrapped = line;
			current = wordEnd;
		}
		else
		{
			wrapped += L"\n";
			current++;
		}
	}
	m_title = wrapped;
}

// FUNCTION: FLATOUT 0x004e6b10
// name: script - registered in table 0x65d178
int StaticText::WordWrap(lua_State *L)
{
	StaticText *text = *ToObject<StaticText>(L, 1);
	if (text)
		text->WordWrap();
	return 0;
}

// FUNCTION: FLATOUT 0x004e6b60
// name: script - registered in table 0x65d178
int StaticText::GetTitleWidth(lua_State *L)
{
	StaticText *text = *ToObject<StaticText>(L, 1);
	lua_pushnumber(L, text->GetTitleWidth());
	return 1;
}
// FUNCTION: FLATOUT 0x004e7290
// name: inferred - registers the class "Button" 0x665ed8
void Button::Register(lua_State *L)
{
	s_className = "Button";
	RegisterLuaClass(L, s_className, CreateObject<Button>, DestroyObject<Button>);
	AddClassFunctions(L, s_className, g_windowFunctions);
	AddClassFunctions(L, s_className, g_buttonFunctions);
}

// FUNCTION: FLATOUT 0x004e7340
// name: inferred - constructor, stores the virtual table 0x665e00
Button::Button(lua_State *L) : Window(WINDOW_BUTTON)
{
	m_font = NULL;
	m_activeBitmap = NULL;
	m_inactiveBitmap = NULL;
	m_unkEC |= 2;
	m_inactiveColor.Set(0x80, 0x80, 0x80, 0xFF);
	m_activeColor.m_value = 0xFFFFFFFF;
	m_flags.m_borders = false;
	m_flags.m_sound = true;
	m_flags.m_titleCentering = 3;
	s_ownedByScripts = 0;
	Init(L);
}

// FUNCTION: FLATOUT 0x004e7410
// name: inferred - a normal image is used for both states
void Button::AttachResource(Resource *resource)
{
	if (resource->m_type == RESOURCE_FONT)
	{
		m_font = resource;
	}
	else if (resource->m_type == RESOURCE_BITMAP)
	{
		m_activeBitmap = resource;
		m_inactiveBitmap = resource;
	}
	else if (resource->m_type == RESOURCE_BITMAP_ACTIVE)
	{
		m_activeBitmap = resource;
	}
	else if (resource->m_type == RESOURCE_BITMAP_INACTIVE)
	{
		m_inactiveBitmap = resource;
	}
}

// FUNCTION: FLATOUT 0x004e7460
// name: inferred - see AttachResource
void Button::FreeResource(Resource *resource)
{
	if (resource == m_font)
		m_font = NULL;
	if (resource == m_activeBitmap)
		m_activeBitmap = NULL;
	if (resource == m_inactiveBitmap)
		m_inactiveBitmap = NULL;
}

// FUNCTION: FLATOUT 0x004e74a0
// name: inferred - see Window::Draw, the active image is used under the mouse and for the selected button
void Button::Draw(unsigned int layer)
{
	if (!Window::DrawBackground(layer))
	{
		Window::Draw(layer);
		return;
	}
	Color color = m_color;
	if ((m_parent && m_parent->Unk38()) || m_flags.m_drawBackgroundColor)
	{
		if (m_isSelected)
			m_color = m_activeColor;
		else
			m_color = m_inactiveColor;
	}
	int stretch = 1;
	if (m_flags.m_drawBackgroundColor)
	{
		WindowArea area;
		area.m_position = GetScreenPosition();
		area.m_size = GetSize();
		DrawRectangle(area, &m_color);
		stretch = 0;
		m_color = color;
	}
	if ((m_mouseOver || m_focused || m_isSelected) && m_activeBitmap)
		DrawResource(m_activeBitmap, NULL, stretch, 1.0f, 1.0f);
	else if (m_inactiveBitmap)
		DrawResource(m_inactiveBitmap, NULL, stretch, 1.0f, 1.0f);
	if (m_font)
		DrawResource(m_font, &m_color, 1, 1.0f, 1.0f);
	m_color = color;
	Window::Draw(layer);
}

// FUNCTION: FLATOUT 0x004e7610
// name: inferred - sends "onAction" to the script, or tells the parent
void Button::OnAction()
{
	if (m_flags.m_callParentOnAction && m_parent)
		WindowManager::Get()->PostEvent(m_parent, MakeEvent(EVENT_CHILD_ACTION, this, 0));
	else
		WindowManager::Get()->PostEvent(this, MakeEvent(EVENT_CALL_SCRIPT, "onAction", 0));
}

// FOLDED: FLATOUT 0x004e7610 ?OnAction@ButtonGroup@@UAEXXZ
// name: inferred - the vtable of ButtonGroup has this address too
void ButtonGroup::OnAction()
{
	if (m_flags.m_callParentOnAction && m_parent)
		WindowManager::Get()->PostEvent(m_parent, MakeEvent(EVENT_CHILD_ACTION, this, 0));
	else
		WindowManager::Get()->PostEvent(this, MakeEvent(EVENT_CALL_SCRIPT, "onAction", 0));
}

// FOLDED: FLATOUT 0x004e7610 ?OnAction@ListBox@@UAEXXZ
// name: inferred - the vtable of ListBox has this address too
void ListBox::OnAction()
{
	if (m_flags.m_callParentOnAction && m_parent)
		WindowManager::Get()->PostEvent(m_parent, MakeEvent(EVENT_CHILD_ACTION, this, 0));
	else
		WindowManager::Get()->PostEvent(this, MakeEvent(EVENT_CALL_SCRIPT, "onAction", 0));
}

// FOLDED: FLATOUT 0x004e65a0 ?SetField@Button@@UAEHPBDABVLuaValue@@@Z
// name: inferred - the vtable of Button has this address too
int Button::SetField(const char *key, const LuaValue &value)
{
	LuaStackGuard guard(value.m_state);
	if (strcmp(key, "Font") == 0)
	{
		Resource *font = NULL;
		if (value.IsString())
			font = WindowManager::Get()->FindResourceByName(value.ToString());
		else if (value.IsUserData())
			font = (Resource *)value.ToUserData();
		AttachResource(font);
		return 1;
	}
	return Window::SetField(key, value);
}

// FUNCTION: FLATOUT 0x004e76d0
// name: inferred - see Window::CreateClone, the copy gets the resources and the size
int Button::CreateClone(lua_State *L)
{
	CreateObject<Button>(L);
	Button *clone = *ToObject<Button>(L, lua_gettop(L));
	clone->m_font = m_font;
	clone->m_activeBitmap = m_activeBitmap;
	clone->m_inactiveBitmap = m_inactiveBitmap;
	clone->SetSize(GetSize().x, GetSize().y);
	return 1;
}

// FUNCTION: FLATOUT 0x004e7780
// name: script - registered in table 0x65d190
int Button::SetActiveColor(lua_State *L)
{
	LuaStackGuard guard(L);
	Button *button = *ToObject<Button>(L, 1);
	if (button)
	{
		int r = LuaValue(L, 2)[1].ToInt();
		int g = LuaValue(L, 2)[2].ToInt();
		int b = LuaValue(L, 2)[3].ToInt();
		int a = LuaValue(L, 2)[4].ToInt();
		button->m_activeColor.m_alpha = a;
		button->m_activeColor.m_red = r;
		button->m_activeColor.m_green = g;
		button->m_activeColor.m_blue = b;
	}
	return 0;
}

// FUNCTION: FLATOUT 0x004e78a0
// name: script - registered in table 0x65d190
int Button::GetActiveColor(lua_State *L)
{
	Button *button = *ToObject<Button>(L, 1);
	if (button)
		lua_pushlightuserdata(L, &button->m_activeColor);
	else
		lua_pushnil(L);
	return 1;
}

// FUNCTION: FLATOUT 0x004e7910
// name: script - registered in table 0x65d190
int Button::SetInactiveColor(lua_State *L)
{
	LuaState lua(L);
	Button *button = *ToObject<Button>(L, 1);
	if (button)
	{
		int r = LuaValue(lua.m_state, 2)[1].ToInt();
		int g = LuaValue(lua.m_state, 2)[2].ToInt();
		int b = LuaValue(lua.m_state, 2)[3].ToInt();
		int a = LuaValue(lua.m_state, 2)[4].ToInt();
		button->m_inactiveColor.m_alpha = a;
		button->m_inactiveColor.m_red = r;
		button->m_inactiveColor.m_green = g;
		button->m_inactiveColor.m_blue = b;
	}
	return 0;
}

// FUNCTION: FLATOUT 0x004e7a20
// name: script - registered in table 0x65d190
int Button::GetInactiveColor(lua_State *L)
{
	Button *button = *ToObject<Button>(L, 1);
	if (button)
		lua_pushlightuserdata(L, &button->m_inactiveColor);
	else
		lua_pushnil(L);
	return 1;
}
// FUNCTION: FLATOUT 0x004e7bd0
// name: inferred - registers the class "ButtonGroup" 0x666040
void ButtonGroup::Register(lua_State *L)
{
	s_className = "ButtonGroup";
	RegisterLuaClass(L, s_className, CreateObject<ButtonGroup>, DestroyObject<ButtonGroup>);
	AddClassFunctions(L, s_className, g_windowFunctions);
	AddClassFunctions(L, s_className, g_buttonGroupFunctions);
}

// FUNCTION: FLATOUT 0x004e7c80
// name: inferred - constructor, stores the virtual table 0x665f28
ButtonGroup::ButtonGroup(lua_State *L) : Window(WINDOW_BUTTONGROUP)
{
	m_current = m_children.Begin();
	m_unk128 = 0;
	m_unkEC |= 4;
	s_ownedByScripts = 0;
	m_selected = NULL;
	m_unk134 = 0;
	Init(L);
	m_flags.m_unk8 = false;
	m_flags.m_unk9 = false;
	m_unk138 = 0;
	m_moveIn = 0;
	m_moveOut = 0;
	m_unk13C = 0;
}

// FUNCTION: FLATOUT 0x004e7d30
// name: inferred - see Hide, with property 11 the group moves in from the side of the screen
void ButtonGroup::Show()
{
	if (m_visible)
		return;
	if (GetProperty(11) && m_unk138 && !m_moveIn && !m_unk134)
	{
		m_startPosition = GetPosition();
		m_startTime = g_windowManager->GetTime();
		WindowArea area = GetArea();
		area.m_position = GetScreenPosition();
		Vector2 center = area.GetCenter();
		Vector2 screenCenter = g_windowManager->m_rootWindow->GetArea().GetCenter();
		if (center.x < screenCenter.x)
		{
			m_targetPosition.x = m_parent->GetPosition().x - GetSize().x + 1.0f;
			m_targetPosition.y = m_startPosition.y;
		}
		else
		{
			m_targetPosition.x = m_parent->GetPosition().x + m_parent->GetSize().x + 1.0f;
			m_targetPosition.y = m_startPosition.y;
		}
		m_unk138 = 0;
		m_moveIn = 1;
		SetPosition(m_targetPosition);
	}
	m_current = m_children.Begin();
	if (m_current != m_children.End() && *m_current)
		SetSelected(*m_current);
	Window::Show();
	if (GetProperty(12) && !m_unk134)
		m_unk13C = 1;
}

// FUNCTION: FLATOUT 0x004e7ee0
// name: inferred - with property 12 the group moves out of the screen first
void ButtonGroup::Hide()
{
	if (GetProperty(11))
		m_unk138 = 1;
	if (GetProperty(12) && m_unk13C && !m_moveOut)
	{
		m_startPosition = GetPosition();
		m_startTime = g_windowManager->GetTime();
		m_unk13C = 0;
		m_moveOut = 1;
	}
	else if (!m_moveOut || !GetProperty(12))
	{
		Window::Hide();
	}
	if (m_unk134)
		m_unk134 = 0;
}

// FUNCTION: FLATOUT 0x004e7fc0
// name: inferred - moves the selection, or tells the script at the other keys
bool ButtonGroup::OnKeyPressed(int character, int key, int flags)
{
	if (m_moveOut || m_moveIn)
		return false;
	bool used = true;
	if (g_windowManager->m_exclusive != this)
	{
		if (!character)
		{
			switch (key)
			{
			case 12:
				if (m_unk128 == 1)
					SelectPrevious();
				else
					WindowManager::Get()->PostEvent(this, MakeEvent(EVENT_CALL_SCRIPT, "onMoveLeft", 0));
				break;
			case 10:
				if (m_unk128 == 0)
					SelectPrevious();
				else
					WindowManager::Get()->PostEvent(this, MakeEvent(EVENT_CALL_SCRIPT, "onMoveUp", 0));
				break;
			case 13:
				if (m_unk128 == 1)
					SelectNext();
				else
					WindowManager::Get()->PostEvent(this, MakeEvent(EVENT_CALL_SCRIPT, "onMoveRight", 0));
				break;
			case 11:
				if (m_unk128 == 0)
					SelectNext();
				else
					WindowManager::Get()->PostEvent(this, MakeEvent(EVENT_CALL_SCRIPT, "onMoveDown", 0));
				break;
			case 8:
				OnAction();
				break;
			case 9:
				WindowManager::Get()->PostEvent(this, MakeEvent(EVENT_CALL_SCRIPT, "onEscape", 0));
				break;
			}
		}
		else
		{
			used = false;
		}
	}
	return used;
}

// FUNCTION: FLATOUT 0x004e80e0
// name: inferred - keeps the position of the selected child
void ButtonGroup::SetSelected(Window *child)
{
	if (child)
	{
		Window **position = FindInList(m_children, child);
		if (position != m_children.End())
			m_current = position;
	}
	Window::SetSelected(child);
}

// FOLDED: FLATOUT 0x004e80e0 ?SetSelected@ListBox@@UAEXPAVWindow@@@Z
// name: inferred - the vtable of ListBox has this address too
void ListBox::SetSelected(Window *child)
{
	if (child)
	{
		Window **position = FindInList(m_children, child);
		if (position != m_children.End())
			m_current = position;
	}
	Window::SetSelected(child);
}

// FUNCTION: FLATOUT 0x004e8130
// name: inferred - selects the next visible child, after the last one comes the first
void ButtonGroup::SelectNext()
{
	if (!m_children.IsEmpty())
	{
		Window **position = m_current;
		Window **start = position;
		do
		{
			position++;
			if (position == m_children.End())
				position = m_children.Begin();
			if ((*position)->m_visible)
				break;
		} while (start != position);
		m_current = position;
		SetSelected(*position);
		StartMenuSound(0);
	}
}

// FUNCTION: FLATOUT 0x004e8190
// name: inferred - see SelectNext
void ButtonGroup::SelectPrevious()
{
	if (m_children.IsEmpty())
		return;
	Window **position = m_current;
	Window **start = position;
	do
	{
		position--;
		if (position < m_children.Begin())
			position = m_children.End() - 1;
	} while (!(*position)->m_visible && start != position);
	m_current = position;
	SetSelected(*position);
	StartMenuSound(0);
}

// FUNCTION: FLATOUT 0x004e81f0
// name: inferred - sends "onChildAction" to the script
void ButtonGroup::OnChildAction(const void *child)
{
	WindowManager::Get()->PostEvent(this, MakeEvent(EVENT_CALL_SCRIPT, "onChildAction", 0));
}

// FOLDED: FLATOUT 0x004e81f0 ?OnChildAction@ListBox@@UAEXPBX@Z
// name: inferred - the vtable of ListBox has this address too
void ListBox::OnChildAction(const void *child)
{
	WindowManager::Get()->PostEvent(this, MakeEvent(EVENT_CALL_SCRIPT, "onChildAction", 0));
}

// FUNCTION: FLATOUT 0x004e8260
// name: script - registered in table 0x65d1b8
int ButtonGroup::SetSelectedChild(lua_State *L)
{
	ButtonGroup *group = *ToObject<ButtonGroup>(L, 1);
	Window *child = GetWindow(L, 2);
	if (group && child)
		group->SetSelected(child);
	return 0;
}
// FUNCTION: FLATOUT 0x004e8400
// name: inferred - registers the class "Frame" 0x666138
void Frame::Register(lua_State *L)
{
	s_className = "Frame";
	RegisterLuaClass(L, s_className, CreateObject<Frame>, DestroyObject<Frame>);
	AddClassFunctions(L, s_className, g_windowFunctions);
	AddClassFunctions(L, s_className, g_frameFunctions);
}

// FUNCTION: FLATOUT 0x004e84b0
// name: inferred - constructor, stores the virtual table 0x666060
Frame::Frame(lua_State *L) : Window(WINDOW_FRAME)
{
	m_background = NULL;
	m_font = NULL;
	m_flags.m_titleCentering = 1;
	m_flags.m_borders = true;
	s_ownedByScripts = 0;
	Init(L);
}

// FUNCTION: FLATOUT 0x004e8550
// name: inferred - see RootWindow::AttachResource
void Frame::AttachResource(Resource *resource)
{
	switch (resource->m_type)
	{
	case RESOURCE_BITMAP:
	case RESOURCE_COLOR:
		m_background = resource;
		break;
	case RESOURCE_FONT:
		m_font = resource;
		break;
	}
}

// FUNCTION: FLATOUT 0x004e8580
// name: inferred - see AttachResource
void Frame::FreeResource(Resource *resource)
{
	if (resource == m_background)
		m_background = NULL;
	if (resource == m_font)
		m_font = NULL;
}

// FUNCTION: FLATOUT 0x004e85b0
// name: inferred - see Window::Draw
void Frame::Draw(unsigned int layer)
{
	if (!Window::DrawBackground(layer))
	{
		Window::Draw(layer);
		return;
	}
	if (m_background)
		DrawResource(m_background, NULL, 1, 1.0f, 1.0f);
	if (m_font)
		DrawResource(m_font, NULL, 1, 1.0f, 1.0f);
	Window::Draw(layer);
}

// FUNCTION: FLATOUT 0x004e8610
// name: script - registered in table 0x65d1c8
int Frame::AlignChild(lua_State *L)
{
	LuaStackGuard guard(L);
	Frame *frame = *ToObject<Frame>(L, 1);
	float x = LuaValue(L, 2).ToFloat();
	float y = LuaValue(L, 3).ToFloat();
	float spacingX = LuaValue(L, 4).ToFloat();
	float spacingY = LuaValue(L, 5).ToFloat();
	for (Window **child = frame->m_children.Begin(); child != frame->m_children.End(); child++)
	{
		Window *window = *child;
		if (window->m_type == WINDOW_BUTTON)
		{
			window->SetPosition(x, y);
			x += spacingX * 2.0f;
			y += spacingY * 2.0f;
			if (spacingX != 0.0f)
				x += window->GetSize().x;
			if (spacingY != 0.0f)
				y += window->GetSize().y;
		}
	}
	return 0;
}
// FUNCTION: FLATOUT 0x004e88a0
// name: inferred - registers the class "ListBox" 0x6662a4
void ListBox::Register(lua_State *L)
{
	s_className = "ListBox";
	RegisterLuaClass(L, s_className, CreateObject<ListBox>, DestroyObject<ListBox>);
	AddClassFunctions(L, s_className, g_windowFunctions);
	AddClassFunctions(L, s_className, g_listBoxFunctions);
}

// FUNCTION: FLATOUT 0x004e8950
// name: inferred - constructor, stores the virtual table 0x666150
ListBox::ListBox(lua_State *L) : Window(WINDOW_LISTBOX)
{
	m_current = m_children.Begin();
	m_unk128 = 0;
	m_unkEC |= 4;
	s_ownedByScripts = 0;
	m_selected = NULL;
	m_unk134 = 0;
	Init(L);
	m_flags.m_unk8 = false;
	m_flags.m_unk9 = false;
	m_unk138 = 0;
	m_moveIn = 0;
	m_moveOut = 0;
	m_unk13C = 0;
	SetNumRows(0);
	m_selectedRow = -1;
	m_scrollUpArrow = false;
	HideScrollUpArrow();
	m_scrollDownArrow = false;
	HideScrollDownArrow();
}

// FUNCTION: FLATOUT 0x004e8a30
// name: inferred - as ButtonGroup::Show, the selected row is shown again
void ListBox::Show()
{
	if (m_visible)
		return;
	if (GetProperty(11) && m_unk138 && !m_moveIn && !m_unk134)
	{
		m_startPosition = GetPosition();
		m_startTime = g_windowManager->GetTime();
		WindowArea area = GetArea();
		area.m_position = GetScreenPosition();
		Vector2 center = area.GetCenter();
		Vector2 screenCenter = g_windowManager->m_rootWindow->GetArea().GetCenter();
		if (center.x < screenCenter.x)
		{
			m_targetPosition.x = m_parent->GetPosition().x - GetSize().x + 1.0f;
			m_targetPosition.y = m_startPosition.y;
		}
		else
		{
			m_targetPosition.x = m_parent->GetPosition().x + m_parent->GetSize().x + 1.0f;
			m_targetPosition.y = m_startPosition.y;
		}
		m_unk138 = 0;
		m_moveIn = 1;
		SetPosition(m_targetPosition);
	}
	m_current = m_children.Begin();
	if (m_current != m_children.End() && *m_current)
		SetSelected(*m_current);
	Window::Show();
	if (GetProperty(12) && !m_unk134)
		m_unk13C = 1;
	SelectRow(m_selectedRow, GetCurrentIndex());
}

// FUNCTION: FLATOUT 0x004e8c20
// name: inferred - as ButtonGroup::Hide, the arrows are hidden too
void ListBox::Hide()
{
	if (GetProperty(11))
		m_unk138 = 1;
	if (GetProperty(12) && m_unk13C && !m_moveOut)
	{
		m_startPosition = GetPosition();
		m_startTime = g_windowManager->GetTime();
		m_unk13C = 0;
		m_moveOut = 1;
	}
	else if (!m_moveOut || !GetProperty(12))
	{
		Window::Hide();
	}
	if (m_unk134)
		m_unk134 = 0;
	HideScrollUpArrow();
	HideScrollDownArrow();
}

// FUNCTION: FLATOUT 0x004e8d10
// name: inferred - moves the window for half a second when it is shown or hidden
void ListBox::Draw(unsigned int layer)
{
	if (m_unk134)
		return;
	if (!DrawBackground(layer))
	{
		Window::Draw(layer);
		return;
	}
	if (m_moveIn)
	{
		float fraction = 1.0f - pow(1.0f - (g_windowManager->GetTime() - m_startTime) * 2.0f, 4.0f);
		Vector2 position = m_startPosition;
		position.x = (m_targetPosition.x - m_startPosition.x) * (1.0f - fraction) + m_startPosition.x;
		SetPosition(position);
		if (fraction >= 1.0f)
		{
			SetPosition(m_startPosition);
			m_moveIn = 0;
		}
	}
	if (m_moveOut)
	{
		float fraction = 1.0f - pow(1.0f - (g_windowManager->GetTime() - m_startTime) * 2.0f, 4.0f);
		Vector2 position = m_startPosition;
		position.x = (m_targetPosition.x - m_startPosition.x) * fraction + m_startPosition.x;
		SetPosition(position);
		if (fraction >= 1.0f)
		{
			m_moveOut = 0;
			Hide();
			SetPosition(m_startPosition);
			return;
		}
	}
	Window::Draw(layer);
}

// FOLDED: FLATOUT 0x004e8d10 ?Draw@ButtonGroup@@UAEXI@Z
// name: inferred - the vtable of ButtonGroup has this address too
void ButtonGroup::Draw(unsigned int layer)
{
	if (m_unk134)
		return;
	if (!DrawBackground(layer))
	{
		Window::Draw(layer);
		return;
	}
	if (m_moveIn)
	{
		float fraction = 1.0f - pow(1.0f - (g_windowManager->GetTime() - m_startTime) * 2.0f, 4.0f);
		Vector2 position = m_startPosition;
		position.x = (m_targetPosition.x - m_startPosition.x) * (1.0f - fraction) + m_startPosition.x;
		SetPosition(position);
		if (fraction >= 1.0f)
		{
			SetPosition(m_startPosition);
			m_moveIn = 0;
		}
	}
	if (m_moveOut)
	{
		float fraction = 1.0f - pow(1.0f - (g_windowManager->GetTime() - m_startTime) * 2.0f, 4.0f);
		Vector2 position = m_startPosition;
		position.x = (m_targetPosition.x - m_startPosition.x) * fraction + m_startPosition.x;
		SetPosition(position);
		if (fraction >= 1.0f)
		{
			m_moveOut = 0;
			Hide();
			SetPosition(m_startPosition);
			return;
		}
	}
	Window::Draw(layer);
}

// FUNCTION: FLATOUT 0x004e8ec0
// name: inferred - see ButtonGroup::OnKeyPressed
bool ListBox::OnKeyPressed(int character, int key, int flags)
{
	if (m_moveOut || m_moveIn)
		return false;
	bool used = true;
	if (!character)
	{
		switch (key)
		{
		case 12:
			if (m_unk128 == 1)
				SelectPrevious();
			else
				WindowManager::Get()->PostEvent(this, MakeEvent(EVENT_CALL_SCRIPT, "onMoveLeft", 0));
			break;
		case 10:
			if (m_unk128 == 0)
				SelectPrevious();
			else
				WindowManager::Get()->PostEvent(this, MakeEvent(EVENT_CALL_SCRIPT, "onMoveUp", 0));
			break;
		case 13:
			if (m_unk128 == 1)
				SelectNext();
			else
				WindowManager::Get()->PostEvent(this, MakeEvent(EVENT_CALL_SCRIPT, "onMoveRight", 0));
			break;
		case 11:
			if (m_unk128 == 0)
				SelectNext();
			else
				WindowManager::Get()->PostEvent(this, MakeEvent(EVENT_CALL_SCRIPT, "onMoveDown", 0));
			break;
		case 8:
			OnAction();
			break;
		case 9:
			WindowManager::Get()->PostEvent(this, MakeEvent(EVENT_CALL_SCRIPT, "onEscape", 0));
			break;
		}
	}
	else
	{
		used = false;
	}
	return used;
}

// FUNCTION: FLATOUT 0x004e8fd0
// name: inferred - body of the script function SetNumRows
void ListBox::SetNumRows(int numRows)
{
	m_numRows = numRows;
	if (m_selectedRow >= numRows)
		m_selectedRow = numRows - 1;
	if (m_selectedRow == -1 && numRows > 0)
		m_selectedRow = 0;

	int numVisible = GetNumVisible();
	bool selectionHidden = true;
	int i;
	for (i = 0; i < numVisible; i++)
	{
		if (!m_children[i]->m_visible)
		{
			Event *event = MakeEvent(EVENT_SHOW_WINDOW, NULL, 0);
			WindowManager::Get()->PostEvent(m_children[i], event);
		}
		if (m_selected == m_children[i])
			selectionHidden = false;
	}

	if (selectionHidden && numRows > 0)
	{
		if (!m_selected)
			m_current = m_children.Begin();
		else
			m_current = m_children.Begin() + numVisible - 1;
		if (m_current != m_children.End())
			SetSelected(*m_current);
	}
	else if (numRows == 0)
	{
		m_current = m_children.Begin();
		if (m_current != m_children.End())
			SetSelected(*m_current);
	}

	for (i = numVisible; i < (int)m_children.GetCount(); i++)
	{
		if (m_children[i]->m_visible)
		{
			Event *event = MakeEvent(EVENT_HIDE_WINDOW, NULL, 0);
			WindowManager::Get()->PostEvent(m_children[i], event);
		}
	}
	SelectRow(m_selectedRow, GetCurrentIndex());
}

// FUNCTION: FLATOUT 0x004e9220
// name: inferred - body of the script function SetSelectedRow, position is the child that shows the row
void ListBox::SelectRow(int row, int position)
{
	bool changed = row != m_selectedRow;
	if (row >= m_numRows)
		m_selectedRow = m_numRows - 1;
	else if (row < 0 && m_numRows > 0)
		m_selectedRow = 0;
	else
		m_selectedRow = row;

	int numVisible = GetNumVisible();
	if (numVisible != 0)
	{
		if (position >= numVisible)
			position = numVisible - 1;
		if (position < 0)
			position = 0;
		if (position > m_selectedRow)
			position = m_selectedRow;
		int numHidden = m_numRows - (int)m_children.GetCount();
		if (numHidden < 0)
			numHidden = 0;
		if (m_selectedRow - position > numHidden)
			position = m_selectedRow - numHidden;
		m_current = m_children.Begin() + position;
		SetSelected(*m_current);

		int first = m_selectedRow - position;
		int last = first + numVisible - 1;
		for (int i = 0; i < numVisible; i++)
			SendNeedData(first + i);

		if (first > 0)
		{
			if (!m_scrollUpArrow && m_visible)
				ShowScrollUpArrow();
		}
		else if (m_scrollUpArrow)
			HideScrollUpArrow();

		if (last != m_numRows - 1)
		{
			if (!m_scrollDownArrow && m_visible)
				ShowScrollDownArrow();
		}
		else if (m_scrollDownArrow)
			HideScrollDownArrow();

		if (changed)
			SendSelectedRowChanged(m_selectedRow);
	}
	else
	{
		m_current = m_children.Begin();
		if (m_current != m_children.End())
			SetSelected(*m_current);
		m_selectedRow = -1;
	}
}

// FUNCTION: FLATOUT 0x004e93b0
// name: inferred - see ButtonGroup::SelectNext
void ListBox::SelectNext()
{
	SelectRow(m_selectedRow + 1, GetCurrentIndex() + 1);
}

// FUNCTION: FLATOUT 0x004e93f0
// name: inferred - see ButtonGroup::SelectPrevious
void ListBox::SelectPrevious()
{
	SelectRow(m_selectedRow - 1, GetCurrentIndex() - 1);
}

// FUNCTION: FLATOUT 0x004e9430
// name: inferred - body of the script function ScrollNext
void ListBox::ScrollNext()
{
	int position = GetCurrentIndex();
	int numVisible = GetNumVisible();
	SelectRow(m_selectedRow - position + numVisible, m_selectedRow);
}

// FUNCTION: FLATOUT 0x004e9480
// name: inferred - body of the script function Refresh
void ListBox::Refresh()
{
	if (!m_children.IsEmpty() && m_current != m_children.End())
	{
		int first = m_selectedRow - (m_current - m_children.Begin());
		int numVisible = GetNumVisible();
		for (int i = 0; i < numVisible; i++)
			SendNeedData(first + i);
	}
}

// FUNCTION: FLATOUT 0x004e94f0
// name: inferred - returns the child that shows the row, NULL if none does
Window *ListBox::GetRowWindow(int row)
{
	int current = GetCurrentIndex();
	if (current == -1)
		return NULL;
	int first = current - m_selectedRow;
	int index = first + row;
	if (index >= (int)m_children.GetCount() || index < 0)
		return NULL;
	return m_children[index];
}

// FUNCTION: FLATOUT 0x004e9540
// name: inferred - looks for a function of the script object. If there is one it lies on the stack now with the object as its first argument.
LuaValue ListBox::PushFunction(const LuaState &lua, const char *name)
{
	PushBoundObject(lua.m_state, this);
	int object = lua_gettop(lua.m_state);
	lua_pushstring(lua.m_state, name);
	lua_gettable(lua.m_state, object);
	LuaValue function(lua.m_state, lua_gettop(lua.m_state));
	if (function.IsFunction())
		lua_pushvalue(lua.m_state, object);
	return function;
}

// FUNCTION: FLATOUT 0x004e95b0
// name: inferred - two of the script functions get more than the object: "onNeedData" the window of the row and its numbers,
// "onSelectedRowChanged" the number of the row. Scripts count rows from 1.
void ListBox::CallScript(const char *function, int row)
{
	LuaState lua(g_windowManager->m_L);
	LuaStackGuard guard(lua.m_state);
	String name = function;
	if (name == "onNeedData")
	{
		Window *window = GetRowWindow(row);
		if (window)
		{
			LuaValue value = PushFunction(lua, function);
			if (value.IsFunction())
			{
				char text[32];
				PushBoundObject(lua.m_state, window);
				lua.PushNumber(row + 1);
				lua.PushNumber(FindInList(m_children, window) - m_children.Begin() + 1);
				sprintf(text, "%d", row + 1);
				lua_pushstring(lua.m_state, text);
				lua_call(value.m_state, 5, 0);
			}
		}
	}
	else if (name == "onSelectedRowChanged")
	{
		LuaValue value = PushFunction(lua, function);
		if (value.IsFunction())
		{
			lua.PushNumber(row + 1);
			lua_call(value.m_state, 2, 0);
		}
	}
	else
		Window::CallScript(function, row);
}

// FUNCTION: FLATOUT 0x004e97b0
// name: inferred - sends the script event "onNeedData" 0x666298
void ListBox::SendNeedData(int row)
{
	Event *event = MakeEvent(EVENT_CALL_SCRIPT, "onNeedData", row);
	WindowManager::Get()->PostEvent(this, event);
}

// FUNCTION: FLATOUT 0x004e9820
// name: string - "onShowScrollDownArrow" 0x666268
void ListBox::ShowScrollDownArrow()
{
	m_scrollDownArrow = true;
	Event *event = MakeEvent(EVENT_CALL_SCRIPT, "onShowScrollDownArrow", 0);
	WindowManager::Get()->PostEvent(this, event);
}

// FUNCTION: FLATOUT 0x004e9890
// name: string - "onShowScrollUpArrow" 0x666254
void ListBox::ShowScrollUpArrow()
{
	m_scrollUpArrow = true;
	Event *event = MakeEvent(EVENT_CALL_SCRIPT, "onShowScrollUpArrow", 0);
	WindowManager::Get()->PostEvent(this, event);
}

// FUNCTION: FLATOUT 0x004e9900
// name: string - "onHideScrollDownArrow" 0x66623c
void ListBox::HideScrollDownArrow()
{
	m_scrollDownArrow = false;
	Event *event = MakeEvent(EVENT_CALL_SCRIPT, "onHideScrollDownArrow", 0);
	WindowManager::Get()->PostEvent(this, event);
}

// FUNCTION: FLATOUT 0x004e9970
// name: string - "onHideScrollUpArrow" 0x666228
void ListBox::HideScrollUpArrow()
{
	m_scrollUpArrow = false;
	Event *event = MakeEvent(EVENT_CALL_SCRIPT, "onHideScrollUpArrow", 0);
	WindowManager::Get()->PostEvent(this, event);
}

// FUNCTION: FLATOUT 0x004e99e0
// name: inferred - sends the script event "onSelectedRowChanged" 0x666280
void ListBox::SendSelectedRowChanged(int row)
{
	Event *event = MakeEvent(EVENT_CALL_SCRIPT, "onSelectedRowChanged", row);
	WindowManager::Get()->PostEvent(this, event);
}

// FUNCTION: FLATOUT 0x004e9a50
// name: script - registered in table 0x65d1d8
int ListBox::SetSelectedChild(lua_State *L)
{
	ListBox *listBox = *ToObject<ListBox>(L, 1);
	Window *child = GetWindow(L, 2);
	if (listBox && child)
		listBox->SetSelected(child);
	return 0;
}

// FUNCTION: FLATOUT 0x004e9ab0
// name: script - registered in table 0x65d1d8
int ListBox::SetNumRows(lua_State *L)
{
	ListBox *listBox = *ToObject<ListBox>(L, 1);
	if (lua_type(L, 2) == LUA_TSTRING)
		listBox->SetNumRows(atoi(lua_tostring(L, 2)));
	else
		listBox->SetNumRows(LuaValue(L, 2).ToInt());
	return 0;
}

// FUNCTION: FLATOUT 0x004e9b40
// name: script - registered in table 0x65d1d8
int ListBox::SetSelectedRow(lua_State *L)
{
	ListBox *listBox = *ToObject<ListBox>(L, 1);
	int row;
	if (lua_type(L, 2) == LUA_TSTRING)
		row = atoi(lua_tostring(L, 2)) - 1;
	else
		row = LuaValue(L, 2).ToInt() - 1;
	int position = -1;
	if (lua_type(L, 3) != LUA_TNIL)
		position = LuaValue(L, 3).ToInt() - 1;
	listBox->SelectRow(row, position);
	return 0;
}

// FUNCTION: FLATOUT 0x004e9c00
// name: script - registered in table 0x65d1d8
int ListBox::GetSelectedRow(lua_State *L)
{
	ListBox *listBox = *ToObject<ListBox>(L, 1);
	LuaState lua(L);
	lua.PushNumber(listBox->m_selectedRow + 1);
	return 1;
}

// FUNCTION: FLATOUT 0x004e9c60
// name: script - registered in table 0x65d1d8
int ListBox::GetSelectedRowString(lua_State *L)
{
	char row[32];
	ListBox *listBox = *ToObject<ListBox>(L, 1);
	sprintf(row, "%d", listBox->m_selectedRow + 1);
	lua_pushstring(L, row);
	return 1;
}

// FUNCTION: FLATOUT 0x004e9cd0
// name: script - registered in table 0x65d1d8
int ListBox::MoveNext(lua_State *L)
{
	ListBox *listBox = *ToObject<ListBox>(L, 1);
	listBox->SelectRow(listBox->m_selectedRow + 1, listBox->GetCurrentIndex() + 1);
	return 0;
}

// FUNCTION: FLATOUT 0x004e9d50
// name: script - registered in table 0x65d1d8
int ListBox::MovePrev(lua_State *L)
{
	ListBox *listBox = *ToObject<ListBox>(L, 1);
	listBox->SelectRow(listBox->m_selectedRow - 1, listBox->GetCurrentIndex() - 1);
	return 0;
}

// FUNCTION: FLATOUT 0x004e9dd0
// name: script - registered in table 0x65d1d8
int ListBox::Refresh(lua_State *L)
{
	ListBox *listBox = *ToObject<ListBox>(L, 1);
	listBox->Refresh();
	return 0;
}

// FUNCTION: FLATOUT 0x004e9e10
// name: script - registered in table 0x65d1d8
int ListBox::ScrollNext(lua_State *L)
{
	ListBox *listBox = *ToObject<ListBox>(L, 1);
	listBox->ScrollNext();
	return 0;
}

// FUNCTION: FLATOUT 0x004e9e50
// name: script - registered in table 0x65d1d8
int ListBox::ScrollPrev(lua_State *L)
{
	ListBox *listBox = *ToObject<ListBox>(L, 1);
	listBox->SelectRow(listBox->m_selectedRow - listBox->GetCurrentIndex() - 1, listBox->m_selectedRow);
	return 0;
}
// FUNCTION: FLATOUT 0x004ea800
// name: inferred - registers the class "ColorButton" 0x66666c
void ColorButton::Register(lua_State *L)
{
	s_className = "ColorButton";
	RegisterLuaClass(L, s_className, CreateObject<ColorButton>, DestroyObject<ColorButton>);
	AddClassFunctions(L, s_className, g_windowFunctions);
	AddClassFunctions(L, s_className, g_colorButtonFunctions);
}

// FUNCTION: FLATOUT 0x004ea8b0
// name: inferred - constructor of the script class "ColorButton", called by its create function
ColorButton::ColorButton(lua_State *L) : Window(WINDOW_BUTTON)
{
	m_font = NULL;
	m_unkEC |= 2;
	m_flags.m_borders = false;
	m_flags.m_unk3 = false;
	m_flags.m_sound = true;
	m_flags.m_titleCentering = 3;
	m_inactiveColor.m_value = 0xFF7F7F7F;
	m_activeColor.m_value = 0xFFFFFFFF;
	s_ownedByScripts = 0;
	Init(L);
}

// FUNCTION: FLATOUT 0x004ea950
// name: inferred - see Button::AttachResource, only a font is used
void ColorButton::AttachResource(Resource *resource)
{
	if (resource->m_type == RESOURCE_FONT)
		m_font = resource;
}

// FUNCTION: FLATOUT 0x004ea970
// name: inferred - a rectangle in the color of the button, with a border if the button is selected or under the mouse
void ColorButton::Draw(unsigned int layer)
{
	if (!Window::DrawBackground(layer))
	{
		Window::Draw(layer);
		return;
	}
	WindowArea area = GetArea();
	WindowArea inner;
	Vector2 position = GetScreenPosition();
	area.m_position = position;
	float borderX = g_textScaleX;
	float borderY = g_textScaleY;
	inner.m_position.x = position.x + borderX;
	inner.m_position.y = position.y + borderY;
	inner.m_size.x = m_area.m_size.x - borderX * 2.0f;
	inner.m_size.y = m_area.m_size.y - borderY * 2.0f;
	Color border;
	border.m_value = 0xFFFFFFFF;
	if (m_isSelected)
	{
		if (m_style)
			border = m_style->m_unk8;
		DrawRectangle(area, &border);
		DrawRectangle(inner, &m_color);
	}
	else if (m_mouseOver)
	{
		if (m_style)
			border = m_style->m_color;
		DrawRectangle(area, &border);
		DrawRectangle(inner, &m_color);
	}
	else
	{
		DrawRectangle(area, &m_color);
	}
	if (m_font)
		DrawResource(m_font, NULL, 1, 1.0f, 1.0f);
	Window::Draw(layer);
}

// FUNCTION: FLATOUT 0x004eab50
// name: inferred - see Window::OnMouse2, sends "onAction" to the script
void ColorButton::OnMouse2(unsigned int x, unsigned int y)
{
	if (m_mouseOver)
		WindowManager::Get()->PostEvent(this, MakeEvent(EVENT_CALL_SCRIPT, "onAction", 0));
	Window::OnMouse2(x, y);
}

// FUNCTION: FLATOUT 0x004eacf0
// name: inferred - registers the class "List" 0x666760
void List::Register(lua_State *L)
{
	s_className = "List";
	RegisterLuaClass(L, s_className, CreateObject<List>, DestroyObject<List>);
	AddClassFunctions(L, s_className, g_windowFunctions);
	AddClassFunctions(L, s_className, g_listFunctions);
}

// FUNCTION: FLATOUT 0x004eada0
// name: inferred - constructor, stores the virtual table 0x666678
List::List(lua_State *L) : Window(WINDOW_LIST)
{
	m_activeBitmap = NULL;
	m_inactiveBitmap = NULL;
	m_items.Clear();
	m_padding.x = 10.0f;
	m_padding.y = 10.0f;
	m_flags.m_borders = true;
	m_unkEC |= 6;
	m_itemsPerPage = 0;
	m_itemsOnLastPage = 0;
	m_page = -1;
	m_numPages = 0;
	m_cells = NULL;
	m_slider = NULL;
	s_ownedByScripts = 0;
	Init(L);
}

// FUNCTION: FLATOUT 0x004eae70
// name: inferred - destructor, the list owns its items
List::~List()
{
	m_activeBitmap = NULL;
	m_inactiveBitmap = NULL;
	if (m_cells)
		delete[] m_cells;
	delete m_slider;
	for (Window **item = m_items.Begin(); item != m_items.End(); item++)
		delete *item;
	m_items.Clear();
}

// FUNCTION: FLATOUT 0x004eaf00
// name: inferred - stores what GetPosition returns, Window has the same function
void List::SetPosition(float x, float y)
{
	m_area.SetPosition(x, y);
}

// FOLDED: FLATOUT 0x004eaf00 ?SetPosition@Window@@UAEXMM@Z
// name: inferred - the vtable of Window has this address too
void Window::SetPosition(float x, float y)
{
	m_area.SetPosition(x, y);
}

// FUNCTION: FLATOUT 0x004eaf20
// name: inferred - keeps the slider at the right border
void List::SetSize(float width, float height)
{
	m_area.SetSize(width, height);
	if (m_slider)
	{
		m_slider->SetPosition(width - 10.0f - m_slider->GetWidth(), 10.0f);
		m_slider->SetSize(m_slider->GetWidth(), height - 20.0f);
	}
}

// FUNCTION: FLATOUT 0x004eafa0
// name: inferred - what the script function SetLayout calls, the places are made only once
void List::SetLayout(int numColumns, int numRows, Vector2 itemSize)
{
	m_numColumns = numColumns;
	m_numRows = numRows;
	m_itemsPerPage = numColumns * numRows;
	if (!m_cells)
	{
		m_cells = new ListCell[m_itemsPerPage];
		m_numPages = 1;
		for (int row = 0; row < m_numRows; row++)
		{
			for (int column = 0; column < m_numColumns; column++)
			{
				ListCell *cell = &m_cells[row * m_numColumns + column];
				cell->m_row = row;
				cell->m_column = column;
				cell->m_x = (column + 1) * m_padding.x + column * itemSize.x;
				cell->m_y = (row + 1) * m_padding.y + row * itemSize.y;
				cell->m_width = itemSize.x;
				cell->m_height = itemSize.y;
				cell->m_window = NULL;
			}
		}
	}
}

// FUNCTION: FLATOUT 0x004eb0c0
// name: inferred - see Button::AttachResource
void List::AttachResource(Resource *resource)
{
	if (resource->m_type == RESOURCE_BITMAP)
	{
		m_activeBitmap = resource;
		m_inactiveBitmap = resource;
	}
	else if (resource->m_type == RESOURCE_BITMAP_ACTIVE)
	{
		m_activeBitmap = resource;
	}
	else if (resource->m_type == RESOURCE_BITMAP_INACTIVE)
	{
		m_inactiveBitmap = resource;
	}
}

// FUNCTION: FLATOUT 0x004eb100
// name: inferred - see AttachResource
void List::FreeResource(Resource *resource)
{
	if (resource == m_activeBitmap)
		m_activeBitmap = NULL;
	if (resource == m_inactiveBitmap)
		m_inactiveBitmap = NULL;
}

// FUNCTION: FLATOUT 0x004eb130
// name: inferred - draws the items of the page at their places
void List::Draw(unsigned int layer)
{
	if (!Window::DrawBackground(layer))
	{
		Window::Draw(layer);
		return;
	}
	if (m_focused || (m_mouseOver && m_activeBitmap))
		DrawResource(m_activeBitmap, NULL, 1, 1.0f, 1.0f);
	else if (m_inactiveBitmap)
		DrawResource(m_inactiveBitmap, NULL, 1, 1.0f, 1.0f);
	if (m_slider)
	{
		m_slider->Draw(layer);
		if (m_slider->m_value != m_page)
			SetPage(m_slider->m_value);
	}
	Vector2 position = GetScreenPosition();
	if (m_cells)
	{
		for (int row = 0; row < m_numRows; row++)
		{
			for (int column = 0; column < m_numColumns; column++)
			{
				ListCell &cell = m_cells[row * m_numColumns + column];
				Window *window = cell.m_window;
				if (window)
				{
					window->SetPosition(position.x + cell.m_x, position.y + cell.m_y);
					window->SetSize(cell.m_width, cell.m_height);
					window->Draw(layer);
				}
			}
		}
	}
	Window::Draw(layer);
}

// FUNCTION: FLATOUT 0x004eb290
// name: inferred - the script function "ListAddItem" calls it. The item stays hidden until its page is shown.
int List::AddItem(Window *item)
{
	if (!m_cells)
		return 0;
	WindowManager::Get()->PostEvent(item, MakeEvent(EVENT_HIDE_WINDOW, NULL, 0));
	if (FindInList(m_items, item) == m_items.End())
	{
		m_items.Add(item);
		if (++m_itemsOnLastPage > m_itemsPerPage)
		{
			m_numPages++;
			m_itemsOnLastPage = 0;
			if (m_slider)
				m_slider->m_maximum = m_numPages - 1;
		}
	}
	return 0;
}

// FUNCTION: FLATOUT 0x004eb370
// name: inferred - the script function "SetPage" calls it. Behind the last page comes the first one.
void List::SetPage(int page)
{
	if (m_cells && page != m_page)
	{
		if (page >= m_numPages)
			page = 0;
		else if (page < 0)
			page = m_numPages - 1;
		Window **item = m_items.Begin() + m_itemsPerPage * page;
		for (int row = 0; row < m_numRows; row++)
		{
			for (int column = 0; column < m_numColumns; column++)
			{
				ListCell &cell = m_cells[row * m_numColumns + column];
				if (cell.m_window)
				{
					Event *event = MakeEvent(EVENT_HIDE_WINDOW, NULL, 0);
					WindowManager::Get()->PostEvent(cell.m_window, event);
				}
				if (item != m_items.End())
				{
					cell.m_window = *item;
					Event *event = MakeEvent(EVENT_SHOW_WINDOW, NULL, 0);
					WindowManager::Get()->PostEvent(cell.m_window, event);
					item++;
				}
				else
					cell.m_window = NULL;
			}
		}
		m_page = page;
		if (m_slider)
			m_slider->SetValue(page);
	}
}

// FUNCTION: FLATOUT 0x004eb530
// name: inferred - see Window::UpdateMouseOver
int List::UpdateMouseOver(const Vector2 &position)
{
	int over = Window::UpdateMouseOver(position);
	if (m_slider)
		over |= m_slider->UpdateMouseOver(position);
	for (int row = 0; row < m_numRows; row++)
	{
		for (int column = 0; column < m_numColumns; column++)
		{
			ListCell &cell = m_cells[row * m_numColumns + column];
			if (cell.m_window)
				over |= cell.m_window->UpdateMouseOver(position);
		}
	}
	return over;
}

// FUNCTION: FLATOUT 0x004eb5c0
// name: inferred - see Window::HandleEvent
int List::HandleEvent(Event *event, int unk)
{
	int handled = Window::HandleEvent(event, unk);
	if (m_slider)
		m_slider->HandleEvent(event, unk);
	if (m_cells)
	{
		for (int row = 0; row < m_numRows; row++)
		{
			for (int column = 0; column < m_numColumns; column++)
			{
				ListCell &cell = m_cells[row * m_numColumns + column];
				if (cell.m_window)
					handled |= cell.m_window->HandleEvent(event, unk);
			}
		}
	}
	return handled;
}

// FUNCTION: FLATOUT 0x004eb670
// name: script - registered in table 0x65d248
int List::SetPadding(lua_State *L)
{
	List *list = *ToObject<List>(L, 1);
	float x = LuaValue(L, 2).ToFloat();
	list->m_padding.y = LuaValue(L, 3).ToFloat();
	list->m_padding.x = x;
	return 0;
}

// FUNCTION: FLATOUT 0x004eb6d0
// name: script - registered in table 0x65d248
int List::ListAddItem(lua_State *L)
{
	List *list = *ToObject<List>(L, 1);
	List *item = *ToObject<List>(L, 2);
	list->AddItem(item);
	lua_pushnil(L);
	return 1;
}

// FUNCTION: FLATOUT 0x004eb760
// name: script - registered in table 0x65d248
int List::SetItemsPerPage(lua_State *L)
{
	List *list = *ToObject<List>(L, 1);
	list->m_itemsPerPage = LuaValue(L, 2).ToInt();
	return 0;
}

// FUNCTION: FLATOUT 0x004eb7c0
// name: script - registered in table 0x65d248
int List::GetPage(lua_State *L)
{
	List *list = *ToObject<List>(L, 1);
	lua_pushnumber(L, (lua_Number)list->m_page);
	return 1;
}

// FUNCTION: FLATOUT 0x004eb810
// name: script - registered in table 0x65d248
int List::SetPage(lua_State *L)
{
	List *list = *ToObject<List>(L, 1);
	int page = LuaValue(L, 2).ToInt();
	list->SetPage(page);
	return 0;
}

// FUNCTION: FLATOUT 0x004eb870
// name: script - registered in table 0x65d248
int List::SetLayout(lua_State *L)
{
	List *list = *ToObject<List>(L, 1);
	int numColumns = LuaValue(L, 2).ToInt();
	int numRows = LuaValue(L, 3).ToInt();
	float x = lua_tonumber(L, 4);
	float y = lua_tonumber(L, 5);
	list->SetLayout(numColumns, numRows, Vector2(x, y));
	return 0;
}
// FUNCTION: FLATOUT 0x004eba50
// name: inferred - returns what the script function "GetPage" returns, last virtual function of the class
int List::GetPage()
{
	return m_page;
}

// FUNCTION: FLATOUT 0x004eba60
// name: inferred - registers the class "Slider" 0x666888
void Slider::Register(lua_State *L)
{
	s_className = "Slider";
	RegisterLuaClass(L, s_className, CreateObject<Slider>, DestroyObject<Slider>);
	AddClassFunctions(L, s_className, g_windowFunctions);
	AddClassFunctions(L, s_className, g_sliderFunctions);
}

// FUNCTION: FLATOUT 0x004ebb50
// name: inferred - the bar starts at the position of the slider
void Slider::SetPosition(float x, float y)
{
	m_area.SetPosition(x, y);
	if (m_bar)
		m_bar->SetPosition(0.0f, 0.0f);
}

// FUNCTION: FLATOUT 0x004ebb90
// name: inferred - the bar has the size of the slider
void Slider::SetSize(float width, float height)
{
	m_area.SetSize(width, height);
	if (m_bar)
		m_bar->SetSize(width, height);
}

// FUNCTION: FLATOUT 0x004ebbc0
// name: inferred - see Window::HandleEvent
int Slider::HandleEvent(Event *event, int unk)
{
	int handled = Window::HandleEvent(event, unk);
	if (m_bar)
		m_bar->HandleEvent(event, unk);
	return handled;
}

// FUNCTION: FLATOUT 0x004ebc00
// name: inferred - see Window::UpdateMouseOver
int Slider::UpdateMouseOver(const Vector2 &position)
{
	int over = Window::UpdateMouseOver(position);
	if (m_bar)
		over |= m_bar->UpdateMouseOver(position);
	return over;
}

// FUNCTION: FLATOUT 0x004ebc30
// name: inferred - see Window::Draw
void Slider::Draw(unsigned int layer)
{
	if (Window::DrawBackground(layer) && m_bar)
		m_bar->Draw(layer);
	Window::Draw(layer);
}

// FUNCTION: FLATOUT 0x004ebc70
// name: script - registered in table 0x65d280
int Slider::SetMinimum(lua_State *L)
{
	Slider *slider = *ToObject<Slider>(L, 1);
	LuaValue value(L, 2);
	if (lua_isnumber(L, 2))
		slider->m_bar->m_minimum = value.ToInt();
	return 0;
}

// FUNCTION: FLATOUT 0x004ebce0
// name: script - registered in table 0x65d280
int Slider::GetMinimum(lua_State *L)
{
	Slider *slider = *ToObject<Slider>(L, 1);
	lua_pushnumber(L, (lua_Number)slider->m_bar->m_minimum);
	return 1;
}

// FUNCTION: FLATOUT 0x004ebd40
// name: script - registered in table 0x65d280
int Slider::SetMaximum(lua_State *L)
{
	Slider *slider = *ToObject<Slider>(L, 1);
	LuaValue value(L, 2);
	if (lua_isnumber(L, 2))
		slider->m_bar->m_maximum = value.ToInt();
	return 0;
}

// FUNCTION: FLATOUT 0x004ebdb0
// name: script - registered in table 0x65d280
int Slider::GetMaximum(lua_State *L)
{
	Slider *slider = *ToObject<Slider>(L, 1);
	lua_pushnumber(L, (lua_Number)slider->m_bar->m_maximum);
	return 1;
}

// FUNCTION: FLATOUT 0x004ebe10
// name: script - registered in table 0x65d280
int Slider::SetValue(lua_State *L)
{
	Slider *slider = *ToObject<Slider>(L, 1);
	slider->m_bar->SetValue(LuaValue(L, 2).ToInt());
	return 0;
}

// FUNCTION: FLATOUT 0x004ebe70
// name: script - registered in table 0x65d280
int Slider::GetValue(lua_State *L)
{
	Slider *slider = *ToObject<Slider>(L, 1);
	lua_pushnumber(L, (lua_Number)slider->m_bar->m_value);
	return 1;
}

// FUNCTION: FLATOUT 0x004ebed0
// name: script - registered in table 0x65d280
int Slider::SetIncrement(lua_State *L)
{
	Slider *slider = *ToObject<Slider>(L, 1);
	slider->m_bar->m_increment = LuaValue(L, 2).ToInt();
	return 0;
}

// FUNCTION: FLATOUT 0x004ebf30
// name: script - registered in table 0x65d280
int Slider::GetIncrement(lua_State *L)
{
	Slider *slider = *ToObject<Slider>(L, 1);
	lua_pushnumber(L, (lua_Number)slider->m_bar->m_increment);
	return 1;
}
// FUNCTION: FLATOUT 0x004ec0f0
// name: inferred - registers the class "CheckBox" 0x6669d0
void CheckBox::Register(lua_State *L)
{
	s_className = "CheckBox";
	RegisterLuaClass(L, s_className, CreateObject<CheckBox>, DestroyObject<CheckBox>);
	AddClassFunctions(L, s_className, g_windowFunctions);
	AddClassFunctions(L, s_className, g_checkBoxFunctions);
}

// FUNCTION: FLATOUT 0x004ec1a0
// name: inferred - constructor, stores the virtual table 0x6668f8
CheckBox::CheckBox(lua_State *L) : Window(WINDOW_CHECKBOX)
{
	m_flags.m_borders = false;
	m_flags.m_sound = true;
	m_unkEC |= 2;
	m_checked = 0;
	m_activeBitmap = NULL;
	m_inactiveBitmap = NULL;
	m_background = NULL;
	m_font = NULL;
	s_ownedByScripts = 0;
	Init(L);
}

// FUNCTION: FLATOUT 0x004ec250
// name: inferred - see Button::AttachResource, the active image is the one of a checked box in 0x4ec300
void CheckBox::AttachResource(Resource *resource)
{
	switch (resource->m_type)
	{
	case RESOURCE_BITMAP:
		m_background = resource;
		break;
	case RESOURCE_BITMAP_ACTIVE:
		m_activeBitmap = resource;
		break;
	case RESOURCE_BITMAP_INACTIVE:
		m_inactiveBitmap = resource;
		break;
	case RESOURCE_FONT:
		m_font = resource;
		break;
	}
}

// FUNCTION: FLATOUT 0x004ec2b0
// name: inferred - see AttachResource
void CheckBox::FreeResource(Resource *resource)
{
	if (m_background == resource)
		m_background = NULL;
	if (m_activeBitmap == resource)
		m_activeBitmap = NULL;
	if (m_inactiveBitmap == resource)
		m_inactiveBitmap = NULL;
	if (m_font == resource)
		m_font = NULL;
}

// FUNCTION: FLATOUT 0x004ec300
// name: inferred - the image of the state is 10 pixels from the left, the title 10 pixels from the image
void CheckBox::Draw(unsigned int layer)
{
	if (!Window::DrawBackground(layer))
	{
		Window::Draw(layer);
		return;
	}
	WindowArea area;
	area.m_position = GetScreenPosition();
	area.m_size = GetSize();
	float offset = 0.0f;
	if (m_background)
		DrawResource(m_background, NULL, 1, 1.0f, 1.0f);
	area.m_position.x += 10.0f;
	if (m_checked && m_activeBitmap)
	{
		area.m_size.x = m_activeBitmap->GetWidth();
		offset = area.m_size.x + 10.0f;
		m_activeBitmap->Draw(area, NULL, 1.0f, 1.0f);
	}
	else if (!m_checked && m_inactiveBitmap)
	{
		area.m_size.x = m_inactiveBitmap->GetWidth();
		offset = area.m_size.x + 10.0f;
		m_inactiveBitmap->Draw(area, NULL, 1.0f, 1.0f);
	}
	if (m_font)
	{
		area.m_position = GetScreenPosition();
		area.m_size = GetSize();
		area.m_position.x = (area.m_position.x + offset) * g_textScaleX;
		area.m_position.y = g_textScaleY * area.m_position.y;
		area.m_size.x = g_textScaleX * area.m_size.x;
		area.m_size.y = g_textScaleY * area.m_size.y;
		const wchar_t *text = m_title.c_str();
		if (m_font->m_type == RESOURCE_FONT)
		{
			Font *font = m_font->m_renderer;
			font->m_color = m_font->m_color;
			float scaleX = font->m_scaleX;
			float scaleY = font->m_scaleY;
			font->m_scaleX = g_textScaleX;
			font->m_scaleY = g_textScaleY;
			g_useCornerColors = 0;
			font->Draw(area.m_position.x, area.m_position.y, 0, 0.0f, text);
			font->m_scaleX = scaleX;
			font->m_scaleY = scaleY;
		}
	}
	Window::Draw(layer);
}

// FUNCTION: FLATOUT 0x004ec520
// name: inferred - see Window::OnMouse2, a click changes the state
void CheckBox::OnMouse2(unsigned int x, unsigned int y)
{
	if (m_visible && m_mouseOver)
	{
		m_checked = !m_checked;
		if (m_flags.m_callParentOnAction && m_parent)
			WindowManager::Get()->PostEvent(m_parent, MakeEvent(EVENT_CHILD_ACTION, this, 0));
		else
			WindowManager::Get()->PostEvent(this, MakeEvent(EVENT_CALL_SCRIPT, "onAction", 0));
		Window::OnMouse2(x, y);
	}
}

// FUNCTION: FLATOUT 0x004ec5e0
// name: script - registered in table 0x65d2c8
int CheckBox::GetChecked(lua_State *L)
{
	CheckBox *checkBox = *ToObject<CheckBox>(L, 1);
	lua_pushnumber(L, (lua_Number)checkBox->m_checked);
	return 1;
}

// FUNCTION: FLATOUT 0x004ec630
// name: script - registered in table 0x65d2c8
int CheckBox::SetChecked(lua_State *L)
{
	CheckBox *checkBox = *ToObject<CheckBox>(L, 1);
	checkBox->m_checked = LuaValue(L, 2).ToInt() != 0;
	return 0;
}
// FUNCTION: FLATOUT 0x004ec7d0
// name: inferred - registers the class "EditText" 0x666ae4
void EditText::Register(lua_State *L)
{
	s_className = "EditText";
	RegisterLuaClass(L, s_className, CreateObject<EditText>, DestroyObject<EditText>);
	AddClassFunctions(L, s_className, g_windowFunctions);
	AddClassFunctions(L, s_className, g_editTextFunctions);
}

// FUNCTION: FLATOUT 0x004ec880
// name: inferred - constructor, stores the virtual table 0x6669f8
EditText::EditText(lua_State *L) : Window(WINDOW_EDITTEXT)
{
	m_font = NULL;
	m_cursor = 0;
	m_blinkTime = 500;
	m_text = L"";
	m_hasSelection = false;
	m_unkEC |= 6;
	m_flags.m_borders = false;
	m_flags.m_unk3 = true;
	SetTextBufferSize(20);
	s_ownedByScripts = 0;
	Init(L);
}

// FUNCTION: FLATOUT 0x004eca30
// name: inferred - see AttachResource
void EditText::FreeResource(Resource *resource)
{
	if (resource == m_font)
		m_font = NULL;
}

// FUNCTION: FLATOUT 0x004eca50
// name: inferred - see Window::Draw: a line under the text, the selected part, the text and the blinking cursor
void EditText::Draw(unsigned int layer)
{
	if (!Window::DrawBackground(layer))
	{
		Window::Draw(layer);
		return;
	}
	WindowArea area;
	area.m_position = GetScreenPosition();
	area.m_size = GetSize();
	Color color;
	color.m_value = 0xFFFFFFFF;
	WindowArea line;
	line.m_position.x = area.m_position.x;
	line.m_position.y = area.m_position.y + area.m_size.y - 2.0f;
	line.m_size.x = area.m_size.x;
	line.m_size.y = 1.0f;
	DrawRectangle(line, &color);

	Font *font = m_font->m_renderer;
	wchar_t text[1024];
	char ansiText[1024];
	float width = 0.0f;
	float height = 0.0f;
	wcscpy(text, m_text.c_str());
	font->GetTextSize(text, &width, &height, 0);
	area.m_position.x = g_textScaleX * area.m_position.x;
	area.m_position.y = g_textScaleY * area.m_position.y + height;
	sprintf(ansiText, "%S", text);
	if (m_hasSelection)
	{
		Color selectionColor;
		selectionColor.m_value = 0x7F0000FF;
		wcsncpy(text, m_text.c_str(), m_selectionStart);
		text[m_selectionStart] = 0;
		WindowArea selection;
		selection.m_position = GetScreenPosition();
		selection.m_size = GetSize();
		width = 0.0f;
		height = 0.0f;
		font->GetTextSize(text, &width, &height, 0);
		line.m_position.x = selection.m_position.x + width;
		line.m_position.y = selection.m_size.y * 0.5f + selection.m_position.y - 5.0f;
		wcsncpy(text, m_text.c_str() + m_selectionStart, m_selectionEnd - m_selectionStart);
		text[m_selectionEnd - m_selectionStart] = 0;
		width = 0.0f;
		height = 0.0f;
		font->GetTextSize(text, &width, &height, 0);
		line.m_size.x = width;
		line.m_size.y = selection.m_size.y * 0.5f + 3.0f;
		DrawRectangle(line, &selectionColor);
	}

	wcscpy(text, m_text.c_str());
	Resource *resource = m_font;
	if (resource->m_type == RESOURCE_FONT)
	{
		Font *font = resource->m_renderer;
		Color textColor = resource->m_color;
		font->m_color = textColor;
		float scaleX = font->m_scaleX;
		float scaleY = font->m_scaleY;
		font->m_scaleX = g_textScaleX;
		font->m_scaleY = g_textScaleY;
		g_useCornerColors = 0;
		font->Draw(area.m_position.x, area.m_position.y, 0, 0.0f, text);
		font->m_scaleX = scaleX;
		font->m_scaleY = scaleY;
	}

	area.m_position = GetScreenPosition();
	area.m_size = GetSize();
	text[m_cursor] = 0;
	sprintf(ansiText, "%S", text);
	if (g_application->m_timer.m_time % (m_blinkTime * 2) < m_blinkTime)
	{
		float cursorX = 0.0f;
		float cursorHeight = 0.0f;
		font->GetTextSize(text, &cursorX, &cursorHeight, 0);
		line.m_position.x = cursorX + area.m_position.x;
		line.m_position.y = area.m_size.y * 0.5f + area.m_position.y - 5.0f;
		line.m_size.x = 1.5f;
		line.m_size.y = area.m_size.y * 0.5f + 3.0f;
		DrawRectangle(line, &color);
	}
	Window::Draw(layer);
}

// FUNCTION: FLATOUT 0x004ecec0
// name: inferred - body of the script function SetTextBufferSize
void EditText::SetTextBufferSize(int size)
{
	if (size != m_textBufferSize)
	{
		m_textBuffer.assign(1, L'\0');
		m_textBufferSize = size;
	}
}

// FUNCTION: FLATOUT 0x004ecf30
// name: inferred - body of the script function SetTextBuffer
void EditText::SetTextBuffer(const wchar_t *text)
{
	if (text)
	{
		m_textBuffer = text;
		m_text = m_textBuffer;
		m_cursor = m_text.size();
		m_selectionStart = 0;
		m_selectionEnd = m_text.size();
		m_hasSelection = true;
	}
}

// FUNCTION: FLATOUT 0x004ecf90
// name: inferred - body of the script function GetTextBuffer
const char *EditText::GetTextBuffer()
{
	char buffer[1024];
	if (m_text.size() > 0)
		m_textBuffer = m_text;
	const wchar_t *text = m_textBuffer.c_str();
	if (!text)
		return NULL;
	_snprintf(buffer, m_textBufferSize + 1, "%S", text);
	m_textBufferAnsi = buffer;
	return m_textBufferAnsi.c_str();
}

// FUNCTION: FLATOUT 0x004ed040
// name: inferred - body of the script function ResetTextBuffer
void EditText::ResetTextBuffer()
{
	m_cursor = 0;
	m_text = L"";
	m_textBuffer.assign(1, L'\0');
}

// FUNCTION: FLATOUT 0x004ed0c0
// name: inferred - the keys that change the text without a character. The text is ready with the return key.
void EditText::HandleKey(int key, int unk)
{
	switch (key)
	{
	case VK_BACK:
		if (m_hasSelection)
		{
			m_text.erase(m_selectionStart, m_selectionEnd - m_selectionStart);
			m_cursor = m_selectionStart;
			m_selectionStart = 0;
			m_selectionEnd = 0;
			m_hasSelection = false;
		}
		else if (m_cursor > 0)
		{
			m_text.erase(m_cursor - 1, 1);
			m_cursor--;
		}
		break;
	case VK_RETURN:
		if (m_text.size() > 0)
		{
			m_textBuffer = m_text;
			m_textBuffer[m_cursor] = 0;
			m_text = L"";
			m_cursor = 0;
			WindowManager::Get()->PostEvent(this, MakeEvent(EVENT_CALL_SCRIPT, "onTextEntered", 0));
		}
		break;
	case VK_LEFT:
		if (m_cursor > 0)
			m_cursor--;
		if (GetKeyState(VK_SHIFT) & 0x8000)
		{
			if (!m_hasSelection)
			{
				m_selectionEnd = m_cursor + 1;
				m_hasSelection = true;
				m_selectionStart = m_cursor;
			}
			else if (m_cursor >= m_selectionStart)
				m_selectionEnd = m_cursor;
			else
				m_selectionStart = m_cursor;
			if (m_selectionStart == m_selectionEnd)
				m_hasSelection = false;
		}
		else
			m_hasSelection = false;
		break;
	case VK_RIGHT:
		if (m_cursor < m_text.size())
			m_cursor++;
		if (GetKeyState(VK_SHIFT) & 0x8000)
		{
			if (!m_hasSelection)
			{
				m_selectionStart = m_cursor - 1;
				m_hasSelection = true;
				m_selectionEnd = m_cursor;
			}
			else if (m_cursor <= m_selectionEnd)
				m_selectionStart = m_cursor;
			else
				m_selectionEnd = m_cursor;
			if (m_selectionStart == m_selectionEnd)
				m_hasSelection = false;
		}
		else
			m_hasSelection = false;
		break;
	case VK_DELETE:
		if (m_hasSelection)
		{
			m_text.erase(m_selectionStart, m_selectionEnd - m_selectionStart);
			m_cursor = m_selectionStart;
			m_selectionStart = 0;
			m_selectionEnd = 0;
			m_hasSelection = false;
		}
		else
			m_text.erase(m_cursor, 1);
		break;
	}
}

// FUNCTION: FLATOUT 0x004ed350
// name: inferred - replaces the selection by a character. Backspace and return are keys, a tab is ignored.
void EditText::InsertCharacter(int character, int unk)
{
	switch (character)
	{
	case '\b':
	case '\r':
		HandleKey(character, unk);
		break;
	case '\t':
		break;
	default:
		if (m_text.size() < m_textBufferSize)
		{
			if (m_hasSelection)
			{
				m_text.erase(m_selectionStart, m_selectionEnd - m_selectionStart);
				m_cursor = m_selectionStart;
				m_selectionStart = 0;
				m_selectionEnd = 0;
				m_hasSelection = false;
			}
			if (m_cursor == m_text.size())
				m_text.append(1, (wchar_t)character);
			else
				m_text.insert(m_cursor, (const wchar_t *)&character);
			m_cursor++;
		}
		break;
	}
}

// FUNCTION: FLATOUT 0x004ed440
// name: inferred - a character is inserted, other keys move the cursor or delete
bool EditText::OnKeyPressed(int character, int key, int flags)
{
	if (character)
		InsertCharacter(character, flags);
	else
		HandleKey(key, flags);
	return true;
}

// FUNCTION: FLATOUT 0x004ed470
// name: script - registered in table 0x65d2e0
int EditText::ResetTextBuffer(lua_State *L)
{
	EditText *editText = *ToObject<EditText>(L, 1);
	editText->ResetTextBuffer();
	return 0;
}

// FUNCTION: FLATOUT 0x004ed4b0
// name: script - registered in table 0x65d2e0
int EditText::SetTextBufferSize(lua_State *L)
{
	EditText *editText = *ToObject<EditText>(L, 1);
	editText->SetTextBufferSize(LuaValue(L, 2).ToInt());
	return 0;
}

// FUNCTION: FLATOUT 0x004ed510
// name: script - registered in table 0x65d2e0
int EditText::GetTextBufferSize(lua_State *L)
{
	EditText *editText = *ToObject<EditText>(L, 1);
	lua_pushnumber(L, (lua_Number)editText->m_textBufferSize);
	return 1;
}

// FUNCTION: FLATOUT 0x004ed560
// name: script - registered in table 0x65d2e0
int EditText::SetTextBuffer(lua_State *L)
{
	wchar_t buffer[1024];
	EditText *editText = *ToObject<EditText>(L, 1);
	if (lua_isuserdata(L, 2))
	{
		editText->SetTextBuffer((const wchar_t *)lua_touserdata(L, 2));
	}
	else if (lua_isstring(L, 2))
	{
		const char *text = lua_tostring(L, 2);
		if (text)
		{
			swprintf(buffer, L"%S", text);
			editText->SetTextBuffer(buffer);
		}
	}
	return 0;
}

// FUNCTION: FLATOUT 0x004ed610
// name: script - registered in table 0x65d2e0
int EditText::GetTextBuffer(lua_State *L)
{
	EditText *editText = *ToObject<EditText>(L, 1);
	lua_pushstring(L, editText->GetTextBuffer());
	return 1;
}

// FUNCTION: FLATOUT 0x004ed660
// name: script - registered in table 0x65d2e0
int EditText::GetTextBufferUnicode(lua_State *L)
{
	EditText *editText = *ToObject<EditText>(L, 1);
	lua_pushlightuserdata(L, (void *)editText->m_textBuffer.c_str());
	return 1;
}
// FUNCTION: FLATOUT 0x004edbe0
// name: inferred - registers the class "StatusBar" 0x666c38
void StatusBar::Register(lua_State *L)
{
	s_className = "StatusBar";
	RegisterLuaClass(L, s_className, CreateObject<StatusBar>, DestroyObject<StatusBar>);
	AddClassFunctions(L, s_className, g_windowFunctions);
	AddClassFunctions(L, s_className, g_statusBarFunctions);
}

// FUNCTION: FLATOUT 0x004edc90
// name: inferred - constructor of the script class "StatusBar", called by its create function
StatusBar::StatusBar(lua_State *L) : Window(WINDOW_STATUSBAR)
{
	WindowArea screen = g_windowManager->m_rootWindow->GetArea();
	Resource *font = g_windowManager->m_font;
	WindowArea area;
	area.m_position.x = 10.0f;
	area.m_position.y = 10.0f;
	area.m_size.y = font->GetHeight();
	area.m_size.x = screen.m_size.x - 20.0f;
	SetArea(area);
	m_children.Clear();
	m_flags.m_layer = 6;
	s_ownedByScripts = 0;
	Init(L);
}

// FUNCTION: FLATOUT 0x004edd90
// name: inferred - shows the status text of the window manager
void StatusBar::Draw(unsigned int layer)
{
	wchar_t text[1024];
	if (layer != m_flags.m_layer)
		return;
	swprintf(text, L"%S", g_windowManager->m_statusText.c_str());
	SetTitle(text);
	DrawResource(g_windowManager->m_font, NULL, 1, 1.0f, 1.0f);
	Window::Draw(layer);
}

// FUNCTION: FLATOUT 0x004edf60
// name: inferred - registers the class "ProgressBar" 0x666d20
void ProgressBar::Register(lua_State *L)
{
	s_className = "ProgressBar";
	RegisterLuaClass(L, s_className, CreateObject<ProgressBar>, DestroyObject<ProgressBar>);
	AddClassFunctions(L, s_className, g_windowFunctions);
	AddClassFunctions(L, s_className, g_progressBarFunctions);
}

// FUNCTION: FLATOUT 0x004ee010
// name: inferred - constructor, stores the virtual table 0x666c48
ProgressBar::ProgressBar(lua_State *L) : Window(WINDOW_PROGRESSBAR)
{
	m_unk134 = 1;
	m_tickEnd = 1;
	m_value = 0;
	s_ownedByScripts = 0;
	m_unk130 = 2.0f;
	m_flags.m_borders = false;
	Init(L);
}

// FUNCTION: FLATOUT 0x004ee0a0
// name: inferred - one rectangle for every tick, the first half goes from color 0 to 1 and the second from 1 to 2
void ProgressBar::Draw(unsigned int layer)
{
	if (!Window::DrawBackground(layer))
	{
		Window::Draw(layer);
		return;
	}
	WindowArea tick;
	WindowArea area;
	area.m_position = GetScreenPosition();
	area.m_size = GetSize();
	tick.m_position.y = area.m_position.y;
	tick.m_size.y = area.m_size.y;
	if (m_unk134 == 1)
	{
		float width = (area.m_size.x - (m_tickEnd - 1) * m_unk130) / m_tickEnd;
		for (int i = 0; i < m_tickEnd - 1; i++)
		{
			float number = (float)i;
			tick.m_position.x = (number * width) + (number * m_unk130) + area.m_position.x;
			tick.m_size.x = width;
			Color color;
			if (i < m_value)
			{
				int half = (unsigned int)floor(m_tickEnd * 0.5f);
				Color from;
				Color to;
				if (i < half)
				{
					from = m_gradientColors[0];
					to = m_gradientColors[1];
				}
				else
				{
					from = m_gradientColors[1];
					to = m_gradientColors[2];
				}
				float amount = (float)(i % half) / half;
				color = Color((unsigned int)(((from.m_value >> 16) & 0xFF) * (1.0f - amount) + ((to.m_value >> 16) & 0xFF) * amount),
					(unsigned int)(((from.m_value >> 8) & 0xFF) * (1.0f - amount) + ((to.m_value >> 8) & 0xFF) * amount),
					(unsigned int)((from.m_value & 0xFF) * (1.0f - amount) + (to.m_value & 0xFF) * amount),
					(unsigned int)((from.m_value >> 24) * (1.0f - amount) + (to.m_value >> 24) * amount));
			}
			else
			{
				color = m_gradientColors[3];
			}
			DrawRectangle(tick, &color);
		}
	}
	Window::Draw(layer);
}

// FUNCTION: FLATOUT 0x004ee3b0
// name: script - registered in table 0x65d320
int ProgressBar::SetTickCount(lua_State *L)
{
	if (lua_type(L, 1) != LUA_TNIL && lua_type(L, 1) == LUA_TTABLE)
	{
		LuaValue data = LuaValue(L, 1)["data"];
		if (lua_isuserdata(L, data.m_index))
		{
			ProgressBar *bar = (ProgressBar *)data.ToUserData();
			bar->m_tickEnd = LuaValue(L, 2).ToInt() + 1;
		}
	}
	return 0;
}

// FUNCTION: FLATOUT 0x004ee440
// name: script - registered in table 0x65d320
int ProgressBar::GetTickCount(lua_State *L)
{
	LuaState lua(L);
	if (lua_type(L, 1) != LUA_TNIL && lua_type(L, 1) == LUA_TTABLE)
	{
		LuaValue data = LuaValue(L, 1)["data"];
		if (lua_isuserdata(L, data.m_index))
		{
			ProgressBar *bar = (ProgressBar *)data.ToUserData();
			lua.PushNumber(bar->m_tickEnd - 1);
		}
	}
	return 1;
}

// FUNCTION: FLATOUT 0x004ee4d0
// name: script - registered in table 0x65d320
int ProgressBar::SetValue(lua_State *L)
{
	if (lua_type(L, 1) != LUA_TNIL && lua_type(L, 1) == LUA_TTABLE)
	{
		LuaValue data = LuaValue(L, 1)["data"];
		if (lua_isuserdata(L, data.m_index))
		{
			ProgressBar *bar = (ProgressBar *)data.ToUserData();
			bar->m_value = LuaValue(L, 2).ToInt();
		}
	}
	return 0;
}

// FUNCTION: FLATOUT 0x004ee560
// name: script - registered in table 0x65d320
int ProgressBar::GetValue(lua_State *L)
{
	if (lua_type(L, 1) != LUA_TNIL && lua_type(L, 1) == LUA_TTABLE)
	{
		LuaValue data = LuaValue(L, 1)["data"];
		if (lua_isuserdata(L, data.m_index))
		{
			ProgressBar *bar = (ProgressBar *)data.ToUserData();
			lua_pushnumber(L, (lua_Number)bar->m_value);
		}
	}
	return 1;
}

// FUNCTION: FLATOUT 0x004ee5e0
// name: script - registered in table 0x65d320
int ProgressBar::SetGradientColor(lua_State *L)
{
	LuaState lua(L);
	if (lua_type(lua.m_state, 1) != LUA_TNIL && lua_type(lua.m_state, 1) == LUA_TTABLE)
	{
		LuaValue data = LuaValue(lua.m_state, 1)["data"];
		if (lua_isuserdata(lua.m_state, data.m_index))
		{
			ProgressBar *bar = (ProgressBar *)data.ToUserData();
			int index = LuaValue(lua.m_state, 2).ToInt();
			if (lua_type(lua.m_state, 3) == LUA_TTABLE)
			{
				LuaValue color(lua.m_state, 3);
				int r = color[1].ToInt();
				int g = color[2].ToInt();
				int b = color[3].ToInt();
				int a = color[4].ToInt();
				bar->m_gradientColors[index].m_value = D3DCOLOR_ARGB(a, r, g, b);
			}
		}
	}
	return 0;
}

// FUNCTION: FLATOUT 0x004ee890
// name: inferred - constructor, stores the virtual table 0x666d60
MenuItemWindow::MenuItemWindow() : Window((int)WINDOW_MENUITEM)
{
	m_font = NULL;
	m_bitmap = NULL;
	m_unkEC |= 4;
	m_color.m_value = 0xFFFFFFFF;
	m_flags.m_borders = false;
	m_flags.m_unk7 = true;
	m_flags.m_titleCentering = 2;
	lua_State *L = g_scriptHost->m_lua->m_state;
	lua_pushnil(L);
	Init(L);
	lua_pop(L, 1);
}

// FUNCTION: FLATOUT 0x004ee950
// name: inferred - see Button::AttachResource
void MenuItemWindow::AttachResource(Resource *resource)
{
	if (!resource)
		return;
	if (resource->m_type == RESOURCE_FONT)
		m_font = resource;
	if (resource->m_type == RESOURCE_BITMAP)
		m_bitmap = resource;
}

// FUNCTION: FLATOUT 0x004ee980
// name: inferred - see AttachResource
void MenuItemWindow::FreeResource(Resource *resource)
{
	if (resource == m_font)
		m_font = NULL;
	else if (resource == m_bitmap)
		m_bitmap = NULL;
}

// FUNCTION: FLATOUT 0x004ee9b0
// name: inferred - calls the function set with SetCallback1
void MenuItemWindow::OnAction()
{
	if (m_callback1)
	{
		Vector2 position(0.0f, 0.0f);
		m_callback1(position, this, m_callbackData1);
	}
}

// FUNCTION: FLATOUT 0x004ee9f0
// name: inferred - see Window::Show, sends no events
void MenuItemWindow::Show()
{
	m_visible = true;
}

// FUNCTION: FLATOUT 0x004eea00
// name: inferred - see Window::Hide, sends no events
void MenuItemWindow::Hide()
{
	m_visible = false;
}

// FUNCTION: FLATOUT 0x004eea10
// name: inferred - the image is cut in three, only the middle part gets wider
void MenuItemWindow::Draw(unsigned int layer)
{
	if (!Window::DrawBackground(layer))
	{
		Window::Draw(layer);
		return;
	}
	if (m_bitmap)
	{
		if (m_font)
		{
			WindowArea source;
			WindowArea target;
			Vector2 size = GetSize();
			WindowArea area = GetArea();
			target.m_position.x = area.m_position.x;
			target.m_position.y = area.m_position.y;
			target.m_size.y = area.m_size.y;
			source.m_position.x = 0.0f;
			source.m_position.y = 0.0f;
			source.m_size.x = 0.25f;
			source.m_size.y = 1.0f;
			target.m_size.x = 16.0f;
			m_bitmap->Draw(target, source, &m_color);
			source.m_position.x = 0.25f;
			source.m_size.x = 0.75f;
			Font *font = m_font->m_renderer;
			float scaleX = font->m_scaleX;
			float scaleY = font->m_scaleY;
			font->m_scaleX = g_textScaleX;
			font->m_scaleY = g_textScaleY;
			font->GetTextWidth(m_title.c_str());
			font->m_scaleX = scaleX;
			font->m_scaleY = scaleY;
			target.m_position.x = area.m_position.x + 16.0f;
			target.m_size.x = size.x - 32.0f;
			m_bitmap->Draw(target, source, &m_color);
			target.m_position.x = size.x - 32.0f + target.m_position.x;
			target.m_size.x = 16.0f;
			source.m_position.x = 0.75f;
			source.m_size.x = 1.0f;
			m_bitmap->Draw(target, source, &m_color);
		}
		else
		{
			DrawResource(m_bitmap, &m_color, 1, 1.0f, 1.0f);
		}
	}
	if (m_font)
		DrawResource(m_font, &m_color, 1, 1.0f, 1.0f);
}

// FUNCTION: FLATOUT 0x004eec00
// name: inferred - gives the number of the key to the function set with SetCallback0
bool MenuItemWindow::OnKeyPressed(int character, int key, int flags)
{
	Vector2 position;
	if (character == 0 && m_callback0)
	{
		switch (key)
		{
		case 12:
			position.x = 12.0f;
			m_callback0(position, this, m_callbackData0);
			break;
		case 13:
			position.x = 13.0f;
			m_callback0(position, this, m_callbackData0);
			break;
		case 10:
			position.x = 10.0f;
			m_callback0(position, this, m_callbackData0);
			return true;
		case 11:
			position.x = 11.0f;
			m_callback0(position, this, m_callbackData0);
			return true;
		case 8:
			OnAction();
			return true;
		case 9:
			position.x = 9.0f;
			m_callback0(position, this, m_callbackData0);
			return true;
		}
	}
	return false;
}

// FUNCTION: FLATOUT 0x004eecd0
// name: string - "onChange" 0x666e40, body of the script function SetValue of sliders
void SliderBar::SetValue(int value)
{
	if (value < m_minimum)
		value = m_minimum;
	else if (value > m_maximum)
		value = m_maximum;
	m_value = value;
	Event *event = MakeEvent(EVENT_CALL_SCRIPT, "onChange", 0);
	WindowManager::Get()->PostEvent(m_slider, event);
}

const luaL_reg g_windowManagerFunctions[] =
{
	{ "SetFocus", WindowManager::SetFocus },
	{ "GetFocus", WindowManager::GetFocus },
	{ "SetStatusText", WindowManager::SetStatusText },
	{ "SetToolTip", WindowManager::SetStatusText },
	{ "ActivateWindow", WindowManager::ActivateWindow },
	{ "DeactivateWindow", WindowManager::DeactivateWindow },
	{ "RemoveWindow", WindowManager::RemoveWindow },
	{ "NewResource", WindowManager::NewResource },
	{ "GetResource", WindowManager::GetResource },
	{ "DeleteResource", WindowManager::DeleteResource },
	{ "GetResourceSize", WindowManager::GetResourceSize },
	{ "SetResourceColor", WindowManager::SetResourceColor },
	{ "SetResourceFade", WindowManager::SetResourceFade },
	{ "SetSubCoordinates", WindowManager::SetSubCoordinates },
	{ "SetOriginalImageSize", WindowManager::SetOriginalImageSize },
	{ "GetTextWidth", WindowManager::GetTextWidth },
	{ "QuitMenu", WindowManager::QuitMenu },
	{ "RepostEvent", WindowManager::RepostEvent },
	{ "SetExclusive", WindowManager::SetExclusive },
	{ "EnterMenu", WindowManager::EnterMenu },
	{ "GetMenuResult", WindowManager::GetMenuResult },
	{ "GetWindow", WindowManager::GetWindow },
	{ "GetWindowByHandle", WindowManager::GetWindowByHandle },
	{ "SetTextInput", WindowManager::SetTextInput },
	{ "GetTextInput", WindowManager::GetTextInput },
	{ "ResetTextInput", WindowManager::ResetTextInput },
	{ NULL, NULL }
};

const luaL_reg g_windowFunctions[] =
{
	{ "Type", Window::Type },
	{ "SetColor", Window::SetColor },
	{ "GetColor", Window::GetColor },
	{ "SetFocus", Window::SetFocus },
	{ "GetFocus", Window::GetFocus },
	{ "SetTitle", Window::SetTitle },
	{ "SetTitleCentering", Window::SetTitleCentering },
	{ "SetText", Window::SetTitle },
	{ "SetTitle", Window::SetTitle },
	{ "GetTitle", Window::GetTitle },
	{ "SetPosition", Window::SetPosition },
	{ "SetSize", Window::SetSize },
	{ "SetToolTip", Window::SetToolTip },
	{ "SetMouseOverText", Window::SetMouseOverText },
	{ "IsSelected", Window::IsSelected },
	{ "SetSelected", Window::SetSelected },
	{ "GetSelected", Window::GetSelected },
	{ "AttachResource", Window::AttachResource },
	{ "FreeResource", Window::FreeResource },
	{ "ShowWindow", Window::ShowWindow },
	{ "HideWindow", Window::HideWindow },
	{ "IsVisible", Window::IsVisible },
	{ "ShowBorders", Window::ShowBorders },
	{ "SetWindowStyle", Window::SetWindowStyle },
	{ "AddChild", Window::AddChild },
	{ "RemoveChild", Window::RemoveChild },
	{ "GetParent", Window::GetParent },
	{ "CallParentOnAction", Window::CallParentOnAction },
	{ "SetMouseOverCallback", Window::SetMouseOverCallback },
	{ "SetDrawBackgroundColor", Window::SetDrawBackgroundColor },
	{ "SetDrawCallback", Window::SetDrawCallback },
	{ "SetSound", Window::SetSound },
	{ "SetLayer", Window::SetLayer },
	{ "Clone", Window::Clone },
	{ "GetHandle", Window::GetHandle },
	{ NULL, NULL }
};

const luaL_reg g_staticTextFunctions[] =
{
	{ "WordWrap", StaticText::WordWrap },
	{ "GetTitleWidth", StaticText::GetTitleWidth },
	{ NULL, NULL }
};

const luaL_reg g_buttonFunctions[] =
{
	{ "SetActiveColor", Button::SetActiveColor },
	{ "GetActiveColor", Button::GetActiveColor },
	{ "SetInactiveColor", Button::SetInactiveColor },
	{ "GetInactiveColor", Button::GetInactiveColor },
	{ NULL, NULL }
};

const luaL_reg g_buttonGroupFunctions[] =
{
	{ "SetSelectedChild", ButtonGroup::SetSelectedChild },
	{ NULL, NULL }
};

const luaL_reg g_frameFunctions[] =
{
	{ "AlignChild", Frame::AlignChild },
	{ NULL, NULL }
};

const luaL_reg g_listBoxFunctions[] =
{
	{ "SetSelectedChild", ListBox::SetSelectedChild },
	{ "SetNumRows", ListBox::SetNumRows },
	{ "SetSelectedRow", ListBox::SetSelectedRow },
	{ "GetSelectedRow", ListBox::GetSelectedRow },
	{ "GetSelectedRowString", ListBox::GetSelectedRowString },
	{ "MoveNext", ListBox::MoveNext },
	{ "MovePrev", ListBox::MovePrev },
	{ "Refresh", ListBox::Refresh },
	{ "ScrollNext", ListBox::ScrollNext },
	{ "ScrollPrev", ListBox::ScrollPrev },
	{ NULL, NULL }
};

const luaL_reg g_listFunctions[] =
{
	{ "SetPadding", List::SetPadding },
	{ "ListAddItem", List::ListAddItem },
	{ "SetLayout", List::SetLayout },
	{ "SetItemsPerPage", List::SetItemsPerPage },
	{ "SetPage", List::SetPage },
	{ "GetPage", List::GetPage },
	{ NULL, NULL }
};

const luaL_reg g_colorButtonFunctions[] =
{
	{ NULL, NULL }
};

const luaL_reg g_sliderFunctions[] =
{
	{ "SetMinimum", Slider::SetMinimum },
	{ "GetMinimum", Slider::GetMinimum },
	{ "SetMaximum", Slider::SetMaximum },
	{ "GetMaximum", Slider::GetMaximum },
	{ "SetValue", Slider::SetValue },
	{ "GetValue", Slider::GetValue },
	{ "SetIncrement", Slider::SetIncrement },
	{ "GetIncrement", Slider::GetIncrement },
	{ NULL, NULL }
};

const luaL_reg g_checkBoxFunctions[] =
{
	{ "SetChecked", CheckBox::SetChecked },
	{ "GetChecked", CheckBox::GetChecked },
	{ NULL, NULL }
};

const luaL_reg g_editTextFunctions[] =
{
	{ "ResetTextBuffer", EditText::ResetTextBuffer },
	{ "SetTextBufferSize", EditText::SetTextBufferSize },
	{ "GetTextBufferSize", EditText::GetTextBufferSize },
	{ "SetTextBuffer", EditText::SetTextBuffer },
	{ "GetTextBuffer", EditText::GetTextBuffer },
	{ "GetTextBufferUnicode", EditText::GetTextBufferUnicode },
	{ NULL, NULL }
};

const luaL_reg g_statusBarFunctions[] =
{
	{ NULL, NULL }
};

const luaL_reg g_progressBarFunctions[] =
{
	{ "SetTickCount", ProgressBar::SetTickCount },
	{ "GetTickCount", ProgressBar::GetTickCount },
	{ "SetValue", ProgressBar::SetValue },
	{ "GetValue", ProgressBar::GetValue },
	{ "SetGradientColor", ProgressBar::SetGradientColor },
	{ NULL, NULL }
};
