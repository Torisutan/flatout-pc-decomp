// Script functions of the players in a network game.
// File name: string - class name "SessionPlayer" 0x659ec8.
#include "Game.h"
#include "LuaTable.h"
#include "Random.h"
#include "ScriptHost.h"
#include "Session.h"
#include "StringStream.h"

// name: inferred - see Session.h
const luaL_reg SessionPlayer::s_functions[] =
{
	{ "GetUserId", GetUserId },
	{ "SetUserId", SetUserId },
	{ "GenerateUserId", GenerateUserId },
	{ "GetName", GetName },
	{ "SetName", SetName },
	{ "GetCarNum", GetCarNum },
	{ "SetCarNum", SetCarNum },
	{ "SetCarSkin", SetCarSkin },
	{ "GetCarSkin", GetCarSkin },
	{ "GetReady", GetReady },
	{ "SetReady", SetReady },
	{ "GetLocal", GetLocal },
	{ "SetAutoTransmission", SetAutoTransmission },
	{ "GetPrivateSlot", GetPrivateSlot },
	{ "GetVoiceManagerPlayer", GetVoiceManagerPlayer },
	{ "Disconnect", Disconnect },
	{ "GetPoints", GetPoints },
	{ "SetController", SetController },
	{ NULL, NULL }
};

const char SessionPlayer::s_className[] = "SessionPlayer";

MemoryPool g_sessionPlayerPool(sizeof(SessionPlayer), 12, POOL_FATAL, true);

// FUNCTION: FLATOUT 0x0049cc50
// name: inferred - constructor
SessionPlayer::SessionPlayer(const NetworkId *user, bool local, int controller, bool unk3D)
	: m_connection(0), m_disconnected(false), m_name(L"")
{
	m_carNum = 255;
	m_carSkin = 0;
	m_unk38 = 0;
	m_local = local;
	m_unk3D = unk3D;
	m_ready = false;
	m_privateSlot = false;
	m_unk40 = false;
	m_controller = controller;
	m_points = -99999;
	m_unk50 = false;
	m_autoTransmission = true;
	m_unk52 = false;
	m_voiceManagerPlayer = NULL;
	if (user)
		m_userId = *user;
	if (m_local)
	{
		m_unk40 = true;
		m_unk38 = g_game->m_profile.m_data.m_characterType;
	}
}

// FUNCTION: FLATOUT 0x0049cd80
// name: inferred - registers the class "SessionPlayer"
void SessionPlayer::Register()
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

// FUNCTION: FLATOUT 0x0049ce40
// name: inferred - "Disconnect" 0x49d680 only calls it
void SessionPlayer::Disconnect()
{
	m_disconnected = true;
	if (m_local)
	{
		g_network->Disconnect();
	}
	else
	{
		NetworkLock transport(g_network->m_transport);
		transport->Disconnect(m_connection);
	}
}

// FUNCTION: FLATOUT 0x0049cea0
// name: inferred - whether the connection of the player is gone or marked by Disconnect 0x4a1b40
bool SessionPlayer::IsDisconnected() const
{
	if (m_local)
		return false;
	return !g_network->IsConnected(m_connection);
}

// FUNCTION: FLATOUT 0x0049cf00
// name: inferred - the opposite of ReadMessage 0x49cfc0
PlayerMessage SessionPlayer::GetPlayerMessage(int action) const
{
	PlayerMessage message;
	message.m_connection = m_connection;
	message.m_userId = m_userId.m_id;
	message.m_action = action;
	wcscpy(message.m_name, m_name.c_str());
	message.m_carNum = m_carNum;
	message.m_carSkin = m_carSkin;
	message.m_unk38 = m_unk38;
	message.m_unk3D = m_unk3D;
	message.m_ready = m_ready;
	message.m_unk40 = m_unk40;
	message.m_points = m_points;
	return message;
}

// FUNCTION: FLATOUT 0x0049cfc0
// name: inferred - takes the data of the player out of a message
void SessionPlayer::ReadMessage(const PlayerMessage &message)
{
	m_connection = message.m_connection;
	if (m_voiceManagerPlayer)
		m_voiceManagerPlayer->m_connection = message.m_connection;
	m_userId = NetworkId(message.m_userId);
	m_name = message.m_name;
	m_carNum = message.m_carNum;
	m_carSkin = message.m_carSkin;
	m_unk38 = message.m_unk38;
	m_unk3D = message.m_unk3D;
	m_ready = message.m_ready;
	m_unk40 = message.m_unk40;
	m_points = message.m_points;
}

// FUNCTION: FLATOUT 0x0049d040
// name: inferred - only called by the script function of this name
void SessionPlayer::SetRandomUserId()
{
	m_userId = NetworkId(GetRandom());
}

// FUNCTION: FLATOUT 0x0049d090
// name: string - "GetUserId" 0x663dc0, first entry of the table 0x659e30
int SessionPlayer::GetUserId(lua_State *L)
{
	SessionPlayer *player = GetObject<SessionPlayer>(L, 1);
	PushValue(L, player->m_userId);
	int index = lua_gettop(L);
	LuaStackGuard guard(L);
	SetMetaTable(L, L, index, MetaTable<NetworkId>::s_name);
	return 1;
}

// FUNCTION: FLATOUT 0x0049d140
// name: script - registered in the table 0x659e38
int SessionPlayer::SetUserId(lua_State *L)
{
	SessionPlayer *player = GetObject<SessionPlayer>(L, 1);
	player->m_userId = *(NetworkId *)lua_touserdata(L, 2);
	player->m_changed = true;
	return 0;
}

// FUNCTION: FLATOUT 0x0049d190
// name: script - registered in the table 0x659e38
int SessionPlayer::GenerateUserId(lua_State *L)
{
	SessionPlayer *player = GetObject<SessionPlayer>(L, 1);
	player->SetRandomUserId();
	return 0;
}

