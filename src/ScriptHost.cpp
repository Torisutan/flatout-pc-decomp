// The Lua state of the game scripts.
// File name: inferred (functions 0x4d6860..0x4d6ee0 in address order).
#include "ScriptHost.h"
#include "StateMachine.h"
#include "LuaObject.h"
#include "ScriptError.h"

const char *ScriptHost::s_className;

const luaL_reg g_hostFunctions[] =
{
	{ "LOG", LogScript },
	{ "CreateThread", CreateThread },
	{ "DestroyThread", DestroyThread },
	{ "RunThreads", RunThreads },
	{ NULL, NULL }
};

// FUNCTION: FLATOUT 0x004d6860
// name: inferred - makes a new Lua state with the object "host" and the classes of the scripts.
// The text of the script g_hostScript is not in this file.
bool ScriptHost::Init()
{
	if (m_lua)
	{
		m_lua->m_unk8 = 0;
		delete m_lua;
	}
	m_lua = new LuaState("unnamed");
	LuaStackGuard guard(*m_lua);
	RegisterObject(m_lua->m_state, "host");
	AddClassFunctions(m_lua->m_state, s_className, g_hostFunctions);

	lua_State *L = m_lua->m_state;
	SetBoolean(L, LUA_REGISTRYINDEX, "SCRIPTHOST", true);
	lua_newtable(L);
	int classBind = lua_gettop(L);
	lua_pushstring(L, "ClassBind");
	lua_pushvalue(L, classBind);
	lua_settable(L, LUA_REGISTRYINDEX);
	LuaValue weak = m_lua->NewTable();
	SetString(weak.m_state, weak.m_index, "__mode", "v");
	lua_pushvalue(L, weak.m_index);
	lua_setmetatable(L, classBind);
	lua_newtable(L);
	int classBindCpp = lua_gettop(L);
	lua_pushstring(L, "ClassBindCpp");
	lua_pushvalue(L, classBindCpp);
	lua_settable(L, LUA_REGISTRYINDEX);

	m_unk2 = false;
	Fsm::Register(m_lua->m_state);
	RunBuffer(g_hostScript, sizeof(g_hostScript) - 1, "ScriptHost");
	m_lua->CollectGarbage();
	lua_setgcthreshold(m_lua->m_state, 400);
	if (!m_unk2)
		m_unk1 = true;
	return m_unk1;
}

// FUNCTION: FLATOUT 0x004d6ad0
// name: inferred - loads a script file and runs it
int ScriptHost::RunFile(const char *name)
{
	int errorFunction = m_lua->PushErrorFunction();
	int result = LoadFile(name);
	if (!result)
	{
		result = m_lua->Call(0, 0, errorFunction);
		m_lua->CollectGarbage();
	}
	lua_pop(m_lua->m_state, 1);
	return result;
}

// FUNCTION: FLATOUT 0x004d6b80
// name: inferred - compiles a script from memory and runs it
int ScriptHost::RunBuffer(const char *text, int length, const char *name)
{
	m_unk2 = false;
	int errorFunction = m_lua->PushErrorFunction();
	int result = LoadBuffer(text, length, name);
	if (!result)
	{
		result = m_lua->Call(0, 0, errorFunction);
		m_lua->CollectGarbage();
	}
	else
		m_unk2 = true;
	lua_pop(m_lua->m_state, 1);
	return result;
}

// FUNCTION: FLATOUT 0x004d6c40
// name: inferred - calls a global function without arguments
int ScriptHost::Call(const char *function)
{
	LuaStackGuard guard(m_lua->m_state);
	int errorFunction = m_lua->PushErrorFunction();
	m_lua->GetGlobal(function);
	int result = m_lua->Call(0, 0, errorFunction);
	m_lua->CollectGarbage();
	return result;
}

// FUNCTION: FLATOUT 0x004d6d00
// name: inferred - takes a thread out of the table "_hostthreads"
void ScriptHost::RemoveThread(const char *name)
{
	lua_State *L = m_lua->m_state;
	LuaStackGuard guard(L);
	LuaValue threads = LuaValue(L, LUA_REGISTRYINDEX)["_hostthreads"];
	lua_pushstring(L, name);
	lua_pushnil(L);
	lua_settable(L, threads.m_index);
}

// FUNCTION: FLATOUT 0x004d6d60
// name: inferred - continues the threads in the table "_hostthreads" until one fails
void ScriptHost::RunThreads()
{
	lua_State *L = m_lua->m_state;
	LuaStackGuard guard(L);
	LuaValue threads = LuaValue(L, LUA_REGISTRYINDEX)["_hostthreads"];
	lua_pushnil(L);
	while (lua_next(L, threads.m_index))
	{
		if (lua_resume(L, 0))
		{
			lua_error(L);
			return;
		}
		lua_pop(L, 1);
	}
}

// FUNCTION: FLATOUT 0x004d6df0
// name: script
int CreateThread(lua_State *L)
{
	LuaStackGuard guard(L);
	const char *name = lua_tostring(L, 1);
	lua_State *thread = lua_newthread(L);
	LuaValue value(L);
	lua_xmove(L, thread, 2);
	lua_pushboolean(thread, true);
	lua_resume(thread, 1);
	LuaValue threads = LuaValue(L, LUA_REGISTRYINDEX)["_hostthreads"];
	lua_pushstring(L, name);
	lua_pushvalue(L, value.m_index);
	lua_settable(L, threads.m_index);
	return 0;
}

// FUNCTION: FLATOUT 0x004d6e90
// name: script
int DestroyThread(lua_State *L)
{
	LuaStackGuard guard(L);
	g_scriptHost->RemoveThread(lua_tostring(L, 1));
	return 0;
}

// FUNCTION: FLATOUT 0x004d6ed0
// name: script
int RunThreads(lua_State *L)
{
	g_scriptHost->RunThreads();
	return 0;
}

// FOLDED: FLATOUT 0x00618e80 ?LogScript@@YAHPAUlua_State@@@Z
// name: inferred - registered for the scripts as "LOG" with this address, does nothing
int LogScript(lua_State *L)
{
	return 0;
}
