// Script functions of a network game.
// File name: string - class name "SessionClass" 0x659d70.
#include "LuaTable.h"
#include "ScriptHost.h"
#include "Session.h"
#include "Game.h"

Session *g_session;

// name: inferred - see Session.h
const luaL_reg Session::s_functions[] =
{
	{ "Reset", Reset },
	{ "CreateSession", CreateSession },
	{ "DeleteSession", DeleteSession },
	{ "JoinSession", JoinSession },
	{ "Update", Update },
	{ "HostIsConnected", HostIsConnected },
	{ "StartRace", StartRace },
	{ "GetRaceStarted", GetRaceStarted },
	{ "BeginUpdateSessionInfo", GetSessionInfo },
	{ "EndUpdateSessionInfo", EndUpdateSessionInfo },
	{ "GetSessionInfo", GetSessionInfo },
	{ "GetPlayer", GetPlayer },
	{ "GetNumPlayers", GetNumPlayers },
	{ "GetLocalPlayer", GetLocalPlayer },
	{ "GetNumLocalPlayers", GetNumLocalPlayers },
	{ "AddLocalPlayer", AddLocalPlayer },
	{ "UseOldSessionId", UseOldSessionId },
	{ "GetProgress", GetProgress },
	{ "IsHost", IsHost },
	{ "IsLive", IsLive },
	{ "DeletePlayer", DeletePlayer },
	{ "RefreshPoints", RefreshPoints },
	{ "IsGameInvitesEnabled", IsGameInvitesEnabled },
	{ "JoinSessionFromCommandLine", JoinSessionFromCommandLine },
	{ NULL, NULL }
};

const char Session::s_className[] = "SessionClass";

void *g_sessionMemory = malloc(sizeof(Session));

// FUNCTION: FLATOUT 0x0048b910
// name: inferred - the script function of this name calls this virtual function
void Session::DeleteSession()
{
	m_isHost = false;
	m_unk9 = false;
	m_progress = SESSION_IDLE;
}

// FUNCTION: FLATOUT 0x00496820
// name: inferred - the opposite of PackSessionInfo 0x4969d0
SessionInfo UnpackSessionInfo(const PackedSessionInfo &packed)
{
	SessionInfo info;
	info.m_sessionId = packed.m_sessionId;
	info.m_netId = packed.m_netId;
	info.m_sessionName = packed.m_sessionName;
	info.m_stageNr = packed.m_stageNr;
	info.m_trackType = packed.m_trackType;
	info.m_oldSessionId = packed.m_oldSessionId;
	info.m_eventType = packed.m_eventType;
	info.m_subEventType = packed.m_subEventType;
	info.m_maxPublicSlots = packed.m_maxPublicSlots;
	info.m_filledPublicSlots = packed.m_filledPublicSlots;
	info.m_maxPrivateSlots = packed.m_maxPrivateSlots;
	info.m_filledPrivateSlots = packed.m_filledPrivateSlots;
	info.m_lapsOrTimeLimit = packed.m_lapsOrTimeLimit;
	info.m_allowGuests = packed.m_allowGuests;
	info.m_language = packed.m_language;
	info.m_voice = packed.m_voice;
	info.m_carClass = packed.m_carClass;
	info.m_carUpgrades = packed.m_carUpgrades;
	info.m_ratedGame = packed.m_ratedGame;
	info.m_ragdollRelease = packed.m_ragdollRelease;
	info.m_damageLevel = packed.m_damageLevel;
	info.m_resetTimer = packed.m_resetTimer;
	info.m_simulationLevel = packed.m_simulationLevel;
	info.m_minSkill = packed.m_minSkill;
	info.m_maxSkill = packed.m_maxSkill;
	info.m_averageSkill = packed.m_averageSkill;
	return info;
}