// FUNCTION: FLATOUT 0x0049d1d0
// name: script - registered in the table 0x659e38
int SessionPlayer::GetName(lua_State *L)
{
	SessionPlayer *player = GetObject<SessionPlayer>(L, 1);
	PushWideString(L, player->m_name);
	return 1;
}

// FUNCTION: FLATOUT 0x0049d230
// name: script - registered in the table 0x659e38
int SessionPlayer::SetName(lua_State *L)
{
	SessionPlayer *player = GetObject<SessionPlayer>(L, 1);
	player->SetName((const wchar_t *)lua_tostring(L, 2));
	return 0;
}

// FUNCTION: FLATOUT 0x0049d2e0
// name: script - registered in the table 0x659e38
int SessionPlayer::GetCarNum(lua_State *L)
{
	SessionPlayer *player = GetObject<SessionPlayer>(L, 1);
	LuaState lua(L);
	lua.PushNumber(player->m_carNum);
	return 1;
}

// FUNCTION: FLATOUT 0x0049d330
// name: script - registered in the table 0x659e38
int SessionPlayer::SetCarNum(lua_State *L)
{
	SessionPlayer *player = GetObject<SessionPlayer>(L, 1);
	player->m_carNum = LuaValue(L, 2).ToInt();
	player->m_changed = true;
	return 0;
}

// FUNCTION: FLATOUT 0x0049d390
// name: script - registered in the table 0x659e38
int SessionPlayer::GetCarSkin(lua_State *L)
{
	SessionPlayer *player = GetObject<SessionPlayer>(L, 1);
	LuaState lua(L);
	lua.PushNumber(player->m_carSkin);
	return 1;
}

// FUNCTION: FLATOUT 0x0049d3e0
// name: script - registered in the table 0x659e38
int SessionPlayer::SetCarSkin(lua_State *L)
{
	SessionPlayer *player = GetObject<SessionPlayer>(L, 1);
	player->m_carSkin = LuaValue(L, 2).ToInt();
	player->m_changed = true;
	return 0;
}

// FUNCTION: FLATOUT 0x0049d440
// name: script - registered in the table 0x659e38
int SessionPlayer::GetReady(lua_State *L)
{
	SessionPlayer *player = GetObject<SessionPlayer>(L, 1);
	lua_pushboolean(L, player->m_ready);
	return 1;
}

// FUNCTION: FLATOUT 0x0049d490
// name: script - registered in the table 0x659e30
int SessionPlayer::SetReady(lua_State *L)
{
	LuaState lua(L);
	SessionPlayer *player = GetObject<SessionPlayer>(lua.m_state, 1);
	bool ready = LuaValue(lua.m_state, 2).ToBool() != 0;
	if (!g_session->m_isHost)
	{
		// the host decides, a client only sends the wish to it
		PlayerReadyMessage message(player->m_userId, ready);
		int connection = g_network->m_hostConnection;
		NetworkLock transport(g_network->m_transport);
		transport->Send(connection, &message, 1);
	}
	else
		player->ChangeReady(ready);
	return 0;
}

// FUNCTION: FLATOUT 0x0049d560
// name: script - registered in the table 0x659e38
int SessionPlayer::GetLocal(lua_State *L)
{
	SessionPlayer *player = GetObject<SessionPlayer>(L, 1);
	lua_pushboolean(L, player->m_local);
	return 1;
}

// FUNCTION: FLATOUT 0x0049d5b0
// name: script - registered in the table 0x659e38
int SessionPlayer::GetPrivateSlot(lua_State *L)
{
	SessionPlayer *player = GetObject<SessionPlayer>(L, 1);
	lua_pushboolean(L, player->m_privateSlot);
	return 1;
}

// FUNCTION: FLATOUT 0x0049d600
// name: script - registered in the table 0x659e38
int SessionPlayer::GetVoiceManagerPlayer(lua_State *L)
{
	SessionPlayer *player = GetObject<SessionPlayer>(L, 1);
	if (player->m_voiceManagerPlayer)
		PushObject(L, player->m_voiceManagerPlayer);
	else
		lua_pushnil(L);
	return 1;
}

// FUNCTION: FLATOUT 0x0049d680
// name: script - registered in the table 0x659e30
int SessionPlayer::Disconnect(lua_State *L)
{
	SessionPlayer *player = GetObject<SessionPlayer>(L, 1);
	player->Disconnect();
	return 0;
}

// FUNCTION: FLATOUT 0x0049d6c0
// name: script - registered in the table 0x659e30
int SessionPlayer::GetPoints(lua_State *L)
{
	SessionPlayer *player = GetObject<SessionPlayer>(L, 1);
	WideString points = ToWideString(player->m_points);
	lua_pushlstring(L, (const char *)points.c_str(), (wcslen(points.c_str()) + 1) * sizeof(wchar_t));
	return 1;
}

// FUNCTION: FLATOUT 0x0049d7d0
// name: script - registered in the table 0x659e38
int SessionPlayer::SetAutoTransmission(lua_State *L)
{
	LuaState lua(L);
	SessionPlayer *player = GetObject<SessionPlayer>(lua.m_state, 1);
	player->m_autoTransmission = LuaValue(lua.m_state, 2).ToBool() != 0;
	return 0;
}

// FUNCTION: FLATOUT 0x0049d830
// name: script - registered in the table 0x659e38
int SessionPlayer::SetController(lua_State *L)
{
	LuaState lua(L);
	SessionPlayer *player = GetObject<SessionPlayer>(lua.m_state, 1);
	int controller = LuaValue(lua.m_state, 2).ToInt() - 1;
	player->m_controller = controller;
	return 0;
}

