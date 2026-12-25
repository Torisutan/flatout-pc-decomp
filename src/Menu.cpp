// The list of buttons that the menu scripts fill and walk through.
// File name: inferred (see Menu.h).
#include "Menu.h"
#include "FloatToInt.h"
#include "LuaObject.h"
#include "LuaTable.h"
#include "Phrases.h"
#include "ScriptHost.h"
#include "Sound.h"
#include <math.h>
#include <stdlib.h>

const char *Menu::s_className;

// FUNCTION: FLATOUT 0x004df700
// name: inferred - constructor, registers the class "Menu" 0x661528 and its two constants
Menu::Menu()
{
	m_name = NULL;
	lua_State *L = g_scriptHost->m_lua->m_state;
	RegisterObject(L, "Menu");
	AddClassFunctions(L, s_className, g_menuFunctions);
	m_unk28 = 0;
	m_unk24 = 0;
	m_unk94 = 0;
	m_buttonImage = NULL;
	m_background = NULL;
	int top = lua_gettop(L);
	SetNumber(L, LUA_GLOBALSINDEX, "MENU_VERTICAL", MENU_VERTICAL);
	SetNumber(L, LUA_GLOBALSINDEX, "MENU_HORIZONTAL", MENU_HORIZONTAL);
	m_font = NULL;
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
	m_shownItem = 0;
	m_firstItem = 0;
	m_buttonImage = NULL;
	g_windowManager->m_rootWindow->FreeResource(m_background);
	m_unk60 = m_time;
	m_title = L"";
	m_subTitle = L"";
	m_background = NULL;
	m_titleAlpha = 0;
	m_subTitleAlpha = 0;
	m_unk3C = 1;
	m_unk38 = 1;
	m_unk64 = m_time;
	Vector2 position(20.0f, 28.0f);
	m_unk40 = position;
	m_unk50 = position;
	m_unk48 = Vector2(3.0f, 2.0f);
	if (m_orientation == MENU_VERTICAL)
	{
		m_position = Vector2(32.0f, 224.0f);
		m_spacing = Vector2(0.0f, 4.0f);
	}
	else
	{
		m_position = Vector2(304.0f, 432.0f);
		m_spacing = Vector2(60.0f, 0.0f);
	}
	m_defaultSpacing = Vector2(60.0f, 0.0f);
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

// FUNCTION: FLATOUT 0x004dfa90
// name: inferred - 0x462930 calls it for every frame: the action of the active item, brightness of the items, movement to the active item
void Menu::Update(float time, float frameTime)
{
	CallUpdateFunction(time);
	if (!m_buttonsEnabled)
		return;
	switch (m_unk0)
	{
	case 1:
		CallItemAction();
		m_unk0 = 0;
		break;
	case 2:
		CallBackAction();
		m_unk0 = 0;
		break;
	}
	int i = 0;
	for (MenuItem *item = m_items.m_begin; item != m_items.m_end; item++)
	{
		if (item->m_unkC)
		{
			item->m_activeTime = time;
			item->m_unkC = 0;
		}
		if (i == m_activeItem && item->m_unk0 == 0)
			item->m_alpha = cosf((item->m_activeTime - time) * 5.0f - 1.57079637f) * 0.25f + 0.75f;
		else
		{
			float fade = (unsigned int)item->m_distance * 0.04f;
			item->m_alpha = 0.5f - fade * 0.5f;
		}
		if (item->m_resource)
		{
			if (i == m_activeItem)
				item->m_resourceAlpha = 1.0f - (cosf((item->m_activeTime - time) * 5.0f - 1.57079637f) + 1.0f) * 0.5f;
			else
				item->m_resourceAlpha = 0.0f;
			item->m_alpha = 1.0f;
		}
		i++;
	}
	if (m_unk38)
	{
		float progress = (time - m_unk64) * 0.5f;
		if (progress >= 1.0f)
		{
			progress = 1.0f;
			m_unk38 = 0;
		}
		float alpha = 1.0f - powf(1.0f - progress, 4.0f);
		m_unk40.y = 28.0f;
		m_unk40.x = (1.0f - alpha) * m_unk50.x + 20.0f;
		m_unk48.x = alpha * 3.0f;
		m_unk48.y = alpha * 2.0f;
		m_titleAlpha = alpha;
	}
	else
	{
		m_unk40 = Vector2(20.0f, 28.0f);
		m_unk48 = Vector2(3.0f, 2.0f);
	}
	if (m_unk3C)
	{
		float progress = time - m_unk60;
		if (progress >= 1.0f)
		{
			progress = 1.0f;
			m_unk3C = 0;
		}
		m_subTitleAlpha = 1.0f - powf(1.0f - progress, 4.0f);
	}
	m_time = time;
	float target = (float)m_activeItem;
	float difference = target - m_shownItem;
	float distance = fabsf(difference);
	float step;
	if (distance > 1.0f)
		step = distance * frameTime * 3.5f;
	else
		step = frameTime * 3.5f;
	if (distance <= step)
	{
		m_shownItem = target;
		if (m_unk24)
		{
			for (MenuItem *item = m_items.m_begin; item != m_items.m_end; item++)
				item->m_unkC = 1;
		}
		m_unk24 = 0;
	}
	else
	{
		m_unk24 = 1;
		if (difference < 0.0f)
			m_shownItem -= step;
		else
			m_shownItem += step;
	}
}

// FUNCTION: FLATOUT 0x004dfd30
// name: inferred - gives the windows of the items their places and colors, m_shownItem lies at the position of the menu
void Menu::DrawItems()
{
	if (m_items.m_end == m_items.m_begin)
		return;
	if (m_unk20)
	{
		m_unk2C = m_time;
		m_unk20 = 0;
	}
	int first = FloatToInt((float)(floor(m_shownItem) + 0.1f));
	float fraction = m_shownItem - floorf(m_shownItem);
	MenuItem &shown = m_items[first];
	float halfWidth = shown.m_size.x * 0.5f;
	Vector2 position;
	position.x = 320.0f - halfWidth;
	position.y = m_position.y;
	for (int i = 0; i < first; i++)
	{
		MenuItem &item = m_items[i];
		if (m_orientation == MENU_VERTICAL)
			position.y -= item.m_size.y;
		else
			position.x -= item.m_size.x;
		position.x -= m_spacing.x;
		position.y -= m_spacing.y;
	}
	if (first < m_items.GetCount() - 1)
	{
		if (m_orientation == MENU_VERTICAL)
			position.y -= fraction * shown.m_size.y;
		else
			position.x -= (m_items[first + 1].m_size.x * 0.5f + halfWidth) * fraction;
		position.x -= fraction * m_spacing.x;
		position.y -= fraction * m_spacing.y;
	}
	for (MenuItem *item = m_items.m_begin; item != m_items.m_end; item++)
	{
		Window *window = item->m_window;
		item->m_position = position;
		if (m_orientation == MENU_VERTICAL)
			position.y += item->m_size.y;
		else
			position.x += item->m_size.x;
		position.x += m_spacing.x;
		position.y += m_spacing.y;
		window->SetPosition(item->m_position);
		Color color;
		color.m_value = ((unsigned int)(item->m_alpha * 255.0f) << 24) | (window->m_color.m_value & 0xFFFFFF);
		window->SetColor(color);
		window->SetSize(item->m_size);
		window->SetTitle(item->m_text);
	}
}

// FUNCTION: FLATOUT 0x004e0040
// name: inferred - draws the resources of the items and the glow of the active one over them
void Menu::DrawResources()
{
	for (MenuItem *item = m_items.m_begin; item != m_items.m_end; item++)
	{
		if (item->m_resource)
		{
			Color color;
			color.m_value = ((unsigned int)(item->m_resourceAlpha * 255.0f) << 24) | 0xFFFFFF;
			WindowArea area;
			area.m_position = item->m_position;
			area.m_size = item->m_size;
			item->m_resource->Draw(area, NULL, 1.0f, 1.0f);
			Resource *glow = g_windowManager->FindResourceByName("circleglow");
			if (glow && glow->m_image)
			{
				Material *image = glow->m_image;
				switch (glow->m_type)
				{
				case RESOURCE_BITMAP:
				case RESOURCE_BITMAP_ACTIVE:
				case RESOURCE_BITMAP_INACTIVE:
				case RESOURCE_TEXTURE:
				{
					int saved = image->m_unk14;
					image->m_unk14 = 3;
					glow->Draw(area, &color, 1.0f, 1.0f);
					image->m_unk14 = saved;
					break;
				}
				}
			}
		}
	}
}

// FUNCTION: FLATOUT 0x004e0140
// name: inferred - draws the title with a shadow and the subtitle
void Menu::DrawTitle()
{
	if (g_windowManager->m_menuActive && m_font && m_title)
	{
		Color savedColor = m_font->m_color;
		float scaleX = m_font->m_scaleX;
		float scaleY = m_font->m_scaleY;
		float alpha = m_titleAlpha * 0.25f;
		Color color;
		color.m_value = 0;
		color.m_alpha = alpha * 255.0f;
		m_font->m_scaleX = g_textScaleX;
		m_font->m_scaleY = g_textScaleY;
		m_font->m_color = color;
		m_font->Draw((m_unk48.x + m_unk40.x) * g_textScaleX, (m_unk48.y + m_unk40.y) * g_textScaleY, 0, 0.0f, m_title);
		color.m_value = 0xFFFFFF;
		color.m_alpha = m_titleAlpha * 255.0f;
		m_font->m_color = color;
		m_font->Draw(g_textScaleX * m_unk40.x, g_textScaleY * m_unk40.y, 0, 0.0f, m_title);
		if (m_subTitle)
		{
			color.m_alpha = m_subTitleAlpha * 255.0f;
			m_font->m_color = color;
			float height = m_font->m_scaleY * m_font->m_lineHeight;
			m_font->m_scaleX = g_textScaleX * 0.8f;
			m_font->m_scaleY = g_textScaleY * 0.8f;
			m_font->Draw(g_textScaleX * 20.0f, g_textScaleY * 28.0f + height * 2.0f, 0, 0.0f, m_subTitle);
		}
		m_font->m_color = savedColor;
		m_font->m_scaleX = scaleX;
		m_font->m_scaleY = scaleY;
	}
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

// FUNCTION: FLATOUT 0x004e0500
// name: inferred - called for the key 10, the items start where they lie and move by one place
void Menu::OnUp()
{
	if (m_orientation != MENU_VERTICAL)
	{
		CallUpFunction();
		return;
	}
	if (m_activeItem == 0 || m_unk24)
		return;
	CallItemLeave();
	int oldItem = m_activeItem;
	SetActiveItem(oldItem - 1);
	m_unk20 = 1;
	m_unk24 = 1;
	m_unk2C = m_time;
	PlaceItems();
	Vector2 step(0.0f, m_spacing.y + 32.0f);
	for (unsigned int i = 0; i < m_items.GetCount(); i++)
	{
		MenuItem &item = m_items[i];
		int place = i - m_activeItem - 1;
		item.m_moveStart.x = item.m_position.x;
		item.m_moveStart.y = item.m_position.y;
		item.m_moveEnd.x = step.x * place + m_position.x;
		item.m_moveEnd.y = step.y * place + m_position.y;
	}
	CallButtonChangeFunction(oldItem, m_activeItem);
	CallItemEnter();
}

// FUNCTION: FLATOUT 0x004e0620
// name: inferred - called for the key 11, the items start where they lie and move by one place
void Menu::OnDown()
{
	if (m_orientation != MENU_VERTICAL)
	{
		CallDownFunction();
		return;
	}
	if (m_activeItem >= m_items.GetCount() - 1 || m_unk24)
		return;
	CallItemLeave();
	int oldItem = m_activeItem;
	SetActiveItem(oldItem + 1);
	m_unk20 = 1;
	m_unk24 = 1;
	m_unk2C = m_time;
	Vector2 step(0.0f, m_spacing.y + 32.0f);
	PlaceItems();
	for (unsigned int i = 0; i < m_items.GetCount(); i++)
	{
		MenuItem &item = m_items[i];
		int place = i - m_activeItem + 1;
		item.m_moveStart.x = item.m_position.x;
		item.m_moveStart.y = item.m_position.y;
		item.m_moveEnd.x = step.x * place + m_position.x;
		item.m_moveEnd.y = step.y * place + m_position.y;
	}
	CallButtonChangeFunction(oldItem, m_activeItem);
	CallItemEnter();
}

// FUNCTION: FLATOUT 0x004e0760
// name: inferred - called for the key 12, the items move from their old places to the new ones
void Menu::OnLeft()
{
	if (m_activeItem == 0 || m_orientation != MENU_HORIZONTAL)
		return;
	CallItemLeave();
	int i;
	for (i = 0; i < m_items.GetCount(); i++)
	{
		MenuItem &item = m_items[i];
		item.m_moveEnd.x = item.m_position.x;
		item.m_moveEnd.y = item.m_position.y;
	}
	int oldItem = m_activeItem;
	SetActiveItem(oldItem - 1);
	m_unk20 = 1;
	m_unk24 = 1;
	m_unk2C = m_time;
	PlaceItems();
	for (i = m_activeItem; i >= 0; i--)
	{
		MenuItem &item = m_items[i];
		item.m_moveStart.x = item.m_position.x;
		item.m_moveStart.y = item.m_position.y;
	}
	for (i = m_activeItem + 1; i < m_items.GetCount(); i++)
	{
		MenuItem &item = m_items[i];
		item.m_moveStart.x = item.m_position.x;
		item.m_moveStart.y = item.m_position.y;
	}
	CallButtonChangeFunction(oldItem, m_activeItem);
	CallItemEnter();
}

// FUNCTION: FLATOUT 0x004e0960
// name: inferred - called for the key 13, the items move from their old places to the new ones
void Menu::OnRight()
{
	if (m_activeItem >= m_items.GetCount() - 1 || m_orientation != MENU_HORIZONTAL)
		return;
	CallItemLeave();
	int i;
	for (i = 0; i < m_items.GetCount(); i++)
	{
		MenuItem &item = m_items[i];
		item.m_moveEnd.x = item.m_position.x;
		item.m_moveEnd.y = item.m_position.y;
	}
	int oldItem = m_activeItem;
	SetActiveItem(oldItem + 1);
	m_unk20 = 1;
	m_unk24 = 1;
	m_unk2C = m_time;
	PlaceItems();
	for (i = m_activeItem - 1; i >= 0; i--)
	{
		MenuItem &item = m_items[i];
		item.m_moveStart.x = item.m_position.x;
		item.m_moveStart.y = item.m_position.y;
	}
	for (i = m_activeItem; i < m_items.GetCount(); i++)
	{
		MenuItem &item = m_items[i];
		item.m_moveStart.x = item.m_position.x;
		item.m_moveStart.y = item.m_position.y;
	}
	CallButtonChangeFunction(oldItem, m_activeItem);
	CallItemEnter();
}

// FUNCTION: FLATOUT 0x004e0b90
// name: inferred - calls the function that the script stored as "back_action" 0x6656e4 in its table "options"
void Menu::CallBackAction()
{
	lua_State *L = g_scriptHost->m_lua->m_state;
	LuaStackGuard guard(L);
	lua_getglobal(L, m_name);
	int table = lua_gettop(L);
	lua_pushstring(L, "options");
	lua_gettable(L, table);
	int options = lua_gettop(L);
	if (lua_type(L, options) == LUA_TTABLE)
	{
		lua_pushstring(L, "back_action");
		lua_gettable(L, options);
		if (lua_type(L, lua_gettop(L)) == LUA_TFUNCTION)
		{
			StartMenuSound(2);
			lua_call(L, 0, 0);
		}
		else
			StartMenuSound(3);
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

// FUNCTION: FLATOUT 0x004e0ce0
// name: inferred - calls the function that the script stored as "up_function" 0x6656c8
void Menu::CallUpFunction()
{
	if (!m_name)
		return;
	lua_State *L = g_scriptHost->m_lua->m_state;
	LuaStackGuard guard(L);
	lua_getglobal(L, m_name);
	int table = lua_gettop(L);
	lua_pushstring(L, "up_function");
	lua_gettable(L, table);
	if (lua_type(L, lua_gettop(L)) == LUA_TFUNCTION)
	{
		StartMenuSound(0);
		lua_call(L, 0, 0);
	}
}

// FUNCTION: FLATOUT 0x004e0d70
// name: inferred - calls the function that the script stored as "down_function"
void Menu::CallDownFunction()
{
	if (!m_name)
		return;
	lua_State *L = g_scriptHost->m_lua->m_state;
	LuaStackGuard guard(L);
	lua_getglobal(L, m_name);
	int table = lua_gettop(L);
	lua_pushstring(L, "down_function");
	lua_gettable(L, table);
	if (lua_type(L, lua_gettop(L)) == LUA_TFUNCTION)
	{
		StartMenuSound(0);
		lua_call(L, 0, 0);
	}
}

// FUNCTION: FLATOUT 0x004e0e00
// name: inferred - calls the function that the script stored as "buttonchange_function" 0x6656a0
void Menu::CallButtonChangeFunction(int oldItem, int newItem)
{
	if (!m_name)
		return;
	lua_State *L = g_scriptHost->m_lua->m_state;
	LuaStackGuard guard(L);
	lua_getglobal(L, m_name);
	int table = lua_gettop(L);
	lua_pushstring(L, "buttonchange_function");
	lua_gettable(L, table);
	if (lua_type(L, lua_gettop(L)) == LUA_TFUNCTION)
	{
		lua_pushnumber(L, oldItem + 1);
		lua_pushnumber(L, newItem + 1);
		lua_call(L, 2, 0);
	}
}

// FUNCTION: FLATOUT 0x004e0ec0
// name: inferred - calls the function that the script stored as "init_function" 0x665690
void Menu::CallInitFunction()
{
	if (!m_name)
		return;
	lua_State *L = g_scriptHost->m_lua->m_state;
	LuaStackGuard guard(L);
	lua_getglobal(L, m_name);
	int table = lua_gettop(L);
	lua_pushstring(L, "init_function");
	lua_gettable(L, table);
	if (lua_type(L, lua_gettop(L)) == LUA_TFUNCTION)
		lua_call(L, 0, 0);
}

// FUNCTION: FLATOUT 0x004e0f40
// name: inferred - calls the function that the script stored as "preinit_function" 0x66567c
void Menu::CallPreinitFunction()
{
	if (!m_name)
		return;
	lua_State *L = g_scriptHost->m_lua->m_state;
	LuaStackGuard guard(L);
	lua_getglobal(L, m_name);
	int table = lua_gettop(L);
	lua_pushstring(L, "preinit_function");
	lua_gettable(L, table);
	if (lua_type(L, lua_gettop(L)) == LUA_TFUNCTION)
		lua_call(L, 0, 0);
}

// FUNCTION: FLATOUT 0x004e0fc0
// name: inferred - calls the function that the script stored as "update_function" 0x66566c
void Menu::CallUpdateFunction(float time)
{
	if (!m_name)
		return;
	lua_State *L = g_scriptHost->m_lua->m_state;
	LuaStackGuard guard(L);
	lua_getglobal(L, m_name);
	int table = lua_gettop(L);
	lua_pushstring(L, "update_function");
	lua_gettable(L, table);
	if (lua_type(L, lua_gettop(L)) == LUA_TFUNCTION)
	{
		lua_pushnumber(L, time);
		lua_call(L, 1, 0);
	}
}

// FUNCTION: FLATOUT 0x004e1050
// name: inferred - SetMenu 0x4e1780 gives it to the window of every item, the menu is the last argument
static bool OnMenuKey(const Vector2 &position, Window *window, void *data)
{
	Menu *menu = (Menu *)data;
	if (!menu)
		return false;
	if (!menu->m_buttonsEnabled)
		return false;
	switch ((unsigned int)position.x)
	{
	case 10:
		if (!menu->m_buttonChangeLocked)
			menu->OnUp();
		break;
	case 11:
		if (!menu->m_buttonChangeLocked)
			menu->OnDown();
		break;
	case 12:
		if (!menu->m_buttonChangeLocked)
		{
			StartMenuSound(0);
			menu->OnLeft();
		}
		break;
	case 13:
		if (!menu->m_buttonChangeLocked)
		{
			StartMenuSound(0);
			menu->OnRight();
		}
		break;
	case 9:
		menu->m_unk0 = 2;
		break;
	}
	return true;
}

// FUNCTION: FLATOUT 0x004e1110
// name: inferred - SetMenu 0x4e1780 gives it to the window of every item, the menu is the last argument
static bool OnMenuAction(const Vector2 &position, Window *window, void *data)
{
	Menu *menu = (Menu *)data;
	if (!menu)
		return false;
	if (!menu->m_buttonsEnabled)
		return false;
	if (menu->m_items[menu->m_activeItem].m_unk0 == 0)
		menu->m_unk0 = 1;
	return true;
}

// FUNCTION: FLATOUT 0x004e1140
// name: inferred - calls the function at place 3 of the script table of the active item
void Menu::CallItemAction()
{
	int index = m_activeItem + 1;
	lua_State *L = g_scriptHost->m_lua->m_state;
	LuaStackGuard guard(L);
	lua_getglobal(L, m_name);
	int table = lua_gettop(L);
	lua_pushstring(L, "items");
	lua_gettable(L, table);
	int items = lua_gettop(L);
	if (lua_type(L, items) == LUA_TTABLE)
	{
		lua_rawgeti(L, items, index);
		int item = lua_gettop(L);
		lua_rawgeti(L, item, 3);
		if (lua_type(L, lua_gettop(L)) == LUA_TFUNCTION)
		{
			StartMenuSound(1);
			lua_call(L, 0, 0);
		}
	}
}

// FUNCTION: FLATOUT 0x004e1200
// name: inferred - calls the function at place 4 of the script table of the active item
void Menu::CallItemEnter()
{
	int index = m_activeItem + 1;
	if (!m_buttonsEnabled)
		return;
	lua_State *L = g_scriptHost->m_lua->m_state;
	LuaStackGuard guard(L);
	lua_getglobal(L, m_name);
	int table = lua_gettop(L);
	lua_pushstring(L, "items");
	lua_gettable(L, table);
	int items = lua_gettop(L);
	if (lua_type(L, items) == LUA_TTABLE)
	{
		lua_rawgeti(L, items, index);
		int item = lua_gettop(L);
		if (lua_type(L, item) == LUA_TTABLE)
		{
			lua_rawgeti(L, item, 4);
			if (lua_type(L, lua_gettop(L)) == LUA_TFUNCTION)
				lua_call(L, 0, 0);
		}
	}
}

// FUNCTION: FLATOUT 0x004e12d0
// name: inferred - calls the function at place 5 of the script table of the active item
void Menu::CallItemLeave()
{
	int index = m_activeItem + 1;
	lua_State *L = g_scriptHost->m_lua->m_state;
	LuaStackGuard guard(L);
	lua_getglobal(L, m_name);
	int table = lua_gettop(L);
	lua_pushstring(L, "items");
	lua_gettable(L, table);
	int items = lua_gettop(L);
	if (lua_type(L, items) == LUA_TTABLE)
	{
		lua_rawgeti(L, items, index);
		int item = lua_gettop(L);
		lua_rawgeti(L, item, 5);
		if (lua_type(L, lua_gettop(L)) == LUA_TFUNCTION)
			lua_call(L, 0, 0);
	}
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
		menu->m_subTitleAlpha = 0;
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

// FUNCTION: FLATOUT 0x004e1780
// name: script
static int SetMenu(lua_State *L)
{
	LuaStackGuard guard(L);
	Menu *menu = *CheckObject<Menu>(L, 1);
	const char *name = luaL_checkstring(L, 2);
	lua_getglobal(L, name);
	LuaValue table(L);
	Resource *title = g_windowManager->FindResourceByName("Title14");
	Font *font = title->m_renderer;
	float scaleX = font->m_scaleX;
	float scaleY = font->m_scaleY;
	font->m_scaleX = 1.0f;
	font->m_scaleY = 1.0f;
	menu->Reset();
	menu->m_name = name;
	menu->CallPreinitFunction();
	LuaValue options = table["options"];
	if (options.IsTable())
	{
		LuaValue value = options["orientation"];
		if (value.IsNumeric())
			menu->m_orientation = value.ToInt();
		value = options["position"];
		if (value.IsTable())
			menu->m_position = Vector2(value[1].ToFloat(), value[2].ToFloat());
		menu->m_spacing.x = menu->m_defaultSpacing.x;
		menu->m_spacing.y = menu->m_defaultSpacing.y;
		value = options["button"];
		if (value.IsTable())
			menu->m_buttonImage = (Resource *)value.GetUserData("image");
		value = options["background"];
		if (value.IsUserData())
		{
			menu->m_background = (Resource *)value.ToUserData();
			g_windowManager->m_rootWindow->AttachResource(menu->m_background);
		}
		value = options["title"];
		if (value.IsNumber())
			menu->m_title = GetPhrase(value.ToInt());
		else if (value.IsString())
			menu->m_title = (const wchar_t *)value.ToString();
		value = options["subtitle"];
		if (value.IsString())
			menu->m_subTitle = (const wchar_t *)value.ToString();
	}
	LuaValue items = table["items"];
	if (items.IsTable())
	{
		for (int i = 0; i < items.GetCount(); i++)
		{
			LuaValue entry = items[i + 1];
			MenuItem item;
			item.m_distance = i;
			item.m_unk4 = 1;
			item.m_unk0 = 0;
			item.m_resource = NULL;
			Window *window = new MenuItemWindow;
			item.m_window = window;
			LuaValue content = entry[1];
			item.m_text = L"";
			if (content.IsNumber())
			{
				item.m_text = GetPhrase(content.ToInt());
				float width = 0.0f;
				float height = 0.0f;
				font->GetTextSize(item.m_text, &width, &height, 0);
				item.m_size.x = width;
				item.m_size.y = 32.0f;
				window->AttachResource(title);
				window->AttachResource(menu->m_buttonImage);
			}
			else if (content.IsString())
			{
				item.m_text = (const wchar_t *)content.ToString();
				float width = 0.0f;
				float height = 0.0f;
				font->GetTextSize(item.m_text, &width, &height, 0);
				item.m_size.x = width;
				item.m_size.y = 32.0f;
				window->AttachResource(title);
				window->AttachResource(menu->m_buttonImage);
			}
			if (content.IsUserData())
			{
				Resource *image = (Resource *)content.ToUserData();
				item.m_size.x = image->GetWidth();
				item.m_size.y = image->GetHeight();
				window->AttachResource(image);
			}
			LuaValue resource = entry[2];
			if (!resource.IsNil())
				item.m_resource = (Resource *)resource.ToUserData();
			LuaValue enter = entry[4];
			if (!enter.IsFunction() && !enter.IsNil())
				item.m_unk0 = 1;
			g_windowManager->ActivateWindow(window);
			window->SetCallback1(OnMenuAction, menu);
			window->SetCallback0(OnMenuKey, menu);
			menu->m_items.Add(item);
		}
	}
	font->m_scaleX = scaleX;
	font->m_scaleY = scaleY;
	menu->m_buttonsEnabled = 1;
	menu->SetActiveItem(0);
	for (MenuItem *item = menu->m_items.m_begin; item != menu->m_items.m_end; item++)
		item->m_window->Hide();
	menu->PlaceItems();
	menu->m_unk50.x = 1.0f - menu->m_font->GetTextWidth(menu->m_title);
	menu->m_unk50.y = 28.0f;
	menu->CallInitFunction();
	menu->CallButtonChangeFunction(-1, menu->m_activeItem);
	menu->CallItemEnter();
	return 0;
}

const luaL_reg g_menuFunctions[] =	// 0x0065d000
{
	{ "SetMenu", SetMenu },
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
