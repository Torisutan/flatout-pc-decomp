// Script functions of the list of network games.
// File name: string - class name "SessionListClass" 0x659e18.
#include "LuaTable.h"
#include "ScriptHost.h"
#include "Session.h"
#include "StringStream.h"

SessionList *g_sessionList;

// name: inferred - see Session.h
const luaL_reg SessionList::s_functions[] =
{
	{ "GetNumSessions", GetNumSessions },
	{ "SetSessionNum", SetSessionNum },
	{ "Update", Update },
	{ "Refresh", Refresh },
	{ "IsRefreshCompleted", IsRefreshCompleted },
	{ "RefreshConnectionQuality", RefreshConnectionQuality },
	{ "IsRefreshConnectionQualityCompleted", IsRefreshConnectionQualityCompleted },
	{ "GetSessionName", GetSessionName },
	{ "GetTrackNum", GetTrackNum },
	{ "GetMaxPublicSlots", GetMaxPublicSlots },
	{ "GetMaxPrivateSlots", GetMaxPrivateSlots },
	{ "GetPublicFilledSlots", GetPublicFilledSlots },
	{ "GetPrivateFilledSlots", GetPrivateFilledSlots },
	{ "GetNetId", GetNetId },
	{ "GetSessionId", GetSessionId },
	{ "JoinSession", JoinSession },
	{ "SetParameter", SetParameter },
	{ "GetSessionInfo", GetSessionInfo },
	{ NULL, NULL }
};

const char SessionList::s_className[] = "SessionListClass";

void *g_sessionListMemory = malloc(0x18);	// 0x62f330, the size of a SystemLinkSessionList

// FUNCTION: FLATOUT 0x0049bc30
// name: inferred - constructor, makes the global object "SessionList" for scripts
SessionList::SessionList()
{
	m_sessionNum = 0;
	lua_State *L = g_scriptHost->m_lua->m_state;
	g_sessionList = this;
	*(SessionList **)lua_newuserdata(L, sizeof(SessionList *)) = this;
	luaL_getmetatable(L, s_className);
	lua_setmetatable(L, -2);
	int userdata = lua_gettop(L);
	lua_pushstring(L, "SessionList");
	lua_pushvalue(L, userdata);
	lua_settable(L, LUA_GLOBALSINDEX);
}

// FUNCTION: FLATOUT 0x0049bca0
// name: inferred - destructor. The function at this address is the one that deletes the object, it and 0x49c890 have the destructor expanded
SessionList::~SessionList()
{
	lua_State *L = g_scriptHost->m_lua->m_state;
	g_sessionList = NULL;
	lua_pushstring(L, "SessionList");
	lua_pushnil(L);
	lua_settable(L, LUA_GLOBALSINDEX);
}

// FUNCTION: FLATOUT 0x0049bcf0
// name: inferred - registers the class "SessionListClass"
void SessionList::Register()
{
	lua_State *L = g_scriptHost->m_lua->m_state;
	lua_newtable(L);
	int functions = lua_gettop(L);
	luaL_newmetatable(L, s_className);
	int metatable = lua_gettop(L);
	lua_pushliteral(L, "__index");
	lua_pushvalue(L, functions);
	lua_settable(L, metatable);
	lua_pushliteral(L, "__newindex");
	lua_pushvalue(L, functions);
	lua_settable(L, metatable);
	lua_settop(L, -3);
	AddClassFunctions(L, s_className, s_functions);
}

// FUNCTION: FLATOUT 0x0049bdb0
// name: script - registered in the table 0x659d80
int SessionList::GetNumSessions(lua_State *L)
{
	SessionList *list = GetObject<SessionList>(L, 1);
	LuaState lua(L);
	lua.PushNumber(list->GetNumSessions());
	return 1;
}

// FUNCTION: FLATOUT 0x0049be10
// name: script - registered in the table 0x659d80
int SessionList::SetSessionNum(lua_State *L)
{
	int number = LuaValue(L, 2).ToInt();
	SessionList *list = GetObject<SessionList>(L, 1);
	list->m_sessionNum = number - 1;
	return 0;
}

// FUNCTION: FLATOUT 0x0049be70
// name: script - registered in the table 0x659d80
int SessionList::Update(lua_State *L)
{
	SessionList *list = GetObject<SessionList>(L, 1);
	lua_pushboolean(L, list->Update());
	return 1;
}

// FUNCTION: FLATOUT 0x0049bec0
// name: script - registered in the table 0x659d80
int SessionList::Refresh(lua_State *L)
{
	SessionList *list = GetObject<SessionList>(L, 1);
	list->Refresh();
	return 0;
}

// FUNCTION: FLATOUT 0x0049bf00
// name: script - registered in the table 0x659d80
int SessionList::IsRefreshCompleted(lua_State *L)
{
	SessionList *list = GetObject<SessionList>(L, 1);
	lua_pushboolean(L, list->IsRefreshCompleted());
	return 1;
}