// FUNCTION: FLATOUT 0x004969d0
// name: inferred - makes the form that goes over the network
PackedSessionInfo PackSessionInfo(const SessionInfo &info)
{
	PackedSessionInfo packed;
	packed.m_sessionId = info.m_sessionId;
	packed.m_netId = info.m_netId;
	wcscpy(packed.m_sessionName, info.m_sessionName.c_str());
	packed.m_stageNr = info.m_stageNr;
	packed.m_trackType = info.m_trackType;
	packed.m_oldSessionId = info.m_oldSessionId;
	packed.m_eventType = info.m_eventType;
	packed.m_subEventType = info.m_subEventType;
	packed.m_maxPublicSlots = info.m_maxPublicSlots;
	packed.m_filledPublicSlots = info.m_filledPublicSlots;
	packed.m_maxPrivateSlots = info.m_maxPrivateSlots;
	packed.m_filledPrivateSlots = info.m_filledPrivateSlots;
	packed.m_lapsOrTimeLimit = info.m_lapsOrTimeLimit;
	packed.m_allowGuests = info.m_allowGuests;
	packed.m_language = info.m_language;
	packed.m_voice = info.m_voice;
	packed.m_carClass = info.m_carClass;
	packed.m_carUpgrades = info.m_carUpgrades;
	packed.m_ratedGame = info.m_ratedGame;
	packed.m_ragdollRelease = info.m_ragdollRelease;
	packed.m_damageLevel = info.m_damageLevel;
	packed.m_resetTimer = info.m_resetTimer;
	packed.m_simulationLevel = info.m_simulationLevel;
	packed.m_minSkill = info.m_minSkill;
	packed.m_maxSkill = info.m_maxSkill;
	packed.m_averageSkill = info.m_averageSkill;
	return packed;
}

// FUNCTION: FLATOUT 0x00496b60
// name: inferred - only called by the two script functions GetSessionInfo
void PushSessionInfo(const LuaState &lua, const SessionInfo &info)
{
	lua_newtable(lua.m_state);
	int index = lua_gettop(lua.m_state);
	LuaValue table(lua.m_state, index);
	SetObject(table, "SessionId", info.m_sessionId);
	SetObject(table, "NetId", info.m_netId);
	table.SetString("SessionName", info.m_sessionName);
	SetInteger(lua.m_state, index, "StageNr", info.m_stageNr);
	SetInteger(lua.m_state, index, "TrackType", info.m_trackType);
	SetString(lua.m_state, index, "OldSessionId", ToString(info.m_oldSessionId).c_str());
	SetInteger(lua.m_state, index, "EventType", info.m_eventType);
	SetInteger(lua.m_state, index, "SubEventType", info.m_subEventType);
	SetInteger(lua.m_state, index, "MaxPublicSlots", info.m_maxPublicSlots);
	SetInteger(lua.m_state, index, "FilledPublicSlots", info.m_filledPublicSlots);
	SetInteger(lua.m_state, index, "MaxPrivateSlots", info.m_maxPrivateSlots);
	SetInteger(lua.m_state, index, "FilledPrivateSlots", info.m_filledPrivateSlots);
	SetInteger(lua.m_state, index, "LapsOrTimeLimit", info.m_lapsOrTimeLimit);
	SetInteger(lua.m_state, index, "AllowGuests", info.m_allowGuests);
	SetInteger(lua.m_state, index, "Language", info.m_language);
	SetInteger(lua.m_state, index, "Voice", info.m_voice);
	SetInteger(lua.m_state, index, "CarClass", info.m_carClass);
	SetInteger(lua.m_state, index, "CarUpgrades", info.m_carUpgrades);
	SetInteger(lua.m_state, index, "RatedGame", info.m_ratedGame);
	SetInteger(lua.m_state, index, "RagdollRelease", info.m_ragdollRelease);
	SetInteger(lua.m_state, index, "DamageLevel", info.m_damageLevel);
	SetInteger(lua.m_state, index, "ResetTimer", info.m_resetTimer);
	SetInteger(lua.m_state, index, "SimulationLevel", info.m_simulationLevel);
	SetInteger(lua.m_state, index, "MinSkill", info.m_minSkill);
	SetInteger(lua.m_state, index, "MaxSkill", info.m_maxSkill);
	SetInteger(lua.m_state, index, "AverageSkill", (int)info.m_averageSkill);
}

