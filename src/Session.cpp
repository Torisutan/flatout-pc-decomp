// Script functions of a network game.
// File name: string - class name "SessionClass" 0x659d70.
#include "LuaTable.h"
#include "ScriptHost.h"
#include "Session.h"
#include "Settings.h"
#include "StringStream.h"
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
	info.m_sessionId = NetworkId(packed.m_sessionId);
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
	packed.m_sessionId = info.m_sessionId.m_id;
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
	LuaValue table(lua.m_state, lua_gettop(lua.m_state));
	SetObject(table.m_state, table.m_index, "SessionId", info.m_sessionId);
	SetObject(table.m_state, table.m_index, "NetId", info.m_netId);
	table.SetString("SessionName", info.m_sessionName);
	SetInteger(table.m_state, table.m_index, "StageNr", info.m_stageNr);
	SetInteger(table.m_state, table.m_index, "TrackType", info.m_trackType);
	SetString(table.m_state, table.m_index, "OldSessionId", ToString(info.m_oldSessionId).c_str());
	SetInteger(table.m_state, table.m_index, "EventType", info.m_eventType);
	SetInteger(table.m_state, table.m_index, "SubEventType", info.m_subEventType);
	SetInteger(table.m_state, table.m_index, "MaxPublicSlots", info.m_maxPublicSlots);
	SetInteger(table.m_state, table.m_index, "FilledPublicSlots", info.m_filledPublicSlots);
	SetInteger(table.m_state, table.m_index, "MaxPrivateSlots", info.m_maxPrivateSlots);
	SetInteger(table.m_state, table.m_index, "FilledPrivateSlots", info.m_filledPrivateSlots);
	SetInteger(table.m_state, table.m_index, "LapsOrTimeLimit", info.m_lapsOrTimeLimit);
	SetInteger(table.m_state, table.m_index, "AllowGuests", info.m_allowGuests);
	SetInteger(table.m_state, table.m_index, "Language", info.m_language);
	SetInteger(table.m_state, table.m_index, "Voice", info.m_voice);
	SetInteger(table.m_state, table.m_index, "CarClass", info.m_carClass);
	SetInteger(table.m_state, table.m_index, "CarUpgrades", info.m_carUpgrades);
	SetInteger(table.m_state, table.m_index, "RatedGame", info.m_ratedGame);
	SetInteger(table.m_state, table.m_index, "RagdollRelease", info.m_ragdollRelease);
	SetInteger(table.m_state, table.m_index, "DamageLevel", info.m_damageLevel);
	SetInteger(table.m_state, table.m_index, "ResetTimer", info.m_resetTimer);
	SetInteger(table.m_state, table.m_index, "SimulationLevel", info.m_simulationLevel);
	SetInteger(table.m_state, table.m_index, "MinSkill", info.m_minSkill);
	SetInteger(table.m_state, table.m_index, "MaxSkill", info.m_maxSkill);
	SetInteger(table.m_state, table.m_index, "AverageSkill", (int)info.m_averageSkill);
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

// FUNCTION: FLATOUT 0x004974c0
// name: inferred - constructor
Session::Session()
{
	g_session = this;
	NetworkManager::Create();
	g_network->AddHandler(this, &Session::OnMessage);
	g_network->m_getSessionInfoObject = this;
	g_network->m_getSessionInfo = GetInfoMessage;

	lua_State *L = g_scriptHost->m_lua->m_state;
	PushObject(L, this);
	int object = lua_gettop(L);
	lua_pushstring(L, "Session");
	lua_pushvalue(L, object);
	lua_settable(L, LUA_GLOBALSINDEX);

	m_isHost = false;
	m_unk9 = false;
	m_raceStarted = false;
	m_voiceManager = NULL;
	m_unkA = false;
	m_progress = SESSION_IDLE;
	m_info.m_maxPublicSlots = 0;
	m_info.m_filledPublicSlots = 0;
	m_info.m_maxPrivateSlots = 0;
	m_info.m_filledPrivateSlots = 0;
}

