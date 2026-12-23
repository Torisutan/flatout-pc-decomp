// Script functions for voice chat.
// File name: inferred (class name "VoiceManagerPlayer" 0x663de0, 0x4a0210..0x4a097c in address order).
#include "LuaTable.h"
#include "Session.h"

const char *VoiceManager::s_className;
const char *const VoiceManagerPlayer::s_className = "VoiceManagerPlayer";

// name: inferred - see Session.h
const luaL_reg VoiceManager::s_functions[] =
{
	{ "GetPlayer", GetPlayer },
	{ "GetPlayerByPort", GetPlayerByPort },
	{ "RecordVoiceMail", RecordVoiceMail },
	{ "PlayVoiceMail", PlayVoiceMail },
	{ "StopVoiceMail", StopVoiceMail },
	{ "GetVoiceMailLength", GetVoiceMailLength },
	{ "IsVoiceMailStopped", IsVoiceMailStopped },
	{ NULL, NULL }
};

// name: inferred - see Session.h
const luaL_reg VoiceManagerPlayer::s_functions[] =
{
	{ "GetHeadsetConnected", GetHeadsetConnected },
	{ "GetVoiceThroughSpeakers", GetVoiceThroughSpeakers },
	{ "SetVoiceThroughSpeakers", SetVoiceThroughSpeakers },
	{ "SetMode", SetMode },
	{ "PlayerIsMuted", PlayerIsMuted },
	{ "SetPlayerMuted", SetPlayerMuted },
	{ "IsTalking", IsTalking },
	{ "IsVoiceBanned", IsVoiceBanned },
	{ NULL, NULL }
};

// FUNCTION: FLATOUT 0x004a01d0
// name: inferred - another machine tells the state of one of its players
void VoiceManager::OnMessage(const VoiceMessage *message)
{
	VoiceManagerPlayer *player = GetPlayer(NetworkId(message->m_userId));
	if (player && !player->m_unk1C)
	{
		player->SetUnk13(message->m_unk13);
		player->SetVoiceThroughSpeakers(message->m_unk11);
	}
}

// FUNCTION: FLATOUT 0x004a0210
// name: script - registered in the table 0x659ed8
int VoiceManager::GetPlayer(lua_State *L)
{
	VoiceManager *manager = GetObject<VoiceManager>(L, 1);
	PushObject(L, manager->GetPlayer(*(NetworkId *)LuaValue(L, 2).ToUserData()));
	return 1;
}

// FUNCTION: FLATOUT 0x004a0290
// name: script - registered in the table 0x659ed8
int VoiceManager::GetPlayerByPort(lua_State *L)
{
	VoiceManager *manager = GetObject<VoiceManager>(L, 1);
	int port = LuaValue(L, 2).ToInt() - 1;
	PushObject(L, manager->GetPlayerByPort(port));
	return 1;
}

// FUNCTION: FLATOUT 0x004a0320
// name: script - registered in the table 0x659ed8
int VoiceManager::RecordVoiceMail(lua_State *L)
{
	VoiceManager *manager = GetObject<VoiceManager>(L, 1);
	int port = LuaValue(L, 2).ToInt() - 1;
	manager->RecordVoiceMail(port);
	return 0;
}

// FUNCTION: FLATOUT 0x004a0380
// name: script - registered in the table 0x659ed8
int VoiceManager::PlayVoiceMail(lua_State *L)
{
	VoiceManager *manager = GetObject<VoiceManager>(L, 1);
	int port = LuaValue(L, 2).ToInt() - 1;
	manager->PlayVoiceMail(port);
	return 0;
}

// FUNCTION: FLATOUT 0x004a03e0
// name: script - registered in the table 0x659ed8
int VoiceManager::StopVoiceMail(lua_State *L)
{
	VoiceManager *manager = GetObject<VoiceManager>(L, 1);
	int port = LuaValue(L, 2).ToInt() - 1;
	manager->StopVoiceMail(port);
	return 0;
}

// FUNCTION: FLATOUT 0x004a0440
// name: script - registered in the table 0x659ed8
int VoiceManager::GetVoiceMailLength(lua_State *L)
{
	VoiceManager *manager = GetObject<VoiceManager>(L, 1);
	LuaState lua(L);
	lua.PushNumber(manager->GetVoiceMailLength());
	return 1;
}

// FUNCTION: FLATOUT 0x004a04a0
// name: script - registered in the table 0x659ed8
int VoiceManager::IsVoiceMailStopped(lua_State *L)
{
	VoiceManager *manager = GetObject<VoiceManager>(L, 1);
	lua_pushboolean(L, manager->IsVoiceMailStopped());
	return 1;
}