// FUNCTION: FLATOUT 0x00497220
// name: inferred - only called by the script function EndUpdateSessionInfo
SessionInfo ReadSessionInfo(const LuaValue &table)
{
	SessionInfo info;
	info.m_sessionId = *(NetworkId *)table["SessionId"].ToUserData();
	info.m_netId = *(NetId *)table["NetId"].ToUserData();
	info.m_sessionName = (const wchar_t *)table.GetString("SessionName");
	info.m_stageNr = table.GetInt("StageNr");
	info.m_trackType = table.GetInt("TrackType");
	info.m_oldSessionId = table.GetInt("OldSessionId");
	info.m_eventType = table.GetInt("EventType");
	info.m_subEventType = table.GetInt("SubEventType");
	info.m_maxPublicSlots = table.GetInt("MaxPublicSlots");
	info.m_filledPublicSlots = table.GetInt("FilledPublicSlots");
	info.m_maxPrivateSlots = table.GetInt("MaxPrivateSlots");
	info.m_filledPrivateSlots = table.GetInt("FilledPrivateSlots");
	info.m_lapsOrTimeLimit = table.GetInt("LapsOrTimeLimit");
	info.m_allowGuests = table.GetInt("AllowGuests") != 0;
	info.m_language = table.GetInt("Language");
	info.m_voice = table.GetInt("Voice");
	info.m_carClass = table.GetInt("CarClass");
	info.m_carUpgrades = table.GetInt("CarUpgrades");
	info.m_ratedGame = table.GetInt("RatedGame") != 0;
	info.m_ragdollRelease = table.GetInt("RagdollRelease");
	info.m_damageLevel = table.GetInt("DamageLevel");
	info.m_resetTimer = table.GetInt("ResetTimer");
	info.m_simulationLevel = table.GetInt("SimulationLevel");
	info.m_minSkill = table.GetInt("MinSkill");
	info.m_maxSkill = table.GetInt("MaxSkill");
	info.m_averageSkill = table.GetInt("AverageSkill");
	return info;
}

// FUNCTION: FLATOUT 0x00497860
// name: inferred - registers the class "SessionClass"
void Session::Register()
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
	SessionPlayer::Register();
}

// FUNCTION: FLATOUT 0x00498020
// name: inferred - the script function of this name calls this virtual function
bool Session::CreateSession()
{
	for (unsigned int i = 0; i < m_localPlayers.GetCount(); i++)
	{
		m_players.Add(m_localPlayers[i]);
		m_localPlayers[i]->OnAdd();
	}

	SessionInfo info = m_info;
	info.m_stageNr = g_game->m_currentLevel;
	info.m_eventType = g_game->m_eventType;
	info.m_subEventType = g_game->m_subEventType;
	info.m_filledPublicSlots = m_localPlayers.GetCount();
	info.m_averageSkill = GetAveragePoints();
	SetSessionInfo(info);

	g_network->m_isHost = true;
	g_network->m_unk1C = 0;
	g_network->m_hostConnection = 0;
	g_network->m_unk18 = true;
	m_isHost = true;
	m_unk9 = true;
	m_progress = SESSION_SUCCESS;
	return true;
}

// FUNCTION: FLATOUT 0x00498210
// name: inferred - ends the race
void Session::Unk15()
{
	m_raceStarted = false;
	if (m_isHost)
	{
		if (!IsLive())
			g_network->m_unkF = true;
		g_network->Unk496630();
	}
}

// FUNCTION: FLATOUT 0x00498240
// name: inferred - the players that left during the race were kept for the results
void Session::DeleteLeftPlayers()
{
	for (unsigned int i = 0; i < m_leftPlayers.GetCount(); i++)
	{
		if (!m_leftPlayers[i]->m_local)
			delete m_leftPlayers[i];
	}
	m_leftPlayers.Clear();
}

// FUNCTION: FLATOUT 0x00498280
// name: inferred - stored in NetworkManager::m_getSessionInfo by 0x4974c0
SessionInfoMessage Session::GetInfoMessage(void *session)
{
	return ((Session *)session)->GetInfoMessage();
}

