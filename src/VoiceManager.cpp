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

// FUNCTION: FLATOUT 0x004a0210
// name: script - registered in the table 0x659ed8
int VoiceManager::GetPlayer(lua_State *L)
{
	VoiceManager *manager = GetObject<VoiceManager>(L, 1);
	NetworkId user = *(NetworkId *)lua_touserdata(L, 2);
	PushObject(L, manager->GetPlayer(user));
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
	NetworkId user = *(NetworkId *)lua_touserdata(L, 2);
	lua_pushboolean(L, player->IsMuted(user));
	return 1;
}

// FUNCTION: FLATOUT 0x004a0850
// name: script - registered in the table 0x659f18
int VoiceManagerPlayer::SetPlayerMuted(lua_State *L)
{
	VoiceManagerPlayer *player = GetObject<VoiceManagerPlayer>(L, 1);
	NetworkId user = *(NetworkId *)lua_touserdata(L, 2);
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

