// The script object that starts and stops network play, and the constants that scripts use for sessions.
// File name: inferred (0x490be0..0x491870 are neighbours).
#include "NetworkScript.h"
#include "GameSpy.h"
#include "SystemLink.h"
#include <new>

Network *g_networkScript;
const char *Network::s_className;

static Timer s_timer;	// 0x006c3db0, name: inferred - only used by Network::Update 0x491300
char g_networkMemory[sizeof(Network)];

const luaL_reg Network::s_functions[] =
{
	{ "StartSystemLink", StartSystemLink },
	{ "StopSystemLink", StopSystemLink },
	{ "CreateUpdateThread", CreateUpdateThread },
	{ "DeleteUpdateThread", DeleteUpdateThread },
	{ "CableDisconnected", CableDisconnected },
	{ "StartGameSpy", StartGameSpy },
	{ "StopGameSpy", StopSystemLink },
	{ NULL, NULL }
};

// FUNCTION: FLATOUT 0x00490be0
// name: inferred - fills the table "Voice"
static void SetVoiceConstants(const LuaValue &table)
{
	LuaValue values = CreateTable(table, "Voice");
	SetNumber(values.m_state, values.m_index, "Allow", 0);
	SetNumber(values.m_state, values.m_index, "Require", 1);
	SetNumber(values.m_state, values.m_index, "Disallow", 2);
}

// FUNCTION: FLATOUT 0x00490c80
// name: inferred - fills the table "CarUpgrades"
static void SetCarUpgradesConstants(const LuaValue &table)
{
	LuaValue values = CreateTable(table, "CarUpgrades");
	SetNumber(values.m_state, values.m_index, "None", 0);
	SetNumber(values.m_state, values.m_index, "Medium", 1);
	SetNumber(values.m_state, values.m_index, "All", 2);
}

// FUNCTION: FLATOUT 0x00490d20
// name: inferred - fills the table "RagdollRelease"
static void SetRagdollReleaseConstants(const LuaValue &table)
{
	LuaValue values = CreateTable(table, "RagdollRelease");
	SetNumber(values.m_state, values.m_index, "On", 0);
	SetNumber(values.m_state, values.m_index, "Off", 1);
}

// FUNCTION: FLATOUT 0x00490da0
// name: inferred - fills the table "DamageLevel"
static void SetDamageLevelConstants(const LuaValue &table)
{
	LuaValue values = CreateTable(table, "DamageLevel");
	SetNumber(values.m_state, values.m_index, "On", 0);
	SetNumber(values.m_state, values.m_index, "Off", 1);
}

// FUNCTION: FLATOUT 0x00490e20
// name: inferred - fills the table "ResetTimer"
static void SetResetTimerConstants(const LuaValue &table)
{
	LuaValue values = CreateTable(table, "ResetTimer");
	SetNumber(values.m_state, values.m_index, "Fast", 0);
	SetNumber(values.m_state, values.m_index, "Slow", 1);
	SetNumber(values.m_state, values.m_index, "NoReset", 2);
}

// FUNCTION: FLATOUT 0x00490ec0
// name: inferred - fills the table "SimulationLevel"
static void SetSimulationLevelConstants(const LuaValue &table)
{
	LuaValue values = CreateTable(table, "SimulationLevel");
	SetNumber(values.m_state, values.m_index, "Easy", 0);
	SetNumber(values.m_state, values.m_index, "Hard", 1);
}

// FUNCTION: FLATOUT 0x00490f40
// name: inferred - fills the table "CarClass"
static void SetCarClassConstants(const LuaValue &table)
{
	LuaValue values = CreateTable(table, "CarClass");
	SetNumber(values.m_state, values.m_index, "Any", 31);
	SetNumber(values.m_state, values.m_index, "ClassA", 30);
	SetNumber(values.m_state, values.m_index, "ClassB", 29);
	SetNumber(values.m_state, values.m_index, "ClassC", 28);
}

// FUNCTION: FLATOUT 0x00491000
// name: inferred - fills the global table "SessionInfo"
static void RegisterSessionConstants(const LuaState &lua)
{
	lua_State *L = lua.m_state;
	LuaStackGuard guard(L);
	LuaValue table = CreateGlobalTable(L, "SessionInfo");
	SetVoiceConstants(table);
	SetCarClassConstants(table);
	SetCarUpgradesConstants(table);
	SetRagdollReleaseConstants(table);
	SetDamageLevelConstants(table);
	SetResetTimerConstants(table);
	SetSimulationLevelConstants(table);
}

// FUNCTION: FLATOUT 0x00491110
// name: inferred - constructor
Network::Network()
{
	lua_State *L = g_scriptHost->m_lua->m_state;
	m_thread = NULL;
	m_stopEvent = NULL;
	m_updating = false;
	m_unk11 = true;
	RegisterObject(L, "Network");
	AddClassFunctions(L, s_className, s_functions);
}

// FUNCTION: FLATOUT 0x00491190
// name: inferred - destructor
Network::~Network()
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
	lua_State *L = g_scriptHost->m_lua->m_state;
	if (s_className)
	{
		UnregisterLuaClass(L, s_className);
		lua_pushstring(L, s_className);
		lua_pushnil(L);
		lua_rawset(L, LUA_GLOBALSINDEX);
		s_className = NULL;
	}
	delete g_sessionList;
	g_sessionList = NULL;
	delete g_session;
	g_session = NULL;
}