// FUNCTION: FLATOUT 0x004982b0
// name: script - registered in the table 0x659ca8
int Session::CreateSession(lua_State *L)
{
	Session *session = GetObject<Session>(L, 1);
	lua_pushboolean(L, session->CreateSession());
	return 1;
}

// FUNCTION: FLATOUT 0x00498300
// name: inferred - the host tells all others except "connection" that the player is gone
void Session::RemovePlayerAt(int index, int connection)
{
	NetworkId user = m_players[index]->m_userId;
	if (m_voiceManager)
		m_voiceManager->RemovePlayer(m_players[index]->m_voiceManagerPlayer);
	m_players[index]->Disconnect();
	if (m_raceStarted)
		m_leftPlayers.Add(m_players[index]);
	else if (!m_players[index]->m_local)
		delete m_players[index];
	m_players.Remove(&m_players[index]);

	if (m_isHost)
	{
		PlayerMessage message;
		message.m_userId = user;
		message.m_action = PLAYERMESSAGE_REMOVE;
		FixedArray<int, 8> excluded;
		if (connection != -1)
			excluded.Add(connection);
		{
			NetworkLock transport(g_network->m_transport);
			transport->SendToAll(excluded, &message, 1);
		}

		SessionInfo info = m_info;
		if (m_players[index]->m_privateSlot)
			info.m_filledPrivateSlots--;
		else
			info.m_filledPublicSlots--;
		info.m_averageSkill = GetAveragePoints();
		SetSessionInfo(info);
	}
}

// FUNCTION: FLATOUT 0x004984a0
// name: inferred - looks the player up in the list and deletes it by index
void Session::RemovePlayer(SessionPlayer *player)
{
	for (unsigned int i = 0; i < m_players.GetCount(); i++)
	{
		if (m_players[i] == player)
		{
			RemovePlayerAt(i, -1);
			break;
		}
	}
}

// FUNCTION: FLATOUT 0x004984e0
// name: inferred - players on this machine always count
int Session::GetNumConnectedPlayers() const
{
	int count = 0;
	for (unsigned int i = 0; i < m_players.GetCount(); i++)
	{
		if (m_players[i]->m_local || !m_players[i]->IsDisconnected())
			count++;
	}
	return count;
}

// FUNCTION: FLATOUT 0x00498850
// name: inferred - the script function EndUpdateSessionInfo 0x498c90 calls it. Tells all other machines
void Session::SetSessionInfo(const SessionInfo &info)
{
	m_info = info;
	SessionInfoMessage message = GetInfoMessage();
	NetworkLock transport(g_network->m_transport);
	transport->SendToAll(g_noConnections, &message, 1);
}

// FUNCTION: FLATOUT 0x004989d0
// name: inferred - goes to SessionInfo::m_averageSkill, players without points (-99999) do not count
__int64 Session::GetAveragePoints() const
{
	int count = 0;
	int sum = 0;
	for (unsigned int i = 0; i < m_players.GetCount(); i++)
	{
		if (m_players[i]->m_points != -99999)
		{
			sum += (int)m_players[i]->m_points;
			count++;
		}
	}
	if (count > 0)
		return sum / count;
	return 5000;
}

// FUNCTION: FLATOUT 0x00498a30
// name: script - registered in the table 0x659ca8
int Session::Reset(lua_State *L)
{
	Session *session = GetObject<Session>(L, 1);
	session->Reset();
	return 0;
}

// FUNCTION: FLATOUT 0x00498a70
// name: script - registered in the table 0x659ca8
int Session::DeleteSession(lua_State *L)
{
	Session *session = GetObject<Session>(L, 1);
	session->DeleteSession();
	return 0;
}

// FUNCTION: FLATOUT 0x00498ab0
// name: script - registered in the table 0x659ca8
int Session::JoinSession(lua_State *L)
{
	Session *session = GetObject<Session>(L, 1);
	NetId netId = *(NetId *)LuaValue(L, 2).ToInt();
	NetworkId sessionId = *(NetworkId *)LuaValue(L, 3).ToInt();
	session->JoinSession(netId, sessionId);
	return 0;
}

