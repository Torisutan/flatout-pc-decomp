// A network game: the session, its players, the list of sessions found and voice chat.
// File name: string - "SessionClass" 0x659d70, "SessionPlayer" 0x659ec8 and "SessionListClass" 0x659e18 are the metatables of the script objects.
#ifndef SESSION_H
#define SESSION_H

#include "FixedArray.h"
#include "GameString.h"
#include "LuaObject.h"
#include "LuaTable.h"
#include "Network.h"
#include "ScriptHost.h"

// name: string - "SessionInfo" 0x663428. Members are named after the script fields that 0x497220 reads
struct SessionInfo
{
	NetworkId m_sessionId;		// +0x00
	NetId m_netId;				// +0x04
	WideString m_sessionName;	// +0x20
	int m_stageNr;				// +0x3C
	int m_trackType;			// +0x40
	unsigned __int64 m_oldSessionId;	// +0x48, unsigned: 0x496b60 writes it with that version of operator<<
	int m_eventType;			// +0x50
	int m_subEventType;			// +0x54
	int m_maxPublicSlots;		// +0x58
	int m_filledPublicSlots;	// +0x5C
	int m_maxPrivateSlots;		// +0x60
	int m_filledPrivateSlots;	// +0x64
	int m_lapsOrTimeLimit;		// +0x68
	bool m_allowGuests;			// +0x6C
	int m_language;				// +0x70
	int m_voice;				// +0x74
	int m_carClass;				// +0x78
	int m_carUpgrades;			// +0x7C
	bool m_ratedGame;			// +0x80
	int m_ragdollRelease;		// +0x84
	int m_damageLevel;			// +0x88
	int m_resetTimer;			// +0x8C
	int m_simulationLevel;		// +0x90
	int m_minSkill;				// +0x94
	int m_maxSkill;				// +0x98
	__int64 m_averageSkill;		// +0xA0
};

PackedSessionInfo PackSessionInfo(const SessionInfo &info);		// 0x004969d0
SessionInfo UnpackSessionInfo(const PackedSessionInfo &packed);	// 0x00496820
SessionInfo ReadSessionInfo(const LuaValue &table);	// 0x00497220
void PushSessionInfo(const LuaState &lua, const SessionInfo &info);	// 0x00496b60
// INSTANCE: FLATOUT 0x0043d100 ??1SessionInfo@@QAE@XZ
// INSTANCE: FLATOUT 0x0043d130 ??0SessionInfo@@QAE@ABU0@@Z
// INSTANCE: FLATOUT 0x004988c0 ??4SessionInfo@@QAEAAU0@ABU0@@Z

// name: string - "VoiceManagerPlayer" 0x663de0, methods named after the script functions that call them
class VoiceManagerPlayer
{
public:
	static const char *const s_className;
	static const luaL_reg s_functions[];	// 0x00659f18, name: inferred

	virtual ~VoiceManagerPlayer() {}
	virtual void Unk1() = 0;
	virtual void Mute(NetworkId user) = 0;
	virtual void Unmute(NetworkId user) = 0;
	virtual bool IsMuted(NetworkId user) = 0;
	virtual bool IsVoiceBanned() = 0;
	virtual void SetVoiceThroughSpeakers(bool speakers) = 0;
	virtual bool GetVoiceThroughSpeakers() = 0;
	virtual void Unk8() = 0;
	virtual int GetModeNumber(const String &name) = 0;	// name: inferred - its result goes to m_mode
	void SetUnk13(bool unk);	// 0x004a04f0
	void SendState(int connection, bool passOn, bool toAll);	// 0x004a0560
	bool HasHeadset() { return m_unk13 && !IsVoiceBanned(); }

	// name: script - functions of the class for scripts
	static int GetHeadsetConnected(lua_State *L);	// 0x004a0610
	static int GetVoiceThroughSpeakers(lua_State *L);	// 0x004a0680
	static int SetVoiceThroughSpeakers(lua_State *L);	// 0x004a06d0
	static int SetMode(lua_State *L);	// 0x004a0740
	static int PlayerIsMuted(lua_State *L);	// 0x004a07f0
	static int SetPlayerMuted(lua_State *L);	// 0x004a0850
	static int IsTalking(lua_State *L);	// 0x004a08e0
	static int IsVoiceBanned(lua_State *L);	// 0x004a0930