// FUNCTION: FLATOUT 0x004a04f0
// name: inferred - sets the member and tells it all machines
void VoiceManagerPlayer::SetUnk13(bool unk)
{
	if (unk == m_unk13)
		return;
	m_unk13 = unk;
	if (!m_unk1C)
		return;
	VoiceMessage message;
	message.m_unk13 = m_unk13;
	message.m_unk11 = m_unk11;
	message.m_userId = m_userId.m_id;
	message.m_passOn = false;
	message.m_toAll = true;
	message.m_connection = -1;
	if (g_network)
		g_network->SendToAll(&message, 1, g_noConnections);
}

// FUNCTION: FLATOUT 0x004a0560
// name: inferred - tells the state to one machine or to all, a client may ask the host to pass it on
void VoiceManagerPlayer::SendState(int connection, bool passOn, bool toAll)
{
	if (m_unk1C)
	{
		VoiceMessage message;
		message.m_unk13 = m_unk13;
		message.m_unk11 = m_unk11;
		message.m_userId = m_userId.m_id;
		message.m_passOn = passOn;
		message.m_toAll = toAll;
		message.m_connection = connection;
		if (g_network)
		{
			if (passOn && !g_network->m_isHost)
				g_network->Send(g_network->m_hostConnection, &message, 1);
			else if (toAll)
				g_network->SendToAll(&message, 1, g_noConnections);
			else
				g_network->Send(connection, &message, 1);
		}
	}
}

// FUNCTION: FLATOUT 0x004a0610
// name: script - registered in the table 0x659f18
int VoiceManagerPlayer::GetHeadsetConnected(lua_State *L)
{
	VoiceManagerPlayer *player = GetObject<VoiceManagerPlayer>(L, 1);
	lua_pushboolean(L, player->HasHeadset());
	return 1;
}

// FUNCTION: FLATOUT 0x004a0680
// name: script - registered in the table 0x659f18
int VoiceManagerPlayer::GetVoiceThroughSpeakers(lua_State *L)
{
	VoiceManagerPlayer *player = GetObject<VoiceManagerPlayer>(L, 1);
	lua_pushboolean(L, player->GetVoiceThroughSpeakers());
	return 1;
}

// FUNCTION: FLATOUT 0x004a06d0
// name: script - registered in the table 0x659f18
int VoiceManagerPlayer::SetVoiceThroughSpeakers(lua_State *L)
{
	VoiceManagerPlayer *player = GetObject<VoiceManagerPlayer>(L, 1);
	player->SetVoiceThroughSpeakers(LuaValue(L, 2).ToBool() != 0);
	return 0;
}

// FUNCTION: FLATOUT 0x004a0740
// name: script - registered in the table 0x659f18
int VoiceManagerPlayer::SetMode(lua_State *L)
{
	VoiceManagerPlayer *player = GetObject<VoiceManagerPlayer>(L, 1);
	String mode = lua_tostring(L, 2);
	player->m_mode = player->GetModeNumber(mode);
	player->m_modeChanged = true;
	return 0;
}

// FUNCTION: FLATOUT 0x004a07f0
// name: script - registered in the table 0x659f18
int VoiceManagerPlayer::PlayerIsMuted(lua_State *L)
{
	VoiceManagerPlayer *player = GetObject<VoiceManagerPlayer>(L, 1);
	lua_pushboolean(L, player->IsMuted(*(NetworkId *)LuaValue(L, 2).ToUserData()));
	return 1;
}

// FUNCTION: FLATOUT 0x004a0850
// name: script - registered in the table 0x659f18
int VoiceManagerPlayer::SetPlayerMuted(lua_State *L)
{
	VoiceManagerPlayer *player = GetObject<VoiceManagerPlayer>(L, 1);
	NetworkId user = *(NetworkId *)LuaValue(L, 2).ToUserData();
	if (LuaValue(L, 3).ToBool())
		player->Mute(user);
	else
		player->Unmute(user);
	return 0;
}

// FUNCTION: FLATOUT 0x004a08e0
// name: script - registered in the table 0x659f18
int VoiceManagerPlayer::IsTalking(lua_State *L)
{
	VoiceManagerPlayer *player = GetObject<VoiceManagerPlayer>(L, 1);
	lua_pushboolean(L, player->m_talking);
	return 1;
}

// FUNCTION: FLATOUT 0x004a0930
// name: script - registered in the table 0x659f18
int VoiceManagerPlayer::IsVoiceBanned(lua_State *L)
{
	VoiceManagerPlayer *player = GetObject<VoiceManagerPlayer>(L, 1);
	lua_pushboolean(L, player->IsVoiceBanned());
	return 1;
}