// FUNCTION: FLATOUT 0x00498b50
// name: script - registered in the table 0x659ca8
int Session::Update(lua_State *L)
{
	Session *session = GetObject<Session>(L, 1);
	lua_pushboolean(L, session->Update());
	return 1;
}

// FUNCTION: FLATOUT 0x00498ba0
// name: script - registered in the table 0x659ca8
int Session::HostIsConnected(lua_State *L)
{
	Session *session = GetObject<Session>(L, 1);
	lua_pushboolean(L, session->HostIsConnected());
	return 1;
}

// FUNCTION: FLATOUT 0x00498c00
// name: script - registered in the table 0x659ca8
int Session::StartRace(lua_State *L)
{
	Session *session = GetObject<Session>(L, 1);
	session->StartRace();
	return 0;
}

// FUNCTION: FLATOUT 0x00498c40
// name: script - registered in the table 0x659ca8
int Session::GetRaceStarted(lua_State *L)
{
	Session *session = GetObject<Session>(L, 1);
	lua_pushboolean(L, session->m_raceStarted);
	return 1;
}

// FUNCTION: FLATOUT 0x00498c90
// name: script - registered in the table 0x659ca8
int Session::EndUpdateSessionInfo(lua_State *L)
{
	Session *session = GetObject<Session>(L, 1);
	session->SetSessionInfo(ReadSessionInfo(LuaValue(L, 2)));
	return 0;
}

// FUNCTION: FLATOUT 0x00498d20
// name: script - registered in the table 0x659ca8
int Session::GetSessionInfo(lua_State *L)
{
	LuaState lua(L);
	Session *session = GetObject<Session>(L, 1);
	PushSessionInfo(lua, session->GetSessionInfo());
	return 1;
}

// FUNCTION: FLATOUT 0x00498dc0
// name: script - registered in the table 0x659ca8
int Session::GetNumPlayers(lua_State *L)
{
	Session *session = GetObject<Session>(L, 1);
	LuaState lua(L);
	lua.PushNumber((int)session->m_players.GetCount());
	return 1;
}

// FUNCTION: FLATOUT 0x00498e20
// name: script - registered in the table 0x659ca8
int Session::GetPlayer(lua_State *L)
{
	Session *session = GetObject<Session>(L, 1);
	int index = LuaValue(L, 2).ToInt() - 1;
	PushObject(L, session->m_players[index]);
	return 1;
}

// FUNCTION: FLATOUT 0x00498ea0
// name: script - registered in the table 0x659ca8
int Session::GetLocalPlayer(lua_State *L)
{
	Session *session = GetObject<Session>(L, 1);
	int index = LuaValue(L, 2).ToInt() - 1;
	PushObject(L, session->m_localPlayers[index]);
	return 1;
}

// FUNCTION: FLATOUT 0x00498f20
// name: script - registered in the table 0x659ca8
int Session::AddLocalPlayer(lua_State *L)
{
	Session *session = GetObject<Session>(L, 1);
	int controller = LuaValue(L, 3).ToInt() - 1;
	SessionPlayer *player;
	if (lua_type(L, 2) == LUA_TNIL)
	{
		player = session->AddPlayer(NULL, true, controller);
	}
	else
	{
		NetworkId user = *(NetworkId *)lua_touserdata(L, 2);
		player = session->AddPlayer(&user, true, controller);
	}
	session->m_localPlayers.Add(player);
	return 0;
}

// FUNCTION: FLATOUT 0x00498fd0
// name: script - registered in the table 0x659ca8
int Session::GetNumLocalPlayers(lua_State *L)
{
	Session *session = GetObject<Session>(L, 1);
	LuaState lua(L);
	lua.PushNumber((int)session->m_localPlayers.GetCount());
	return 1;
}

// FUNCTION: FLATOUT 0x00499030
// name: script - registered in the table 0x659ca8
int Session::UseOldSessionId(lua_State *L)
{
	Session *session = GetObject<Session>(L, 1);
	session->m_useNewSessionId = !LuaValue(L, 2).ToBool();
	return 0;
}

