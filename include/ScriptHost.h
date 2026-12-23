// Access to the Lua state of the game scripts, for code that adds functions and constants to it.
// File name: inferred (0x411900 reads the state through the global 0x6c5224).
#ifndef SCRIPTHOST_H
#define SCRIPTHOST_H

#include "LuaTable.h"

// name: string - "host" is the name under which 0x4d6860 registers it in Lua, 0x4a7620 creates it
class ScriptHost
{
public:
	char m_unk0;			// +0x00
	bool m_unk1;			// +0x01
	bool m_unk2;			// +0x02
	LuaState *m_lua;		// +0x04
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

inline void SetInteger(lua_State *L, int table, const char *name, int value)
{
	lua_pushstring(L, name);
	lua_pushnumber(L, (lua_Number)value);
	lua_settable(L, table);
}

inline void SetBoolean(lua_State *L, int table, const char *name, bool value)
{
	lua_pushstring(L, name);
	lua_pushboolean(L, value);
	lua_settable(L, table);
}

inline void SetString(lua_State *L, int table, const char *name, const char *value)
{
	lua_pushstring(L, name);
	lua_pushstring(L, value);
	lua_settable(L, table);
}

#endif