	int m_connection;	// +0x04, name: inferred - 0x49cfc0 stores that of the player here
	NetworkId m_userId;	// +0x08, name: inferred - the user in the messages of 0x4a04f0 and 0x4a0560
	int m_unkC;			// +0x0C
	bool m_modeChanged;	// +0x10, name: inferred - set by SetMode 0x4a0740
	bool m_unk11;		// +0x11
	bool m_talking;		// +0x12
	bool m_unk13;		// +0x13
	int m_unk14;		// +0x14
	int m_mode;			// +0x18
	bool m_unk1C;		// +0x1C, only then the state is sent, and messages about it do not change it
};

// name: inferred - "VoiceManager" is the first part of the name of its players, methods named after the script functions that call them
class VoiceManager
{
public:
	static const char *s_className;	// 0x006c528c
	static const luaL_reg s_functions[];	// 0x00659ed8, name: inferred

	virtual ~VoiceManager() {}
	virtual void Unk1() = 0;
	virtual void Unk2() = 0;
	virtual void AddPlayer(VoiceManagerPlayer *player) = 0;	// name: inferred - 0x499390 and 0x499940 call it for new players
	virtual void RemovePlayer(VoiceManagerPlayer *player) = 0;
	virtual void Unk5() = 0;
	virtual void Unk6() = 0;
	virtual void GetData(void *data, unsigned short *size, int connection) = 0;	// name: inferred - 0x4a1e20 calls it before a packet is sent
	virtual void PutData(void *data, int size) = 0;	// name: inferred - 0x4a1e20 calls it with the bytes that GetData has added
	virtual void RecordVoiceMail(int port) = 0;
	virtual void PlayVoiceMail(int port) = 0;
	virtual void StopVoiceMail(int port) = 0;
	virtual float GetVoiceMailLength() = 0;
	virtual bool IsVoiceMailStopped() = 0;
	virtual VoiceManagerPlayer *GetPlayer(NetworkId user) = 0;
	virtual VoiceManagerPlayer *GetPlayerByPort(int port) = 0;
	void OnMessage(const VoiceMessage *message);	// 0x004a01d0

	// name: script - functions of the class for scripts
	static int GetPlayer(lua_State *L);	// 0x004a0210
	static int GetPlayerByPort(lua_State *L);	// 0x004a0290
	static int RecordVoiceMail(lua_State *L);	// 0x004a0320
	static int PlayVoiceMail(lua_State *L);	// 0x004a0380
	static int StopVoiceMail(lua_State *L);	// 0x004a03e0
	static int GetVoiceMailLength(lua_State *L);	// 0x004a0440
	static int IsVoiceMailStopped(lua_State *L);	// 0x004a04a0
};

extern MemoryPool g_sessionPlayerPool;	// 0x00694cd0

// VTABLE: FLATOUT 0x00663c98
// name: string - "SessionPlayer" 0x659ec8, members named after the script functions that read and set them
class SessionPlayer
{
public:
	static const char s_className[];	// 0x00659ec8
	static const luaL_reg s_functions[];	// 0x00659e30, name: inferred - passed to luaL_openlib in 0x49cd80
	static void Register();	// 0x0049cd80

	// name: script - functions of the class for scripts
	static int SetUserId(lua_State *L);	// 0x0049d140
	static int GenerateUserId(lua_State *L);	// 0x0049d190
	static int GetName(lua_State *L);	// 0x0049d1d0
	static int SetName(lua_State *L);	// 0x0049d230
	static int GetCarNum(lua_State *L);	// 0x0049d2e0
	static int SetCarNum(lua_State *L);	// 0x0049d330
	static int GetCarSkin(lua_State *L);	// 0x0049d390
	static int SetCarSkin(lua_State *L);	// 0x0049d3e0
	static int SetReady(lua_State *L);	// 0x0049d490
	static int Disconnect(lua_State *L);	// 0x0049d680
	static int GetPoints(lua_State *L);	// 0x0049d6c0
	static int GetUserId(lua_State *L);	// 0x0049d090
	static int GetReady(lua_State *L);	// 0x0049d440
	static int GetLocal(lua_State *L);	// 0x0049d560
	static int GetPrivateSlot(lua_State *L);	// 0x0049d5b0
	static int GetVoiceManagerPlayer(lua_State *L);	// 0x0049d600
	static int SetAutoTransmission(lua_State *L);	// 0x0049d7d0
	static int SetController(lua_State *L);	// 0x0049d830

	static void *operator new(size_t size) { return g_sessionPlayerPool.Alloc(); }
	static void operator delete(void *memory) { g_sessionPlayerPool.Free(memory); }