// FUNCTION: FLATOUT 0x00499090
// name: script - registered in the table 0x659ca8
int Session::GetProgress(lua_State *L)
{
	Session *session = GetObject<Session>(L, 1);
	switch (session->GetProgress())
	{
	case SESSION_IDLE:
		lua_pushstring(L, "IDLE");
		break;
	case SESSION_CREATING:
		lua_pushstring(L, "CREATING");
		break;
	case SESSION_JOINING:
		lua_pushstring(L, "JOINING");
		break;
	case SESSION_FAILED:
		lua_pushstring(L, "FAILED");
		break;
	case SESSION_SUCCESS:
		lua_pushstring(L, "SUCCESS");
		break;
	case SESSION_STARTING:
		lua_pushstring(L, "STARTING");
		break;
	}
	return 1;
}

// FUNCTION: FLATOUT 0x00499180
// name: script - registered in the table 0x659ca8
int Session::IsHost(lua_State *L)
{
	Session *session = GetObject<Session>(L, 1);
	lua_pushboolean(L, session->m_isHost);
	return 1;
}

// FUNCTION: FLATOUT 0x004991d0
// name: script - registered in the table 0x659ca8
int Session::IsLive(lua_State *L)
{
	Session *session = GetObject<Session>(L, 1);
	lua_pushboolean(L, session->IsLive());
	return 1;
}

// FUNCTION: FLATOUT 0x00499220
// name: script - registered in the table 0x659ca8
int Session::DeletePlayer(lua_State *L)
{
	Session *session = GetObject<Session>(L, 1);
	if (lua_isuserdata(L, 2))
		session->RemovePlayer(GetObject<SessionPlayer>(L, 2));
	else
		session->RemovePlayerAt(LuaValue(L, 2).ToInt() - 1, -1);
	return 0;
}

// FUNCTION: FLATOUT 0x004992d0
// name: script - registered in the table 0x659ca8
int Session::RefreshPoints(lua_State *L)
{
	Session *session = GetObject<Session>(L, 1);
	session->RefreshPoints();
	return 0;
}

// FUNCTION: FLATOUT 0x00499310
// name: script - registered in the table 0x659ca8
int Session::IsGameInvitesEnabled(lua_State *L)
{
	Session *session = GetObject<Session>(L, 1);
	bool enabled = session->IsLive();
	if (enabled)
	{
		if (session->m_isHost && session->HasFreePrivateSlots())
			enabled = true;
		else
			enabled = session->HasFreePublicSlots();
	}
	lua_pushboolean(L, enabled);
	return 1;
}

// FUNCTION: FLATOUT 0x00499fd0
// name: inferred - index of the player with this id, -1 if there is none
int Session::FindPlayer(const NetworkId &user) const
{
	for (unsigned int i = 0; i < m_players.GetCount(); i++)
	{
		if (m_players[i]->GetUserId() == user)
			return i;
	}
	return -1;
}

// FUNCTION: FLATOUT 0x0049a020
// name: inferred - as FindPlayer, among the players on this machine
int Session::FindLocalPlayer(const NetworkId &user) const
{
	for (unsigned int i = 0; i < m_localPlayers.GetCount(); i++)
	{
		if (m_localPlayers[i]->GetUserId() == user)
			return i;
	}
	return -1;
}

// FUNCTION: FLATOUT 0x0049a070
// name: inferred - whether the player with this id is on this machine
bool Session::IsLocalPlayer(const NetworkId &user) const
{
	for (unsigned int i = 0; i < m_localPlayers.GetCount(); i++)
	{
		if (m_localPlayers[i]->GetUserId() == user)
			return true;
	}
	return false;
}

// FUNCTION: FLATOUT 0x0049a1a0
// name: inferred - the message that describes the session
SessionInfoMessage Session::GetInfoMessage() const
{
	SessionInfoMessage message;
	message.m_info = PackSessionInfo(m_info);
	return message;
}

// FUNCTION: FLATOUT 0x0049a200
// name: script - registered in the table 0x659ca8
int Session::JoinSessionFromCommandLine(lua_State *L)
{
	Session *session = GetObject<Session>(L, 1);
	session->JoinSessionFromCommandLine();
	return 0;
}

