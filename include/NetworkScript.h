// The script object that starts and stops network play.
// File name: inferred ("Network" 0x65f1c8 is the name of the object for scripts).
#ifndef NETWORKSCRIPT_H
#define NETWORKSCRIPT_H

#include "Session.h"

// name: string - "Network" 0x65f1c8, passed to RegisterObject in 0x491110
class Network
{
public:
	static const char *s_className;			// 0x006c5274
	static Timer s_timer;					// 0x006c3db0, name: inferred - only used by Update
	static const luaL_reg s_functions[];	// 0x00659c68, name: inferred - passed to luaL_openlib in 0x491110
	static void Register();	// 0x00491240

	void RegisterObject(lua_State *L, const char *name);	// 0x00491750
	Network();		// 0x00491110
	~Network();		// 0x00491190
	// The parameter is inferred, the function never reads it: 0x4915c0 works out the elapsed time in front of the call, which
	// only an argument needs. The other callers 0x452470, 0x457a10 and 0x462930 show nothing but the object.
	void Update(int time);	// 0x00491300
	static DWORD WINAPI UpdateThread(void *parameter);	// 0x004915c0
	// name: inferred - expanded in 0x491500 and 0x462150
	void StartUpdateThread()
	{
		if (!m_thread)
		{
			m_stopEvent = CreateEvent(NULL, FALSE, FALSE, NULL);
			m_thread = CreateThread(NULL, 0, UpdateThread, this, 0, &m_threadId);
			SetThreadPriority(m_thread, THREAD_PRIORITY_TIME_CRITICAL);
		}
	}

	// name: inferred - expanded in 0x451ba0, and 0x491550 is the same for scripts
	void StopUpdateThread()
	{
		if (m_thread)
		{
			SetEvent(m_stopEvent);
			WaitForSingleObject(m_thread, INFINITE);
			CloseHandle(m_thread);
			CloseHandle(m_stopEvent);
			m_thread = NULL;
			m_stopEvent = NULL;
		}
	}

	// name: script - functions for scripts
	static int StartNetwork(lua_State *L);	// 0x004913f0
	static int StopNetwork(lua_State *L);	// 0x00491410
	static int StartSystemLink(lua_State *L);	// 0x00491430
	static int StartGameSpy(lua_State *L);	// 0x004914b0
	static int StopSystemLink(lua_State *L);	// 0x004914c0
	static int CreateUpdateThread(lua_State *L);	// 0x00491500
	static int DeleteUpdateThread(lua_State *L);	// 0x00491550
	static int CableDisconnected(lua_State *L);	// 0x004915a0

	DWORD m_threadId;		// +0x00, name: inferred - last argument of CreateThread in 0x491500
	HANDLE m_thread;		// +0x04, name: inferred - the result of CreateThread in 0x491500
	HANDLE m_stopEvent;		// +0x08, name: inferred - ends the thread
	int m_lastTime;			// +0x0C
	bool m_updating;		// +0x10, name: inferred - 0x491300 sets it while it works and leaves if it is set
	bool m_unk11;			// +0x11
};

extern Network *g_networkScript;	// 0x006c0028
extern char g_networkMemory[];		// 0x006b3210, name: inferred - StartNetwork 0x4913f0 creates the object there

void CreateSystemLinkSession();	// 0x00491380
void CreateGameSpySession();	// 0x00491440

// name: inferred - a new global table, inlined in 0x491000, 0x491670 and 0x4916e0
inline LuaValue CreateGlobalTable(lua_State *L, const char *name)
{
	lua_newtable(L);
	int index = lua_gettop(L);
	lua_pushstring(L, name);
	lua_pushvalue(L, index);
	lua_settable(L, LUA_GLOBALSINDEX);
	return LuaValue(L, index);
}

// name: inferred - a new table as field of another one, inlined at the start of 0x490be0..0x490f40
inline LuaValue CreateTable(const LuaValue &table, const char *name)
{
	lua_newtable(table.m_state);
	int index = lua_gettop(table.m_state);
	lua_pushstring(table.m_state, name);
	lua_pushvalue(table.m_state, index);
	lua_settable(table.m_state, table.m_index);
	return LuaValue(table.m_state, index);
}

// name: inferred - the "__eq" functions
// INSTANCE: FLATOUT 0x00491810 ??$IsEqual@UNetId@@@@YAHPAUlua_State@@@Z
// INSTANCE: FLATOUT 0x00491870 ??$IsEqual@VNetworkId@@@@YAHPAUlua_State@@@Z
template <class T> int IsEqual(lua_State *L)
{
	T first = *(T *)LuaValue(L, 1).ToUserData();
	T second = *(T *)LuaValue(L, 2).ToUserData();
	lua_pushboolean(L, first == second);
	return 1;
}

// name: inferred - makes the global table that SetMetaTable looks for
// INSTANCE: FLATOUT 0x00491670 ??$RegisterMetaTable@UNetId@@@@YAXABVLuaState@@PBD@Z
// INSTANCE: FLATOUT 0x004916e0 ??$RegisterMetaTable@VNetworkId@@@@YAXABVLuaState@@PBD@Z
// INSTANCE: FLATOUT 0x00695f0c ?s_name@?$MetaTable@UNetId@@@@2V?$basic_string@DU?$char_traits@D@std@@V?$HeapAllocator@D@@@std@@A
// INSTANCE: FLATOUT 0x00695f28 ?s_name@?$MetaTable@VNetworkId@@@@2V?$basic_string@DU?$char_traits@D@std@@V?$HeapAllocator@D@@@std@@A
template <class T> void RegisterMetaTable(const LuaState &lua, const char *name)
{
	MetaTable<T>::s_name = name;
	lua_State *L = lua.m_state;
	LuaValue table = CreateGlobalTable(L, name);
	SetFunction(L, table.m_index, "__eq", IsEqual<T>);
}

#endif