	SessionPlayer(const NetworkId *user, bool local, int controller, bool unk3D);	// 0x0049cc50
	// INSTANCE: FLATOUT 0x0049cd00 ??_GSessionPlayer@@UAEPAXI@Z
	virtual ~SessionPlayer() {}
	virtual void Unk1() {}
	virtual void OnAdd() {}		// name: inferred - 0x498020 and 0x499940 call it after they put the player into the list
	virtual void OnRemove() {}	// name: inferred - 0x499940 calls it before it takes the player out of the list

	void SetRandomUserId();	// 0x0049d040
	void Disconnect();	// 0x0049ce40
	bool IsDisconnected() const;	// 0x0049cea0
	PlayerMessage GetPlayerMessage(int action) const;	// 0x0049cf00
	void ReadMessage(const PlayerMessage &message);	// 0x0049cfc0
	NetworkId GetUserId() const { return m_userId; }
	// name: inferred - 0x43efc0 takes the iterators of a constant string
	const WideString &GetName() const { return m_name; }
	// name: inferred - expanded in 0x4985b0 and twice in 0x49d490
	void ChangeReady(bool ready)
	{
		if (m_ready != ready && m_local)
			m_changed = true;
		m_ready = ready;
	}
	// name: inferred - expanded in 0x499390
	void SetName(const WideString &name)
	{
		m_name = name;
		m_changed = true;
	}
	void SetPrivateSlot(bool privateSlot)
	{
		m_privateSlot = privateSlot;
		m_changed = true;
	}
	// name: inferred - expanded in 0x499390 and 0x4998e0
	void SetConnection(int connection)
	{
		m_connection = connection;
		if (m_voiceManagerPlayer)
			m_voiceManagerPlayer->m_connection = connection;
	}
	// name: inferred - expanded in 0x4979a0, whether it was changed since the last call
	bool TakeChanged()
	{
		bool changed = m_changed;
		m_changed = false;
		return changed;
	}
	bool TakeUnk50()
	{
		bool unk50 = m_unk50;
		m_unk50 = false;
		return unk50;
	}

	NetworkId m_userId;		// +0x08
	int m_connection;		// +0x0C, name: inferred - 0x49ce40 looks it up among the connections
	bool m_disconnected;	// +0x10, name: inferred - set by Disconnect 0x49ce40
	WideString m_name;		// +0x14
	int m_carNum;			// +0x30
	int m_carSkin;			// +0x34
	int m_unk38;			// +0x38
	bool m_local;			// +0x3C
	bool m_unk3D;			// +0x3D
	bool m_ready;			// +0x3E
	bool m_privateSlot;		// +0x3F
	bool m_unk40;			// +0x40
	bool m_changed;			// +0x41, name: inferred - every script function that changes the player sets it
	int m_controller;		// +0x44
	__int64 m_points;		// +0x48
	bool m_unk50;			// +0x50
	bool m_autoTransmission;	// +0x51
	bool m_unk52;			// +0x52
	VoiceManagerPlayer *m_voiceManagerPlayer;	// +0x54
};

// name: string - the texts that GetProgress 0x499090 returns
enum SessionProgress
{
	SESSION_IDLE,
	SESSION_CREATING,
	SESSION_JOINING,
	SESSION_FAILED,
	SESSION_STARTING,
	SESSION_SUCCESS
};

// name: inferred - Session::Update and Network::Update 0x491300 use it, only a system link session has none. Order of the functions from 0x498120 and 0x497630
class SessionHelper
{
public:
	virtual ~SessionHelper() {}
	virtual __int64 Unk1() = 0;
	virtual void Unk2(__int64 unk) = 0;
	virtual void Unk3(int unk) = 0;
	virtual void Update(int time) = 0;
	virtual void Unk5() = 0;
	virtual void Unk6(bool isHost, NetworkId sessionId) = 0;
	virtual void Unk7(bool unk) = 0;
	virtual void Unk8() = 0;
	virtual bool Unk9() = 0;
	virtual bool Unk10() = 0;

	char m_pad4[0x14];		// +0x04
	SYSTEMTIME m_time;		// +0x18, that of StartRaceMessage
};

// INSTANCE: FLATOUT 0x00497620 ??_GSession@@UAEPAXI@Z
// VTABLE: FLATOUT 0x00663750
// INSTANCE: FLATOUT 0x0049bb60 ??_9@$BCE@AE
// name: string - "SessionClass" 0x659d70. Virtual functions are named after the script functions that call them
class Session : public ScriptObject<Session>
{
public:
	static const char s_className[];	// 0x00659d70
	static const luaL_reg s_functions[];	// 0x00659ca8, name: inferred - passed to luaL_openlib in 0x497860
	static void Register();	// 0x00497860

