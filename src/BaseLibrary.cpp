// Functions that the game adds to the Lua libraries or puts in their place.
// File name: inferred (0x4d59c0 registers 0x4d5f10, 0x4d5f40, 0x4d5f80 and 0x4d6010).
#include "LuaTable.h"
#include "LuaLibrary.h"
#include "Memory.h"
#include "Random.h"
#include <math.h>
#include <stdarg.h>
#include <stdlib.h>

// evidence: 0x489950 and 0x50dc20 read m_state again after it is stored, as only the files without /Oa do, so this constructor is not in the header
// FUNCTION: FLATOUT 0x004d5960
// name: inferred - makes a state of its own with all libraries
LuaState::LuaState(const char *name)
{
	m_name = name;
	m_state = lua_open();
	lua_atpanic(m_state, LuaPanic);
	lua_setgcthreshold(m_state, 100);
	OpenLibraries();
	m_unk8 = 1;
}

// FUNCTION: FLATOUT 0x004d59a0
// name: inferred - a state that belongs to somebody else is not closed, so nothing is left of it in the functions that expand it, such as 0x439620
LuaState::~LuaState()
{
	if (m_unk8 && m_state)
		lua_close(m_state);
}

// FUNCTION: FLATOUT 0x004d59c0
// name: inferred - opens the libraries of Lua and replaces some functions of the base library
void LuaState::OpenLibraries()
{
	luaopen_base(m_state);
	luaopen_table(m_state);
	luaopen_io(m_state);
	luaopen_string(m_state);
	luaopen_math(m_state);
	luaopen_debug(m_state);
	SetFunction("collectgarbage", collectgarbage);
	SetFunction("dofile", dofile);
	SetFunction("loadfile", loadfile);
	SetFunction("getplatform", getplatform);
}

// FUNCTION: FLATOUT 0x004d5ab0
// name: inferred - like lua_pushfstring
const char *LuaState::PushFormat(const char *format, ...)
{
	va_list arguments;
	va_start(arguments, format);
	const char *text = lua_pushvfstring(m_state, format, arguments);
	va_end(arguments);
	return text;
}

// FUNCTION: FLATOUT 0x004d5f10
// name: string - registered by 0x4d59c0 under "collectgarbage" 0x664ca4
int collectgarbage(lua_State *L)
{
	LuaState(L).CollectGarbage();
	return 0;
}

// FUNCTION: FLATOUT 0x004d5f40
// name: string - registered by 0x4d59c0 under "dofile" 0x664c9c
int dofile(lua_State *L)
{
	LuaState state(L);
	state.RunFile(lua_tostring(L, -1), 0);
	return 0;
}

// FUNCTION: FLATOUT 0x004d5f80
// name: string - registered by 0x4d59c0 under "loadfile" 0x664c90
int loadfile(lua_State *L)
{
	LuaState state(L);
	switch (state.LoadFile(lua_tostring(L, -1), 0))
	{
	case LUA_ERRFILE:
		state.PushFormat("error opening/reading file '%s'", lua_tostring(L, -2));
		return 2;
	case LUA_ERRMEM:
		lua_pushstring(L, "memory allocation error.");
		return 2;
	}
	return 1;
}

// FUNCTION: FLATOUT 0x004d6010
// name: string - registered by 0x4d59c0 under "getplatform" 0x664c84
int getplatform(lua_State *L)
{
	lua_pushliteral(L, "PC");
	return 1;
}

// FUNCTION: FLATOUT 0x004d7ca0
// name: inferred - given to lua_atpanic, "Fatal error" 0x664dd4
int LuaPanic(lua_State *L)
{
	lua_gettop(L);
	lua_Debug ar;
	if (lua_getstack(L, 1, &ar))
	{
		lua_getinfo(L, "Snl", &ar);
		if (ar.currentline > 0)
			lua_pushfstring(L, "%s:%d ", ar.short_src, ar.currentline);
	}
	else
		lua_pushliteral(L, "(unknown file)");
	lua_tostring(L, -1);
	lua_pop(L, 1);
	PushTraceback(L);
	lua_tostring(L, -1);
	FatalError("Fatal error");
	exit(0);
	return 0;
}
