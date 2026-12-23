// Access to the Lua state of the game scripts, for code that adds functions and constants to it.
// File name: inferred (0x411900 reads the state through the global 0x6c5224).
#ifndef SCRIPTHOST_H
#define SCRIPTHOST_H

#include "LuaScript.h"

// name: inferred - holds the Lua state of the scripts behind the pointer at +0x04
// Incomplete: 0x411900 reads only these two members.
struct ScriptState
{
	int m_unk0;			// +0x00
	lua_State *m_L;		// +0x04
};

struct ScriptHost
{
	int m_unk0;				// +0x00
	ScriptState *m_state;	// +0x04
};

extern ScriptHost *g_scriptHost;	// 0x006c5224

// name: inferred - store one entry of a script table, inlined seven times in 0x411900
inline void SetFunction(lua_State *L, int table, const char *name, lua_CFunction function)
{
	lua_pushstring(L, name);
	lua_pushcfunction(L, function);
	lua_settable(L, table);
}

inline void SetNumber(lua_State *L, int table, const char *name, lua_Number value)
{
	lua_pushstring(L, name);
	lua_pushnumber(L, value);
	lua_settable(L, table);
}

#endif