	// name: inferred - sessions lie in one piece of memory that is taken at the start of the program and never given back: 0x491380 and
	// 0x491440 use it without malloc, the deleting destructors 0x4910f0 and 0x4a5cc0 free nothing
	static void *operator new(size_t size, void *memory) { return memory; }
	static void operator delete(void *memory) {}

	Session();		// 0x004974c0
	virtual Session *Reset() = 0;	// returns the new object, 0x4910b0
	virtual bool CreateSession();	// 0x00498020
	virtual void DeleteSession();	// 0x0048b910
	virtual bool JoinSession(const NetId &netId, const NetworkId &sessionId);	// 0x00497e40
	virtual bool JoinSessionFromCommandLine();	// 0x00497f30
	// INSTANCE: FLATOUT 0x004910a0 ?GetProgress@Session@@UAEHXZ
	virtual int GetProgress() { return m_progress; }		// 0x004910a0
	virtual bool Update();			// 0x004979a0
	virtual void StartRace();		// 0x004a5cf0
	virtual void Unk8(bool unk);		// 0x00498120
	virtual void OnMessage(const NetworkMessage *message, const MessageSender &sender);	// 0x004985b0, name: inferred - gets all messages from NetworkManager
	// INSTANCE: FLATOUT 0x004802a0 ?IsLive@Session@@UAE_NXZ
	virtual bool IsLive() { return false; }	// 0x004802a0
	virtual void SetSessionInfo(const SessionInfo &info);	// 0x00498850, name: inferred - EndUpdateSessionInfo 0x498c90 gives it the table of the script
	// INSTANCE: FLATOUT 0x0044b5a0 ?RefreshPoints@Session@@UAEXXZ
	virtual void RefreshPoints() {}	// 0x0044b5a0
	virtual ~Session();				// 0x00497630
	virtual SessionPlayer *AddPlayer(const NetworkId *user, bool local, int controller);	// 0x00497920, name: inferred - called by AddLocalPlayer 0x498f20
	virtual void Unk15();			// 0x00498210
	virtual void OnStartRace(MessagePointer<StartRaceMessage> message, const MessageSender &sender);	// 0x00499e50
	virtual void OnSessionInfo(MessagePointer<SessionInfoMessage> message, const MessageSender &sender);	// 0x00499c20

	void OnJoin(MessagePointer<JoinMessage> message, const MessageSender &sender);	// 0x00499390
	void OnJoined(MessagePointer<ConnectionMessage> message);	// 0x004998e0
	void OnPlayer(MessagePointer<PlayerMessage> message);	// 0x00499940
	void OnDisconnect(MessagePointer<NetworkMessage> message, const MessageSender &sender);	// 0x00499c80
	void OnUnk6A(MessagePointer<NetworkMessage> message, const MessageSender &sender);	// 0x00499f80
	void SendLocalPlayers();	// 0x0049a0c0
	void RemoveUnk140(const NetworkId &user);	// 0x00498800

	// name: inferred - expanded in 0x499c80, index of the first player of this machine
	int FindConnection(int connection) const
	{
		for (unsigned int i = 0; i < m_players.GetCount(); i++)
		{
			if (m_players[i]->m_connection == connection)
				return i;
		}
		return -1;
	}

	bool Unk451ab0() const;			// 0x00451ab0
	void DeleteLeftPlayers();		// 0x00498240

	SessionInfoMessage GetInfoMessage() const;	// 0x0049a1a0
	static SessionInfoMessage GetInfoMessage(void *session);	// 0x00498280
	void RemovePlayerAt(int index, int connection);	// 0x00498300
	void RemovePlayer(SessionPlayer *player);	// 0x004984a0
	bool HostIsConnected() const { return g_network->HostIsConnected(); }
	__int64 GetAveragePoints() const;	// 0x004989d0
	int FindPlayer(const NetworkId &user) const;	// 0x00499fd0
	int FindLocalPlayer(const NetworkId &user) const;	// 0x0049a020
	bool IsLocalPlayer(const NetworkId &user) const;	// 0x0049a070
	int GetNumConnectedPlayers() const;	// 0x004984e0
	SessionInfo GetSessionInfo() const { return m_info; }
	// name: inferred - the object of the host holds the start back, expanded in 0x4979a0, which makes a bool of the answer before it tests it
	bool IsHeldBack() const
	{
		if (m_unk10)
			return !m_unk10->Unk10();
		return false;
	}
	bool HasFreePrivateSlots() const { return m_info.m_maxPrivateSlots - m_info.m_filledPrivateSlots > 0; }
	bool HasFreePublicSlots() const { return m_info.m_maxPublicSlots - m_info.m_filledPublicSlots > 0; }