// FUNCTION: FLATOUT 0x00491240
// name: inferred - makes everything known to the scripts that they need before the object exists
void Network::Register()
{
	LuaState lua(g_scriptHost->m_lua->m_state);
	lua.SetFunction("StartNetwork", StartNetwork);
	lua.SetFunction("StopNetwork", StopNetwork);
	Session::Register();
	SessionList::Register();
	RegisterMetaTable<NetId>(lua, "NETIDMETA");
	RegisterMetaTable<NetworkId>(lua, "USERIDMETA");
	RegisterMetaTable<NetworkId>(lua, "SESSIDMETA");
	RegisterSessionConstants(lua);
}

// FUNCTION: FLATOUT 0x00491300
// name: inferred - at most every 20 milliseconds, called by the menu loop and by the thread
void Network::Update()
{
	if (m_updating)
		return;
	s_timer.Update();
	int time = s_timer.m_time;
	int elapsed = time - m_lastTime;
	if (elapsed >= 20)
	{
		m_lastTime = time;
		m_updating = true;
		if (g_network)
			g_network->Update(elapsed);
		Session *session = g_session;
		if (session)
		{
			session->Update();
			if (session->m_unk10)
				session->m_unk10->Update(elapsed);
		}
		if (g_sessionList)
			g_sessionList->Update();
		m_updating = false;
	}
}

// FUNCTION: FLATOUT 0x00491380
// name: inferred - only called by the script function StartSystemLink
void CreateSystemLinkSession()
{
	delete g_session;
	g_session = NULL;
	new (g_sessionMemory) SystemLinkSession;
	delete g_sessionList;
	g_sessionList = NULL;
	new (g_sessionListMemory) SystemLinkSessionList;
}

// FUNCTION: FLATOUT 0x004913f0
// name: string - "StartNetwork" 0x663398, registered in 0x491240
int Network::StartNetwork(lua_State *L)
{
	if (g_networkScript)
		g_networkScript->~Network();
	g_networkScript = new (g_networkMemory) Network;
	return 0;
}

// FUNCTION: FLATOUT 0x00491410
// name: script
int Network::StopNetwork(lua_State *L)
{
	if (g_networkScript)
		g_networkScript->~Network();
	g_networkScript = NULL;
	return 0;
}

// FUNCTION: FLATOUT 0x00491430
// name: script
int Network::StartSystemLink(lua_State *L)
{
	CreateSystemLinkSession();
	return 0;
}

// FUNCTION: FLATOUT 0x00491440
// name: inferred - only called by the script function StartGameSpy
void CreateGameSpySession()
{
	delete g_session;
	g_session = NULL;
	new (g_sessionMemory) GameSpySession;
	delete g_sessionList;
	g_sessionList = NULL;
	new (g_sessionListMemory) GameSpySessionList;
}

// FUNCTION: FLATOUT 0x004914b0
// name: script
int Network::StartGameSpy(lua_State *L)
{
	CreateGameSpySession();
	return 0;
}

// FUNCTION: FLATOUT 0x004914c0
// name: script
int Network::StopSystemLink(lua_State *L)
{
	delete g_sessionList;
	g_sessionList = NULL;
	delete g_session;
	g_session = NULL;
	return 0;
}

// FUNCTION: FLATOUT 0x004915c0
// name: inferred - passed to CreateThread in 0x491500
static DWORD WINAPI UpdateThread(void *parameter)
{
	Network *network = (Network *)parameter;
	g_networkClock.Update();
	int time = g_networkClock.GetTime();
	while (WaitForSingleObject(network->m_stopEvent, 20) != WAIT_OBJECT_0)
	{
		g_networkClock.Update();
		int elapsed = g_networkClock.GetTime() - time;
		time += elapsed;
		network->Update();
	}
	return 0;
}

// FUNCTION: FLATOUT 0x00491500
// name: script
int Network::CreateUpdateThread(lua_State *L)
{
	Network *network = g_networkScript;
	if (!network->m_thread)
	{
		network->m_stopEvent = CreateEvent(NULL, FALSE, FALSE, NULL);
		network->m_thread = CreateThread(NULL, 0, UpdateThread, network, 0, NULL);
		SetThreadPriority(network->m_thread, THREAD_PRIORITY_TIME_CRITICAL);
	}
	return 0;
}

// FUNCTION: FLATOUT 0x00491550
// name: script
int Network::DeleteUpdateThread(lua_State *L)
{
	Network *network = g_networkScript;
	if (network->m_thread)
	{
		SetEvent(network->m_stopEvent);
		WaitForSingleObject(network->m_thread, INFINITE);
		CloseHandle(network->m_thread);
		CloseHandle(network->m_stopEvent);
		network->m_stopEvent = NULL;
		network->m_thread = NULL;
	}
	return 0;
}

// FUNCTION: FLATOUT 0x004915a0
// name: script - the PC version always says no
int Network::CableDisconnected(lua_State *L)
{
	lua_pushboolean(L, false);
	return 1;
}

// FUNCTION: FLATOUT 0x00491750
// name: inferred - does the same as ScriptObject::RegisterObject
void Network::RegisterObject(lua_State *L, const char *name)
{
	s_className = name;
	if (!name)
	{
		lua_pushstring(L, "Class name not given!");
		lua_error(L);
	}
	lua_newtable(L);
	int functions = lua_gettop(L);
	luaL_newmetatable(L, name);
	int metatable = lua_gettop(L);
	lua_pushliteral(L, "__index");
	lua_pushvalue(L, functions);
	lua_settable(L, metatable);
	lua_pushliteral(L, "__newindex");
	lua_pushvalue(L, functions);
	lua_settable(L, metatable);
	lua_settop(L, -3);
	lua_pushstring(L, name);
	*(Network **)lua_newuserdata(L, sizeof(Network *)) = this;
	luaL_getmetatable(L, name);
	lua_setmetatable(L, -2);
	lua_settable(L, LUA_GLOBALSINDEX);
}
