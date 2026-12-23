// Access to the Lua state of the game scripts, for code that adds functions and constants to it.
// File name: inferred (0x411900 reads the state through the global 0x6c5224).
#ifndef SCRIPTHOST_H
#define SCRIPTHOST_H

#include "LuaObject.h"
#include "LuaTable.h"

// name: string - "host" is the name under which 0x4d6860 registers it in Lua, 0x4a7620 creates it
class ScriptHost : public ScriptObject<ScriptHost>
{
public:
	// name: inferred - constructor and destructor, expanded in 0x4a7620 and 0x4a7670
	ScriptHost()
	{
		m_unk1 = false;
		m_unk2 = false;
		m_lua = NULL;
	}
	~ScriptHost()
	{
		if (m_lua)
		{
			delete m_lua;
			m_lua = NULL;
		}
	}

	bool Init();						// 0x004d6860
	int RunFile(const char *name);		// 0x004d6ad0
	int RunBuffer(const char *text, int length, const char *name);	// 0x004d6b80
	int Call(const char *function);		// 0x004d6c40
	void RemoveThread(const char *name);	// 0x004d6d00
	void RunThreads();					// 0x004d6d60

	// name: inferred - inlined in 0x4d6ad0 and 0x4d6b80, m_unk2 tells whether it failed
	int LoadFile(const char *name)
	{
		m_unk2 = false;
		int result = m_lua->LoadFile(name, 0);
		if (result)
			m_unk2 = true;
		return result;
	}
	int LoadBuffer(const char *text, int length, const char *name)
	{
		m_unk2 = false;
		int result = m_lua->LoadBuffer(text, length, name);
		if (result)
			m_unk2 = true;
		return result;
	}

	static const char *s_className;		// 0x006c52b0

	char m_unk0;			// +0x00
	bool m_unk1;			// +0x01
	bool m_unk2;			// +0x02, set when a script could not be loaded
	LuaState *m_lua;		// +0x04
};

// name: inferred - functions that scripts call on "host"
int LogScript(lua_State *L);	// 0x00618e80
int CreateThread(lua_State *L);		// 0x004d6df0
int DestroyThread(lua_State *L);	// 0x004d6e90
int RunThreads(lua_State *L);		// 0x004d6ed0

// name: inferred - text of the script that Init runs, it defines the class "Queue" and others
extern const char g_hostScript[3468];	// 0x00659fe0
extern const luaL_reg g_hostFunctions[];	// 0x00659fb8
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