	SessionInfo GetInfo() const { return m_info; }	// name: inferred - 0x43efc0 copies the whole object for each member that it reads

	// name: script - functions of the class for scripts
	static int CreateSession(lua_State *L);	// 0x004982b0
	static int Reset(lua_State *L);	// 0x00498a30
	static int DeleteSession(lua_State *L);	// 0x00498a70
	static int JoinSession(lua_State *L);	// 0x00498ab0
	static int Update(lua_State *L);	// 0x00498b50
	static int HostIsConnected(lua_State *L);	// 0x00498ba0
	static int EndUpdateSessionInfo(lua_State *L);	// 0x00498c90
	static int GetSessionInfo(lua_State *L);	// 0x00498d20
	static int StartRace(lua_State *L);	// 0x00498c00
	static int GetRaceStarted(lua_State *L);	// 0x00498c40
	static int GetNumPlayers(lua_State *L);	// 0x00498dc0
	static int GetPlayer(lua_State *L);	// 0x00498e20
	static int GetLocalPlayer(lua_State *L);	// 0x00498ea0
	static int AddLocalPlayer(lua_State *L);	// 0x00498f20
	static int GetNumLocalPlayers(lua_State *L);	// 0x00498fd0
	static int UseOldSessionId(lua_State *L);	// 0x00499030
	static int GetProgress(lua_State *L);	// 0x00499090
	static int IsHost(lua_State *L);	// 0x00499180
	static int IsLive(lua_State *L);	// 0x004991d0
	static int DeletePlayer(lua_State *L);	// 0x00499220
	static int RefreshPoints(lua_State *L);	// 0x004992d0
	static int IsGameInvitesEnabled(lua_State *L);	// 0x00499310
	static int JoinSessionFromCommandLine(lua_State *L);	// 0x0049a200

	bool m_isHost;						// +0x08
	bool m_unk9;						// +0x09
	bool m_unkA;						// +0x0A
	VoiceManager *m_voiceManager;		// +0x0C
	SessionHelper *m_unk10;				// +0x10
	bool m_useNewSessionId;				// +0x14, name: inferred - UseOldSessionId 0x499030 stores the opposite of its argument
	int m_progress;						// +0x18, SessionProgress
	FixedArray<SessionPlayer *, 4> m_localPlayers;	// +0x1C
	FixedArray<SessionPlayer *, 8> m_players;		// +0x38
	FixedArray<SessionPlayer *, 8> m_leftPlayers;	// +0x64, name: inferred - 0x498300 puts players here that leave during a race
	bool m_raceStarted;					// +0x90
	bool m_unk91;						// +0x91
	SessionInfo m_info;					// +0x98
	FixedArray<NetworkId, 8> m_unk140;	// +0x140, 0x499390 gives these players private slots
};

extern void *g_sessionMemory;	// 0x006c3dd0, name: inferred - place of the session
extern void *g_sessionListMemory;	// 0x006c3dd4, name: inferred - place of the session list
extern Session *g_session;	// 0x006c002c

// VTABLE: FLATOUT 0x00663a68
// name: string - "SessionListClass" 0x659e18. Virtual functions are named after the script functions that call them
class SessionList
{
public:
	static const char s_className[];	// 0x00659e18
	static const luaL_reg s_functions[];	// 0x00659d80, name: inferred - passed to luaL_openlib in 0x49bcf0
	static void Register();	// 0x0049bcf0

	// name: inferred - as for Session, 0x49bca0 frees nothing
	static void *operator new(size_t size, void *memory) { return memory; }
	static void operator delete(void *memory) {}

