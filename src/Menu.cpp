// The list of buttons that the menu scripts fill and walk through.
// File name: inferred (see Menu.h).
#include "Menu.h"
#include "LuaObject.h"
#include "LuaTable.h"
#include "Phrases.h"
#include "ScriptHost.h"
#include "Sound.h"
#include <stdlib.h>

const char *Menu::s_className;

// FUNCTION: FLATOUT 0x004df700
// name: inferred - constructor, registers the class "Menu" 0x661528 and its two constants
Menu::Menu()
{
	m_name = NULL;
	lua_State *L = g_scriptHost->m_lua->m_state;
	RegisterObject(L, "Menu", this);
	AddClassFunctions(L, s_className, g_menuFunctions);
	m_unk28 = 0;
	m_unk24 = 0;
	m_unk94 = 0;
	m_buttonImage = NULL;
	m_background = NULL;
	int top = lua_gettop(L);
	SetNumber(L, LUA_GLOBALSINDEX, "MENU_VERTICAL", MENU_VERTICAL);
	SetNumber(L, LUA_GLOBALSINDEX, "MENU_HORIZONTAL", MENU_HORIZONTAL);
	m_unk68 = 0;
	m_buttonsEnabled = 0;
	Reset();
	lua_settop(L, top);
}

// FUNCTION: FLATOUT 0x004df800
// name: inferred - destructor
Menu::~Menu()
{
	lua_State *L = g_scriptHost->m_lua->m_state;
	if (s_className)
	{
		UnregisterLuaClass(L, s_className);
		lua_pushstring(L, s_className);
		lua_pushnil(L);
		lua_rawset(L, LUA_GLOBALSINDEX);
		s_className = NULL;
	}
	Reset();
}

// FUNCTION: FLATOUT 0x004df860
// name: inferred - LeaveMenu 0x4e16c0 calls it, gives back all windows of the menu
void Menu::Reset()
{
	CallDeinitFunction();
	m_orientation = MENU_VERTICAL;
	m_name = NULL;
	m_unk20 = 0;
	m_unk0 = 0;
	m_buttonsEnabled = 0;
	m_buttonChangeLocked = 0;
	m_unk24 = 0;
	m_unk28 = 0;
	m_activeItem = 0;
	m_unk18 = 0;
	m_firstItem = 0;
	m_buttonImage = NULL;
	g_windowManager->m_rootWindow->FreeResource(m_background);
	m_unk60 = m_time;
	m_title = L"";
	m_subTitle = L"";
	m_background = NULL;
	m_unk58 = 0;
	m_unk5C = 0;
	m_unk3C = 1;
	m_unk38 = 1;
	m_unk64 = m_time;
	m_unk40.x = 20.0f;
	m_unk40.y = 28.0f;
	m_unk50 = m_unk40;
	m_unk48.x = 3.0f;
	m_unk48.y = 2.0f;
	if (m_orientation == MENU_VERTICAL)
	{
		m_position.x = 32.0f;
		m_position.y = 224.0f;
		m_spacing.x = 0.0f;
		m_spacing.y = 4.0f;
	}
	else
	{
		m_position.x = 304.0f;
		m_position.y = 432.0f;
		m_spacing.x = 60.0f;
		m_spacing.y = 0.0f;
	}
	m_defaultSpacing.x = 60.0f;
	m_defaultSpacing.y = 0.0f;
	for (MenuItem *item = m_items.m_begin; item != m_items.m_end; item++)
	{
		if (item->m_window)
		{
			g_windowManager->m_rootWindow->RemoveChild(item->m_window);
			item->m_distance = -1;
			item->m_window = NULL;
		}
	}
	m_items.Clear();
}

// FUNCTION: FLATOUT 0x004df990
// name: inferred - body of the script function SetActiveItem 0x4e1710, which counts from 1
void Menu::SetActiveItem(int item)
{
	if (m_items.GetCount() == 0)
		return;
	if (item > m_items.GetCount() - 1)
		item = m_items.GetCount() - 1;
	if (item < 0)
		item = 0;
	m_activeItem = item;
	m_firstItem = item - 13;
	if (m_firstItem < 0)
		m_firstItem = 0;
	m_unk24 = 0;
	MenuItem &active = m_items[item];
	active.m_unkC = 1;
	active.m_window->SetSelected((Window *)NULL);
	g_windowManager->SetFocus(active.m_window);
	PlaceItems();
	m_unk94 ^= 1;
	for (MenuItem *other = m_items.m_begin; other != m_items.m_end; other++)
		other->m_window->Hide();
}