// FUNCTION: FLATOUT 0x00497630
// name: inferred - destructor
Session::~Session()
{
	{
		NetworkLock transport(g_network->m_transport);
		transport->m_raceMessages.Stop();
	}
	if (m_isHost && m_unk9)
		Session::DeleteSession();
	delete m_unk10;

	LuaState lua(g_scriptHost->m_lua->m_state);
	lua_pushstring(lua.m_state, "Session");
	lua_pushnil(lua.m_state);
	lua_settable(lua.m_state, LUA_GLOBALSINDEX);

	unsigned int i;
	unsigned int j;
	for (i = 0; i < m_players.GetCount(); i++)
	{
		bool local = false;
		for (j = 0; j < m_localPlayers.GetCount(); j++)
		{
			if (m_localPlayers[j] == m_players[i])
			{
				m_localPlayers[j] = NULL;
				local = true;
			}
		}
		if (!local && m_voiceManager)
			m_voiceManager->RemovePlayer(m_players[i]->m_voiceManagerPlayer);
		delete m_players[i];
	}
	for (i = 0; i < m_leftPlayers.GetCount(); i++)
	{
		for (j = 0; j < m_localPlayers.GetCount(); j++)
		{
			if (m_localPlayers[j] == m_leftPlayers[i])
				m_localPlayers[j] = NULL;
		}
		delete m_leftPlayers[i];
	}
	for (i = 0; i < m_localPlayers.GetCount(); i++)
		delete m_localPlayers[i];

	g_network->RemoveHandler(this, &Session::OnMessage);
	g_network->m_getSessionInfoObject = NULL;
	g_network->m_getSessionInfo = NULL;
	NetworkManager::Release();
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

// FUNCTION: FLATOUT 0x00497920
// name: inferred - called by AddLocalPlayer 0x498f20
SessionPlayer *Session::AddPlayer(const NetworkId *user, bool local, int controller)
{
	if (local && m_localPlayers.GetCount() == 0)
		return new SessionPlayer(user, local, controller, true);
	return new SessionPlayer(user, local, controller, false);
}

// FUNCTION: FLATOUT 0x004979a0
// name: inferred - the script function of this name calls this virtual function
bool Session::Update()
{
	unsigned int i;
	if (m_unk9)
	{
		if (!g_network->HostIsConnected() && m_progress == SESSION_JOINING)
			m_progress = SESSION_FAILED;
		for (i = 0; i < m_localPlayers.GetCount(); i++)
		{
			if (m_localPlayers[i]->TakeChanged())
			{
				PlayerMessage message = m_localPlayers[i]->GetPlayerMessage(PLAYERMESSAGE_UPDATE);
				if (m_isHost)
				{
					{
						NetworkLock transport(g_network->m_transport);
						transport->SendToAll(g_noConnections, &message, 1);
					}
					if (m_localPlayers[i]->TakeUnk50())
					{
						SessionInfo info = m_info;
						info.m_averageSkill = GetAveragePoints();
						SetSessionInfo(info);
					}
				}
				else
				{
					int connection = g_network->m_hostConnection;
					NetworkLock transport(g_network->m_transport);
					transport->Send(connection, &message, 1);
				}
			}
		}
		if (m_progress == SESSION_STARTING && g_network->m_unk55)
		{
			m_raceStarted = true;
			m_unk91 = false;
			{
				NetworkLock transport(g_network->m_transport);
				transport->m_raceMessages.Start();
			}
			StartRaceMessage message;
			g_settings.m_numPlayers = m_players.GetCount();
			g_game->m_currentLevel = m_info.m_stageNr;
			g_game->m_levelSelected = 1;
			g_game->m_eventType = m_info.m_eventType;
			g_game->m_subEventType = m_info.m_subEventType;

			message.m_unk2 = 0;
			message.m_unkA = 600;
			GetSystemTime(&message.m_time);
			if (m_unk10 && GetSessionInfo().m_ratedGame)
			{
				message.m_unk2 = m_unk10->Unk1();
				m_unk10->m_time = message.m_time;
				m_unk10->Unk3(message.m_unkA);
				m_unk10->Unk6(true, GetSessionInfo().m_sessionId);
			}
			g_settings.m_numPlayers = m_players.GetCount();
			{
				NetworkLock transport(g_network->m_transport);
				transport->SendToAll(g_noConnections, &message, 1);
			}
			if (!IsLive())
				g_network->m_unkF = false;
			for (i = 0; i < m_players.GetCount(); i++)
				m_players[i]->m_unk52 = false;
			m_progress = SESSION_IDLE;
		}
	}
	else if (m_progress == SESSION_JOINING && g_network->m_numJoins > 20)
		m_progress = SESSION_FAILED;

	for (i = 0; i < m_players.GetCount(); i++)
		m_players[i]->Unk1();
	if (m_raceStarted && m_unk91 && !IsHeldBack())
	{
		bool running;
		{
			NetworkLock transport(g_network->m_transport);
			running = transport->m_raceMessages.m_unk1A50;
		}
		if (!running)
			Unk15();
	}
	return true;
}

// FUNCTION: FLATOUT 0x00497e40
// name: inferred - the script function of this name calls this virtual function
bool Session::JoinSession(const NetId &netId, const NetworkId &sessionId)
{
	m_progress = SESSION_JOINING;
	m_info.m_sessionId = sessionId;
	m_isHost = false;
	g_network->Connect(netId);
	JoinMessage message;
	message.m_netId = GetOwnNetId();
	message.m_numPlayers = m_localPlayers.GetCount();
	for (unsigned int i = 0; i < m_localPlayers.GetCount(); i++)
		message.m_players[i] = m_localPlayers[i]->m_userId.m_id;
	return g_network->Join(message);
}

// FUNCTION: FLATOUT 0x00497f30
// name: inferred - the script function of this name calls this virtual function
bool Session::JoinSessionFromCommandLine()
{
	// The message is written out here and in 0x497e40: a common inline function for both is not expanded
	m_progress = SESSION_JOINING;
	m_isHost = false;
	NetId netId = GetCommandLineNetId();
	g_network->Connect(netId);
	JoinMessage message;
	message.m_netId = GetOwnNetId();
	message.m_numPlayers = m_localPlayers.GetCount();
	for (unsigned int i = 0; i < m_localPlayers.GetCount(); i++)
		message.m_players[i] = m_localPlayers[i]->m_userId.m_id;
	return g_network->Join(message);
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
	g_network->m_ownConnection = 0;
	g_network->m_hostConnection = 0;
	g_network->m_unk18 = true;
	m_isHost = true;
	m_unk9 = true;
	m_progress = SESSION_SUCCESS;
	return true;
}

// FUNCTION: FLATOUT 0x00498120
// name: inferred - the race menu 0x4675b0 calls it at the end of a race
void Session::Unk8(bool unk)
{
	m_unk91 = true;
	if (unk)
	{
		NetworkLock transport(g_network->m_transport);
		transport->m_raceMessages.Stop();
	}
	else
	{
		NetworkLock transport(g_network->m_transport);
		transport->m_raceMessages.SendUnk75();
	}
	if (m_unk10 && GetSessionInfo().m_ratedGame)
		m_unk10->Unk7(unk);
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
	SessionInfoMessage message = ((Session *)session)->GetInfoMessage();
	return message;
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
		message.m_userId = user.m_id;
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

// FUNCTION: FLATOUT 0x004985b0
// name: inferred - gets all messages from NetworkManager::Update 0x495690
void Session::OnMessage(const NetworkMessage *message, const MessageSender &sender)
{
	if (m_isHost)
	{
		if (message->m_type == 3)
			OnJoin(MessagePointer<JoinMessage>(message), sender);
	}
	else if (!m_unk9 && message->m_type == 4)
		OnJoined(MessagePointer<ConnectionMessage>(message));

	if (!m_unk9 && !m_isHost)
		return;
	switch (message->m_type)
	{
	case 5:
		OnDisconnect(MessagePointer<NetworkMessage>(message), sender);
		break;
	case 0x65:
		OnPlayer(MessagePointer<PlayerMessage>(message));
		break;
	case 0x66:
		OnSessionInfo(MessagePointer<SessionInfoMessage>(message), sender);
		break;
	case 0x67:
		OnStartRace(MessagePointer<StartRaceMessage>(message), sender);
		break;
	case 0x6A:
		OnUnk6A(MessagePointer<NetworkMessage>(message), sender);
		break;
	case 0x10:
		if (m_voiceManager)
		{
			const VoiceMessage *voice = (const VoiceMessage *)message;
			if (m_isHost && voice->m_passOn)
			{
				if (voice->m_toAll)
					g_network->SendToAll(voice, 1, g_noConnections);
				else
					g_network->Send(voice->m_connection, voice, 1);
			}
			m_voiceManager->OnMessage(voice);
		}
		break;
	}

	if (m_isHost)
	{
		if (message->m_type == 0x68)
		{
			const PlayerReadyMessage *ready = (const PlayerReadyMessage *)message;
			int index = FindPlayer(ready->m_userId);
			if (index != -1 && m_progress != SESSION_STARTING)
			{
				m_players[index]->ChangeReady(ready->m_ready != 0);
				PlayerReadyAnswerMessage answer(ready->m_userId, ready->m_ready);
				g_network->Send(sender.m_connection, &answer, 1);
			}
		}
	}
	else if (message->m_type == 0x69)
	{
		const PlayerReadyAnswerMessage *ready = (const PlayerReadyAnswerMessage *)message;
		int index = FindLocalPlayer(ready->m_userId);
		if (index != -1)
			m_localPlayers[index]->ChangeReady(ready->m_ready != 0);
	}
}

// FUNCTION: FLATOUT 0x00498800
// name: inferred - only called by 0x499390
void Session::RemoveUnk140(const NetworkId &user)
{
	NetworkId *position = m_unk140.Find(user);
	if (position != m_unk140.m_end)
		m_unk140.Remove(position);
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
	LuaState lua(L);
	Session *session = GetObject<Session>(lua.m_state, 1);
	int index = LuaValue(lua.m_state, 2).ToInt() - 1;
	PushObject(lua.m_state, session->m_players[index]);
	return 1;
}

// FUNCTION: FLATOUT 0x00498ea0
// name: script - registered in the table 0x659ca8
int Session::GetLocalPlayer(lua_State *L)
{
	LuaState lua(L);
	Session *session = GetObject<Session>(lua.m_state, 1);
	int index = LuaValue(lua.m_state, 2).ToInt() - 1;
	PushObject(lua.m_state, session->m_localPlayers[index]);
	return 1;
}

// FUNCTION: FLATOUT 0x00498f20
// name: script - registered in the table 0x659ca8
int Session::AddLocalPlayer(lua_State *L)
{
	Session *session = GetObject<Session>(L, 1);
	int controller = LuaValue(L, 3).ToInt() - 1;
	if (LuaValue(L, 2).IsNil())
		session->m_localPlayers.Add(session->AddPlayer(NULL, true, controller));
	else
	{
		NetworkId user = *(NetworkId *)LuaValue(L, 2).ToUserData();
		session->m_localPlayers.Add(session->AddPlayer(&user, true, controller));
	}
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
	LuaState lua(L);
	Session *session = GetObject<Session>(lua.m_state, 1);
	session->m_useNewSessionId = !LuaValue(lua.m_state, 2).ToBool();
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
	{
		int index = LuaValue(L, 2).ToInt() - 1;
		session->RemovePlayerAt(index, -1);
	}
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

// FUNCTION: FLATOUT 0x00499390
// name: inferred - message 3, the host takes the players of another machine in when there are enough free slots
void Session::OnJoin(MessagePointer<JoinMessage> message, const MessageSender &sender)
{
	if (!m_isHost || m_raceStarted)
		return;

	int numPublic = 0;
	int numPrivate = 0;
	FixedArray<SessionPlayer *, 4> players;
	unsigned int i;
	for (int j = 0; j < message->m_numPlayers; j++)
	{
		int index = FindPlayer(message->GetUserId(j));
		if (index != -1)
		{
			int connection = g_network->AddClient(message->m_netId, sender.m_netId);
			if (m_players[index]->m_connection == connection)
				return;
			RemovePlayerAt(index, connection);
		}
		NetworkId user(message->GetUserId(j));
		SessionPlayer *player = AddPlayer(&user, false, 0);
		player->SetName(L"Connecting...");
		if (m_unk140.Find(user) != m_unk140.m_end)
		{
			RemoveUnk140(user);
			if (numPrivate < m_info.m_maxPrivateSlots - m_info.m_filledPrivateSlots)
			{
				numPrivate++;
				player->SetPrivateSlot(true);
			}
			else
			{
				numPublic++;
				player->SetPrivateSlot(false);
			}
		}
		else
		{
			numPublic++;
			player->SetPrivateSlot(false);
		}
		players.Add(player);
	}

	if (m_info.m_maxPublicSlots - m_info.m_filledPublicSlots >= numPublic && m_info.m_maxPrivateSlots - m_info.m_filledPrivateSlots >= numPrivate)
	{
		int connection = g_network->AddClient(message->m_netId, sender.m_netId);
		if (connection != -1)
		{
			for (i = 0; i < m_players.GetCount(); i++)
			{
				NetworkManager *network = g_network;
				const PlayerMessage &added = m_players[i]->GetPlayerMessage(PLAYERMESSAGE_ADD);
				network->Send(connection, &added, 1);
			}
			if (m_voiceManager)
			{
				for (i = 0; i < m_localPlayers.GetCount(); i++)
					m_voiceManager->GetPlayer(m_localPlayers[i]->GetUserId())->SendState(connection, false, false);
			}
			for (i = 0; i < players.GetCount(); i++)
			{
				players[i]->SetConnection(connection);
				SessionInfo info = m_info;
				if (players[i]->m_privateSlot)
					info.m_filledPrivateSlots++;
				else
					info.m_filledPublicSlots++;
				m_players.Add(players[i]);
				SetSessionInfo(info);
				m_players.GetLast()->OnAdd();
				if (m_voiceManager)
					m_voiceManager->AddPlayer(m_players.GetLast()->m_voiceManagerPlayer);
				NetworkManager *network = g_network;
				network->SendToAll(&m_players.GetLast()->GetPlayerMessage(PLAYERMESSAGE_ADD), 1, g_noConnections);
			}
		}
		else
		{
			for (i = 0; i < players.GetCount(); i++)
				delete players[i];
		}
	}
	else
	{
		for (i = 0; i < players.GetCount(); i++)
			delete players[i];
	}

	SessionInfoMessage answer = GetInfoMessage();
	NetworkLock transport(g_network->m_transport);
	transport->SendToAll(g_noConnections, &answer, 1);
}

// FUNCTION: FLATOUT 0x004998e0
// name: inferred - message 4, the host has taken this machine in
void Session::OnJoined(MessagePointer<ConnectionMessage> message)
{
	if (!m_unk9)
	{
		m_unk9 = true;
		for (unsigned int i = 0; i < m_localPlayers.GetCount(); i++)
			m_localPlayers[i]->SetConnection(message->m_connection);
		SendLocalPlayers();
	}
}

// FUNCTION: FLATOUT 0x00499940
// name: inferred - message 0x65, a player comes, goes or has changed. The host passes it on
void Session::OnPlayer(MessagePointer<PlayerMessage> message)
{
	int points = (int)GetAveragePoints();
	switch (message->m_action)
	{
	case PLAYERMESSAGE_ADD:
		{
			int index = FindLocalPlayer(message->GetUserId());
			if (index != -1)
			{
				m_players.Add(m_localPlayers[index]);
				m_localPlayers[index]->OnAdd();
			}
			else
			{
				NetworkId user = message->GetUserId();
				SessionPlayer *player = AddPlayer(&user, false, 0);
				player->ReadMessage(*message);
				m_players.Add(player);
				player->OnAdd();
				if (m_voiceManager)
					m_voiceManager->AddPlayer(player->m_voiceManagerPlayer);
				for (unsigned int i = 0; i < m_localPlayers.GetCount(); i++)
				{
					if (m_voiceManager)
						m_voiceManager->GetPlayer(m_localPlayers[i]->GetUserId())->SendState(player->m_connection, true, false);
				}
			}
		}
		break;
	case PLAYERMESSAGE_REMOVE:
		if (FindLocalPlayer(message->GetUserId()) != -1)
			g_network->Disconnect();
		else
		{
			int index = FindPlayer(message->GetUserId());
			m_players[index]->OnRemove();
			if (m_voiceManager && FindLocalPlayer(message->GetUserId()) == -1)
				m_voiceManager->RemovePlayer(m_players[index]->m_voiceManagerPlayer);
			m_players[index]->Disconnect();
			if (m_raceStarted)
				m_leftPlayers.Add(m_players[index]);
			else if (!m_players[index]->m_local)
				delete m_players[index];
			m_players.Remove(&m_players[index]);
		}
		break;
	case PLAYERMESSAGE_UPDATE:
		if (!IsLocalPlayer(message->GetUserId()))
			m_players[FindPlayer(message->GetUserId())]->ReadMessage(*message);
		break;
	}

	if (m_isHost)
	{
		{
			NetworkLock transport(g_network->m_transport);
			transport->SendToAll(g_noConnections, message.m_message, 1);
		}
		if (message->m_action != PLAYERMESSAGE_UPDATE || GetAveragePoints() != points)
		{
			SessionInfo info = m_info;
			info.m_averageSkill = GetAveragePoints();
			SetSessionInfo(info);
		}
	}
}

// FUNCTION: FLATOUT 0x00499c20
// name: inferred - message 0x66
void Session::OnSessionInfo(MessagePointer<SessionInfoMessage> message, const MessageSender &sender)
{
	m_progress = SESSION_SUCCESS;
	m_info = UnpackSessionInfo(message->m_info);
}

// FUNCTION: FLATOUT 0x00499c80
// name: inferred - message 5, the machine that sent it leaves. When that is the host, all players without a connection go
void Session::OnDisconnect(MessagePointer<NetworkMessage> message, const MessageSender &sender)
{
	int index = FindConnection(sender.m_connection);
	if (sender.m_connection == g_network->m_hostConnection)
	{
		SessionPlayer *players[32];
		int count = 0;
		for (unsigned int i = 0; i < m_players.GetCount(); i++)
		{
			if (!m_players[i]->m_local && !g_network->IsConnected(m_players[i]->m_connection))
			{
				m_players[i]->Disconnect();
				players[count++] = m_players[i];
			}
		}
		for (int j = 0; j < count; j++)
			RemovePlayer(players[j]);
	}
	else if (m_isHost || !g_network->HostIsConnected())
	{
		while (index != -1)
		{
			RemovePlayerAt(index, -1);
			index = FindConnection(sender.m_connection);
		}
	}
}

// FUNCTION: FLATOUT 0x00499e50
// name: inferred - message 0x67, the host has started the race
void Session::OnStartRace(MessagePointer<StartRaceMessage> message, const MessageSender &sender)
{
	{
		NetworkLock transport(g_network->m_transport);
		transport->m_raceMessages.Start();
	}
	m_raceStarted = true;
	m_unk91 = false;
	g_settings.m_numPlayers = m_players.GetCount();
	g_game->m_currentLevel = m_info.m_stageNr;
	g_game->m_levelSelected = 1;
	g_game->m_eventType = m_info.m_eventType;
	g_game->m_subEventType = m_info.m_subEventType;
	if (m_info.m_ratedGame && m_unk10)
	{
		m_unk10->m_time = message->m_time;
		m_unk10->Unk2(message->m_unk2);
		m_unk10->Unk3(message->m_unkA);
		m_unk10->Unk6(false, GetSessionInfo().m_sessionId);
	}
}

// FUNCTION: FLATOUT 0x00499f80
// name: inferred - message 0x6A
void Session::OnUnk6A(MessagePointer<NetworkMessage> message, const MessageSender &sender)
{
	for (unsigned int i = 0; i < m_players.GetCount(); i++)
	{
		if (m_players[i]->m_connection == sender.m_connection)
			m_players[i]->m_unk52 = true;
	}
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

// FUNCTION: FLATOUT 0x0049a0c0
// name: inferred - tells the host about the players on this machine
void Session::SendLocalPlayers()
{
	for (unsigned int i = 0; i < m_localPlayers.GetCount(); i++)
	{
		PlayerMessage message = m_localPlayers[i]->GetPlayerMessage(PLAYERMESSAGE_UPDATE);
		g_network->Send(g_network->m_hostConnection, &message, 1);
	}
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