	SessionList();	// 0x0049bc30
	virtual NetId GetNetId() = 0;
	virtual NetworkId GetSessionId() = 0;
	virtual WideString GetSessionName() = 0;
	virtual int GetTrackNum() = 0;
	virtual int GetMaxPublicSlots() = 0;
	virtual int GetMaxPrivateSlots() = 0;
	virtual int GetPublicFilledSlots() = 0;
	virtual int GetPrivateFilledSlots() = 0;
	virtual int GetNumSessions() = 0;
	virtual bool Update() = 0;
	virtual void Refresh() = 0;
	virtual bool IsRefreshCompleted() = 0;
	virtual void RefreshConnectionQuality() = 0;
	virtual bool IsRefreshConnectionQualityCompleted() = 0;
	virtual void SetParameter(const String &name, __int64 value) {}
	virtual SessionInfo GetSessionInfo() = 0;
	virtual ~SessionList();	// expanded in 0x0049bca0 and 0x0049c890

	// name: script - functions of the class for scripts
	static int SetParameter(lua_State *L);	// 0x0049c3d0
	static int GetSessionInfo(lua_State *L);	// 0x0049c5d0
	static int GetNumSessions(lua_State *L);	// 0x0049bdb0
	static int SetSessionNum(lua_State *L);	// 0x0049be10
	static int Update(lua_State *L);	// 0x0049be70
	static int Refresh(lua_State *L);	// 0x0049bec0
	static int IsRefreshCompleted(lua_State *L);	// 0x0049bf00
	static int RefreshConnectionQuality(lua_State *L);	// 0x0049bf50
	static int IsRefreshConnectionQualityCompleted(lua_State *L);	// 0x0049bf90
	static int GetSessionName(lua_State *L);	// 0x0049bfe0
	static int GetTrackNum(lua_State *L);	// 0x0049c0b0
	static int GetMaxPublicSlots(lua_State *L);	// 0x0049c110
	static int GetMaxPrivateSlots(lua_State *L);	// 0x0049c170
	static int GetPublicFilledSlots(lua_State *L);	// 0x0049c1d0
	static int GetPrivateFilledSlots(lua_State *L);	// 0x0049c230
	static int GetNetId(lua_State *L);	// 0x0049c290
	static int GetSessionId(lua_State *L);	// 0x0049c2f0
	static int JoinSession(lua_State *L);	// 0x0049c350

	int m_sessionNum;		// +0x04
};

extern SessionList *g_sessionList;	// 0x006c0030

// name: inferred - names of the global tables "NETIDMETA", "USERIDMETA" and "SESSIDMETA" (0x491240) that compare the values of a type
template <class T> class MetaTable
{
public:
	static String s_name;
};

template <class T> String MetaTable<T>::s_name;

// name: inferred - inlined in 0x49d090 and twice in 0x496b60, where the two states come from different places. The name is an argument: with it the compiler expands the function by itself
inline void SetMetaTable(lua_State *host, lua_State *L, int index, const String &name)
{
	lua_pushstring(host, name.c_str());
	lua_gettable(host, LUA_GLOBALSINDEX);
	lua_pushvalue(L, lua_gettop(host));
	lua_setmetatable(L, index);
}

// name: inferred - stores a value in a table as userdata, inlined twice in 0x496b60. The height of the stack is taken before the object is fetched from the table, so the object goes as well
template <class T> inline void SetObject(lua_State *L, int table, const String &key, const T &value)
{
	lua_pushstring(L, key.c_str());
	*(T *)lua_newuserdata(L, sizeof(T)) = value;
	lua_settable(L, table);
	lua_State *host = g_scriptHost->m_lua->m_state;
	LuaStackGuard guard(host);
	LuaValue object = LuaValue(L, table)[key.c_str()];
	SetMetaTable(host, object.m_state, object.m_index, MetaTable<T>::s_name);
}

// name: inferred - puts a copy of the value on the stack, expanded in 0x49d090. By value: the exe reads it before the call of lua_newuserdata, SetObject reads it behind
template <class T> inline void PushValue(lua_State *L, T value)
{
	*(T *)lua_newuserdata(L, sizeof(T)) = value;
}

// name: inferred - the pointer in the userdata that CheckObject or ToObject accepted
template <class T> inline T *GetObject(lua_State *L, int index)
{
	return *ToObject<T>(L, index);
}

// name: inferred - inlined in 0x49d1d0
inline void PushWideString(lua_State *L, const WideString &text)
{
	lua_pushlstring(L, (const char *)text.c_str(), (text.length() + 1) * sizeof(wchar_t));
}

// name: inferred - gives scripts a userdata with a pointer to the object, inlined in 0x498e20, 0x49d600 and 0x4a0210
template <class T> inline void PushObject(lua_State *L, T *object)
{
	*(T **)lua_newuserdata(L, sizeof(T *)) = object;
	luaL_getmetatable(L, T::s_className);
	lua_setmetatable(L, -2);
}

#endif