// FUNCTION: FLATOUT 0x0049bf50
// name: script - registered in the table 0x659d80
int SessionList::RefreshConnectionQuality(lua_State *L)
{
	SessionList *list = GetObject<SessionList>(L, 1);
	list->RefreshConnectionQuality();
	return 0;
}

// FUNCTION: FLATOUT 0x0049bf90
// name: script - registered in the table 0x659d80
int SessionList::IsRefreshConnectionQualityCompleted(lua_State *L)
{
	SessionList *list = GetObject<SessionList>(L, 1);
	lua_pushboolean(L, list->IsRefreshConnectionQualityCompleted());
	return 1;
}

// FUNCTION: FLATOUT 0x0049bfe0
// name: script - registered in the table 0x659d80
int SessionList::GetSessionName(lua_State *L)
{
	SessionList *list = GetObject<SessionList>(L, 1);
	lua_pushlstring(L, (const char *)list->GetSessionName().c_str(), (list->GetSessionName().length() + 1) * sizeof(wchar_t));
	return 1;
}

// FUNCTION: FLATOUT 0x0049c0b0
// name: script - registered in the table 0x659d80
int SessionList::GetTrackNum(lua_State *L)
{
	SessionList *list = GetObject<SessionList>(L, 1);
	LuaState lua(L);
	lua.PushNumber(list->GetTrackNum());
	return 1;
}

// FUNCTION: FLATOUT 0x0049c110
// name: script - registered in the table 0x659d80
int SessionList::GetMaxPublicSlots(lua_State *L)
{
	SessionList *list = GetObject<SessionList>(L, 1);
	LuaState lua(L);
	lua.PushNumber(list->GetMaxPublicSlots());
	return 1;
}

// FUNCTION: FLATOUT 0x0049c170
// name: script - registered in the table 0x659d80
int SessionList::GetMaxPrivateSlots(lua_State *L)
{
	SessionList *list = GetObject<SessionList>(L, 1);
	LuaState lua(L);
	lua.PushNumber(list->GetMaxPrivateSlots());
	return 1;
}

// FUNCTION: FLATOUT 0x0049c1d0
// name: script - registered in the table 0x659d80
int SessionList::GetPublicFilledSlots(lua_State *L)
{
	SessionList *list = GetObject<SessionList>(L, 1);
	LuaState lua(L);
	lua.PushNumber(list->GetPublicFilledSlots());
	return 1;
}

// FUNCTION: FLATOUT 0x0049c230
// name: script - registered in the table 0x659d80
int SessionList::GetPrivateFilledSlots(lua_State *L)
{
	SessionList *list = GetObject<SessionList>(L, 1);
	LuaState lua(L);
	lua.PushNumber(list->GetPrivateFilledSlots());
	return 1;
}

// FUNCTION: FLATOUT 0x0049c290
// name: script - registered in the table 0x659d80
int SessionList::GetNetId(lua_State *L)
{
	SessionList *list = GetObject<SessionList>(L, 1);
	LuaState lua(L);
	lua.PushNumber((int)&list->GetNetId());
	return 1;
}

// FUNCTION: FLATOUT 0x0049c2f0
// name: script - registered in the table 0x659d80
int SessionList::GetSessionId(lua_State *L)
{
	SessionList *list = GetObject<SessionList>(L, 1);
	LuaState lua(L);
	lua.PushNumber((int)&list->GetSessionId());
	return 1;
}

// FUNCTION: FLATOUT 0x0049c350
// name: script - registered in the table 0x659d80
int SessionList::JoinSession(lua_State *L)
{
	SessionList *list = GetObject<SessionList>(L, 1);
	Session *session = g_session;
	lua_pushboolean(L, session->JoinSession(list->GetNetId(), list->GetSessionId()));
	return 1;
}

// FUNCTION: FLATOUT 0x0049c3d0
// name: script - registered in the table 0x659d80
int SessionList::SetParameter(lua_State *L)
{
	SessionList *list = GetObject<SessionList>(L, 1);
	String name = lua_tostring(L, 2);
	String text = lua_tostring(L, 3);
	__int64 value;
	if (text.c_str()[0] == '-')
		value = FromString<__int64>(text);
	else
		value = FromString<unsigned __int64>(text);
	list->SetParameter(name, value);
	return 0;
}

// FUNCTION: FLATOUT 0x0049c5d0
// name: script - registered in the table 0x659d80
int SessionList::GetSessionInfo(lua_State *L)
{
	LuaState lua(L);
	SessionList *list = GetObject<SessionList>(L, 1);
	PushSessionInfo(lua, list->GetSessionInfo());
	return 1;
}
