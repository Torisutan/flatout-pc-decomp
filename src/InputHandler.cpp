// Script class "InputHandler".
// File name: script - the name of the class; functions 0x4ea010..0x4ea6c0.
#include "InputHandler.h"
#include "ScriptHost.h"
#include "Controller.h"

const char *InputHandler::s_className;
int InputHandler::s_ownedByScripts;

// FUNCTION: FLATOUT 0x004ea010
// name: inferred - registers the class "InputHandler" 0x666568 and the table "KeyCodes"
void InputHandler::Register(lua_State *L)
{
	s_className = "InputHandler";
	RegisterLuaClass(L, s_className, CreateObject<InputHandler>, DestroyObject<InputHandler>);
	AddClassFunctions(L, s_className, g_windowFunctions);
	AddClassFunctions(L, s_className, g_inputHandlerFunctions);

	lua_newtable(L);
	int table = lua_gettop(L);
	lua_pushstring(L, "KeyCodes");
	lua_pushvalue(L, table);
	lua_settable(L, LUA_GLOBALSINDEX);
	SetNumber(L, table, "BUTTON_A", BUTTON_A);
	SetNumber(L, table, "BUTTON_B", BUTTON_B);
	SetNumber(L, table, "BUTTON_X", BUTTON_X);
	SetNumber(L, table, "BUTTON_Y", BUTTON_Y);
	SetNumber(L, table, "BUTTON_EXTRA1", BUTTON_EXTRA1);
	SetNumber(L, table, "BUTTON_EXTRA2", BUTTON_EXTRA2);
	SetNumber(L, table, "BUTTON_EXTRA3", BUTTON_EXTRA3);
	SetNumber(L, table, "BUTTON_EXTRA4", BUTTON_EXTRA4);
	SetNumber(L, table, "BUTTON_START", BUTTON_START);
	SetNumber(L, table, "BUTTON_SELECT", BUTTON_SELECT);
	SetNumber(L, table, "BUTTON_UP", BUTTON_UP);
	SetNumber(L, table, "BUTTON_DOWN", BUTTON_DOWN);
	SetNumber(L, table, "BUTTON_LEFT", BUTTON_LEFT);
	SetNumber(L, table, "BUTTON_RIGHT", BUTTON_RIGHT);
	SetNumber(L, table, "BUTTON_DIGITAL_UP", BUTTON_DIGITAL_UP);
	SetNumber(L, table, "BUTTON_DIGITAL_DOWN", BUTTON_DIGITAL_DOWN);
	SetNumber(L, table, "BUTTON_DIGITAL_LEFT", BUTTON_DIGITAL_LEFT);
	SetNumber(L, table, "BUTTON_DIGITAL_RIGHT", BUTTON_DIGITAL_RIGHT);
	SetNumber(L, table, "BUTTON_LEFT_TRIGGER", BUTTON_LEFT_TRIGGER);
	SetNumber(L, table, "BUTTON_RIGHT_TRIGGER", BUTTON_RIGHT_TRIGGER);
}

// FUNCTION: FLATOUT 0x004ea340
// name: inferred - constructor of the script class "InputHandler", called by its create function
InputHandler::InputHandler(lua_State *L) : Window(WINDOW_INPUTHANDLER)
{
	m_unkEC |= 4;
	s_ownedByScripts = 0;
	Init(L);
	m_nextKey = 0;
}

// FUNCTION: FLATOUT 0x004ea3c0
// name: inferred - keeps the key and sends the script event "onKeyPressed" with its number
bool InputHandler::OnKeyPressed(int character, int key, int flags)
{
	KeyInput &input = m_keys[m_nextKey];
	input.m_character = character;
	input.m_key = key;
	input.m_flags = flags;
	Event *event = MakeEvent(EVENT_CALL_SCRIPT, "onKeyPressed", m_nextKey);
	WindowManager::Get()->PostEvent(event, this);
	if (++m_nextKey == MAX_QUEUED_KEYS)
		m_nextKey = 0;
	return true;
}

// FUNCTION: FLATOUT 0x004ea470
// name: inferred - the same for "onKeyReleased"
bool InputHandler::OnKeyReleased(int character, int key, int flags)
{
	KeyInput &input = m_keys[m_nextKey];
	input.m_character = character;
	input.m_key = key;
	input.m_flags = flags;
	Event *event = MakeEvent(EVENT_CALL_SCRIPT, "onKeyReleased", m_nextKey);
	WindowManager::Get()->PostEvent(event, this);
	if (++m_nextKey == MAX_QUEUED_KEYS)
		m_nextKey = 0;
	return true;
}

// FUNCTION: FLATOUT 0x004ea520
// name: inferred - the two key functions get the three values of the key, all others go to the base class
void InputHandler::CallScript(const char *function, int unk)
{
	String name = function;
	if (name == "onKeyPressed" || name == "onKeyReleased")
	{
		lua_State *L = g_windowManager->m_L;
		LuaStackGuard guard(L);
		PushBoundObject(L, this);
		int object = lua_gettop(L);
		lua_pushstring(L, function);
		lua_gettable(L, object);
		if (lua_type(L, lua_gettop(L)) == LUA_TFUNCTION)
		{
			const KeyInput &key = m_keys[unk];
			lua_pushvalue(L, object);
			lua_pushnumber(L, (lua_Number)key.m_character);
			lua_pushnumber(L, (lua_Number)key.m_key);
			lua_pushnumber(L, (lua_Number)key.m_flags);
			lua_call(L, 4, 0);
		}
	}
	else
		Window::CallScript(function, unk);
}

// FUNCTION: FLATOUT 0x004ea670
// name: script - registered in table 0x65d230
int InputHandler::IsControllerConnected(lua_State *L)
{
	LuaValue value(L, 2);
	lua_pushboolean(L, g_controllerManager->IsConnected(value.ToInt() - 1));
	return 1;
}

const luaL_reg g_inputHandlerFunctions[] =
{
	{ "IsControllerConnected", InputHandler::IsControllerConnected },
	{ NULL, NULL }
};