// FUNCTION: FLATOUT 0x004e02e0
// name: inferred - gives the items their places, the active one lies at the position of the menu
void Menu::PlaceItems()
{
	int end = m_firstItem + 25;
	if (end > m_items.GetCount())
		end = m_items.GetCount();
	Vector2 position;
	position.x = 320.0f;
	position.y = m_position.y;
	int i;
	for (i = m_firstItem; i < m_activeItem; i++)
	{
		MenuItem &item = m_items[i];
		if (m_orientation == MENU_VERTICAL)
			position.y -= item.m_size.y;
		else
			position.x -= item.m_size.x;
		position.x -= m_spacing.x;
		position.y -= m_spacing.y;
	}
	for (i = m_firstItem; i < end; i++)
	{
		MenuItem &item = m_items[i];
		item.m_window->Show();
		item.m_position.x = position.x;
		item.m_position.y = position.y;
		item.m_distance = abs(i - m_activeItem);
		if (m_orientation == MENU_VERTICAL)
			position.y += item.m_size.y;
		else
			position.x += item.m_size.x;
		position.x += m_spacing.x;
		position.y += m_spacing.y;
	}
}

// FUNCTION: FLATOUT 0x004e0c60
// name: inferred - calls the function that the script stored as "deinit_function" 0x6656d4
void Menu::CallDeinitFunction()
{
	if (!m_name)
		return;
	lua_State *L = g_scriptHost->m_lua->m_state;
	LuaStackGuard guard(L);
	lua_getglobal(L, m_name);
	int table = lua_gettop(L);
	lua_pushstring(L, "deinit_function");
	lua_gettable(L, table);
	if (lua_type(L, lua_gettop(L)) == LUA_TFUNCTION)
		lua_call(L, 0, 0);
}

// FUNCTION: FLATOUT 0x004e1380
// name: script
static int UnlockButtonChange(lua_State *L)
{
	Menu **menu = CheckObject<Menu>(L, 1);
	(*menu)->m_buttonChangeLocked = 0;
	return 0;
}

// FUNCTION: FLATOUT 0x004e13d0
// name: script
static int LockButtonChange(lua_State *L)
{
	Menu **menu = CheckObject<Menu>(L, 1);
	(*menu)->m_buttonChangeLocked = 1;
	return 0;
}

// FUNCTION: FLATOUT 0x004e1420
// name: script
static int EnableButtons(lua_State *L)
{
	LuaStackGuard guard(L);
	Menu *menu = *CheckObject<Menu>(L, 1);
	menu->m_buttonsEnabled = 1;
	menu->SetActiveItem(menu->m_activeItem);
	menu->PlaceItems();
	return 0;
}

// FUNCTION: FLATOUT 0x004e1490
// name: script
static int DisableButtons(lua_State *L)
{
	LuaStackGuard guard(L);
	Menu *menu = *CheckObject<Menu>(L, 1);
	menu->m_buttonsEnabled = 0;
	return 0;
}

// FUNCTION: FLATOUT 0x004e14f0
// name: script
static int GetCurrentButton(lua_State *L)
{
	Menu **menu = CheckObject<Menu>(L, 1);
	lua_pushnumber(L, (*menu)->m_activeItem);
	return 1;
}

// FUNCTION: FLATOUT 0x004e1550
// name: script
static int SetMenuTitle(lua_State *L)
{
	Menu *menu = *CheckObject<Menu>(L, 1);
	if (lua_type(L, 2) == LUA_TNUMBER)
		menu->m_title = GetPhrase((unsigned int)lua_tonumber(L, 2));
	else
		menu->m_title = (const wchar_t *)luaL_checkstring(L, 2);
	return 0;
}

// FUNCTION: FLATOUT 0x004e1600
// name: script
static int SetMenuSubTitle(lua_State *L)
{
	Menu *menu = *CheckObject<Menu>(L, 1);
	if (lua_type(L, 2) == LUA_TNUMBER)
		menu->m_subTitle = GetPhrase((unsigned int)lua_tonumber(L, 2));
	else
		menu->m_subTitle = (const wchar_t *)luaL_checkstring(L, 2);
	if (lua_gettop(L) > 2)
	{
		menu->m_unk60 = menu->m_time;
		menu->m_unk3C = 1;
		menu->m_unk5C = 0;
	}
	return 0;
}

// FUNCTION: FLATOUT 0x004e16c0
// name: script
static int LeaveMenu(lua_State *L)
{
	Menu **menu = CheckObject<Menu>(L, 1);
	(*menu)->Reset();
	return 0;
}

// FUNCTION: FLATOUT 0x004e1710
// name: script
static int SetActiveItem(lua_State *L)
{
	Menu *menu = *CheckObject<Menu>(L, 1);
	int item = (int)(unsigned int)luaL_checknumber(L, 2);
	menu->SetActiveItem(item - 1);
	return 0;
}

const luaL_reg g_menuFunctions[] =	// 0x0065d000, without "SetMenu" 0x4e1780, which is not written yet
{
	{ "LeaveMenu", LeaveMenu },
	{ "LockButtonChange", LockButtonChange },
	{ "UnlockButtonChange", UnlockButtonChange },
	{ "EnableButtons", EnableButtons },
	{ "DisableButtons", DisableButtons },
	{ "GetCurrentButton", GetCurrentButton },
	{ "SetMenuTitle", SetMenuTitle },
	{ "SetMenuSubTitle", SetMenuSubTitle },
	{ "SetActiveItem", SetActiveItem },
	{ NULL, NULL }
};
