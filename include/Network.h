// Network play: the thread that drives it, the sockets and the connections to other machines.
// File name: string - "Network" 0x65f1c8 is the name of the script class.
#ifndef NETWORK_H
#define NETWORK_H

#include "RingBuffer.h"
#include <windows.h>
#include <string.h>
#include <algorithm>
#include "FixedArray.h"
#include "Memory.h"
#include "NetworkMessage.h"
#include "GameString.h"
#include "LuaScript.h"
#include "PacketSocket.h"
#include "PacketStatistics.h"
#include "Settings.h"
#include "Timer.h"

// name: inferred - number of a user or of a session. Class proven: 0x498f20 and 0x4a0210 copy it through a pointer, results come through a hidden pointer
class NetworkId
{
public:
	NetworkId() {}
	explicit NetworkId(int id) { m_id = id; }
	NetworkId(const NetworkId &other) { m_id = other.m_id; }	// 0x4a0210, 0x4a07f0 and 0x4a0850 make an argument through a pointer to it
	// memcmp proven: 0x499fd0 and 0x491870 compare through the addresses of both
	bool operator==(const NetworkId &other) const { return memcmp(this, &other, sizeof(NetworkId)) == 0; }

	int m_id;		// +0x00
};

// name: string - "NetId" 0x663a54, the 28 bytes that 0x497220 reads from the script field of this name
struct NetId
{
	// Constructor proven: 0x49c350 and 0x497f30 pass on a returned NetId without another copy
	NetId() {}
	bool operator==(const NetId &other) const { return m_address == other.m_address; }
	// name: inferred - expanded in 0x496130
	bool Contains(unsigned long address, unsigned short port) const
	{
		for (int i = 0; i < 4; i++)
		{
			if (m_addresses[i] == address && m_ports[i] == port)
				return true;
		}
		return false;
	}

	int m_address;		// +0x00, name: inferred - the only part that the script operator __eq 0x491810 compares
	unsigned long m_addresses[4];	// +0x04, 0x4a3bc0 tries them one after the other
	unsigned short m_ports[4];		// +0x14
};

// Messages between machines lie in the send buffer without gaps: 0x49d490 writes an id at +2, 0x49caf0 steps by 93 bytes
#pragma pack(push, 1)

// name: inferred - a client tells the host that its player is ready, 0x49d490
struct PlayerReadyMessage : public NetworkMessage
{
	PlayerReadyMessage(const NetworkId &user, bool ready) : NetworkMessage(0x68, 5)
	{
		m_userId = user;
		m_ready = ready;
	}

	NetworkId m_userId;		// +0x02
	unsigned char m_ready;	// +0x06, 0x4985b0 makes a bool from it
};

// name: inferred - the answer of the host, 0x4985b0
struct PlayerReadyAnswerMessage : public NetworkMessage
{
	PlayerReadyAnswerMessage(const NetworkId &user, unsigned char ready) : NetworkMessage(0x69, 5)
	{
		m_userId = user;
		m_ready = ready;
	}

	NetworkId m_userId;		// +0x02
	unsigned char m_ready;	// +0x06, 0x4985b0 makes a bool from it
};

// name: inferred - the race starts, sent by the host in 0x4979a0
struct StartRaceMessage : public NetworkMessage
{
	StartRaceMessage() : NetworkMessage(0x67, 0x1A)
	{
		m_unk2 = 0;
		m_unkA = 600;
	}

	__int64 m_unk2;			// +0x02, from the object SessionHelper of the host
	unsigned short m_unkA;	// +0x0A
	SYSTEMTIME m_time;		// +0x0C
};

// name: inferred - state of a voice chat player, written by 0x4a0560 and read by 0x4a01d0
struct VoiceMessage : public NetworkMessage
{
	VoiceMessage() : NetworkMessage(0x10, 9) {}

	int m_userId;					// +0x02, a number: 0x4a01d0 makes a NetworkId of it
	unsigned char m_unk13 : 1;		// bit 0 of the byte at +0x06, VoiceManagerPlayer::m_unk13
	unsigned char m_unk11 : 1;		// bit 1 of the byte at +0x06, VoiceManagerPlayer::m_unk11
	unsigned char m_passOn : 1;		// bit 2 of the byte at +0x06, name: inferred - the host sends it to m_connection, 0x4985b0
	unsigned char m_toAll : 1;		// bit 3 of the byte at +0x06, name: inferred - or to all machines
	int m_connection;				// +0x07
};

// name: inferred - what a PlayerMessage is for, 0x499940
enum PlayerMessageAction
{
	PLAYERMESSAGE_ADD = 1,
	PLAYERMESSAGE_REMOVE,
	PLAYERMESSAGE_UPDATE
};

// name: inferred - the data of a player, written by 0x49cf00 and read by 0x49cfc0. Members are named after those of SessionPlayer
struct PlayerMessage : public NetworkMessage
{
	PlayerMessage() : NetworkMessage(0x65, 0x33) {}
	// name: inferred - the number as it lies in the message, 0x499940 passes its address on
	const NetworkId &GetUserId() const { return *(const NetworkId *)&m_userId; }

	int m_connection;				// +0x02
	int m_userId;					// +0x06, the number in a NetworkId
	unsigned char m_action : 3;		// PlayerMessageAction. Bits 0 to 2 of the byte at +0x0A
	unsigned char m_unk3D : 1;		// bit 3 of the byte at +0x0A
	unsigned char m_ready : 1;		// bit 4 of the byte at +0x0A
	unsigned char m_unk40 : 1;		// bit 5 of the byte at +0x0A
	unsigned char m_carSkin : 3;	// bits 0 to 2 of the byte at +0x0B
	unsigned char m_unk38 : 1;		// bit 3 of the byte at +0x0B
	unsigned char m_carNum;			// +0x0C
	wchar_t m_name[16];				// +0x0D
	__int64 m_points;				// +0x2D
};

// name: inferred - SessionInfo in 90 bytes, 0x4969d0 and 0x496820 convert between them. Members are named after those of SessionInfo
struct PackedSessionInfo
{
	int m_sessionId;			// +0x00, the number in a NetworkId
	NetId m_netId;				// +0x04
	wchar_t m_sessionName[16];	// +0x20
	unsigned char m_stageNr;	// +0x40
	unsigned __int64 m_oldSessionId;	// +0x41
	unsigned char m_eventType : 2;			// bits 0 to 1 of the byte at +0x49
	unsigned char m_subEventType : 4;		// bits 2 to 5 of the byte at +0x49
	unsigned char m_maxPublicSlots : 4;		// bits 0 to 3 of the byte at +0x4A
	unsigned char m_filledPublicSlots : 4;	// bits 4 to 7 of the byte at +0x4A
	unsigned char m_maxPrivateSlots : 4;	// bits 0 to 3 of the byte at +0x4B
	unsigned char m_filledPrivateSlots : 4;	// bits 4 to 7 of the byte at +0x4B
	unsigned char m_trackType : 4;			// bits 0 to 3 of the byte at +0x4C
	unsigned char m_lapsOrTimeLimit : 4;	// bits 4 to 7 of the byte at +0x4C
	unsigned char m_allowGuests : 1;		// bit 0 of the byte at +0x4D
	unsigned char m_language : 4;			// bits 1 to 4 of the byte at +0x4D
	unsigned char m_voice : 2;				// bits 5 to 6 of the byte at +0x4D
	unsigned char m_carClass : 6;			// bits 0 to 5 of the byte at +0x4E
	unsigned char m_carUpgrades : 2;		// bits 6 to 7 of the byte at +0x4E
	unsigned char m_ratedGame : 1;			// bit 0 of the byte at +0x4F
	unsigned char m_ragdollRelease : 1;		// bit 1 of the byte at +0x4F
	unsigned char m_damageLevel : 1;		// bit 2 of the byte at +0x4F
	unsigned char m_resetTimer : 2;			// bits 3 to 4 of the byte at +0x4F
	unsigned char m_simulationLevel : 1;	// bit 5 of the byte at +0x4F
	unsigned char m_minSkill : 6;			// bits 0 to 5 of the byte at +0x50
	unsigned char m_maxSkill : 6;			// bits 0 to 5 of the byte at +0x51
	__int64 m_averageSkill;		// +0x52
};

// name: inferred - the host describes its session, 0x49a1a0
struct SessionInfoMessage : public NetworkMessage
{
	SessionInfoMessage() : NetworkMessage(0x66, 0x5A) {}

	PackedSessionInfo m_info;	// +0x02
};

// name: inferred - something happened to a player during the race, sent by 0x492280 and 0x493310
struct RaceMessage : public NetworkMessage
{
	RaceMessage(unsigned char type, unsigned char subType, unsigned char player, int time) : NetworkMessage(type, subType)
	{
		m_player = player;
		m_time = time;
	}

	unsigned char m_player;	// +0x02
	int m_time;				// +0x03
};

// name: inferred - the part of CarMessage that 0x428ee0 gets, incomplete
struct CarState
{
	int m_time;					// +0x00
	unsigned char m_throttle;	// +0x04, 255 is 1, name: inferred - see 0x491d40
	unsigned char m_brake;		// +0x05
	unsigned char m_unk6;		// +0x06, Player::m_unk494
	signed char m_steering;		// +0x07, 127 is 1
	unsigned short m_rpm;		// +0x08, Engine::m_rpm
	unsigned char m_rotation[5];	// +0x0A, a PackedDirection and 16 bits for w
	unsigned char m_position[8];	// +0x0F, 24, 16 and 24 bits
	unsigned char m_speed[5];		// +0x17
	unsigned char m_angularSpeed[5];	// +0x1C, 14, 12 and 14 bits
	unsigned char m_springs[4];	// +0x21, name: inferred - how far each spring is pressed, 255 is its full length
	unsigned char m_wheelSpeeds[2];	// +0x25, of the front wheels
	unsigned char m_differentialSpeed[2];	// +0x27, 16 bits
	unsigned char m_springSpeeds[4];	// +0x29, WheelSuspension::m_springSpeed
	unsigned char m_gear : 3;			// bits 0 to 2 of the byte at +0x2D, 0 is the reverse gear
	unsigned char m_isInWorld : 1;		// bit 3 of the byte at +0x2D, name: inferred - Car::m_unk1C70
	unsigned char m_isReversing : 1;	// bit 4 of the byte at +0x2D, name: inferred - throttle and brake have changed places
	unsigned char m_unk2DBit5 : 1;		// bit 5 of the byte at +0x2D
	unsigned char m_isDriving : 1;		// bit 6 of the byte at +0x2D, name: inferred - the driver is still in the car
	unsigned char m_unk2DBit7 : 1;		// bit 7 of the byte at +0x2D
};

// name: inferred - where the car of a player was at a time, 50 bytes. NetworkPlayer keeps up to three of them (0x491bd0), incomplete
struct CarMessage : public NetworkMessage
{
	CarMessage() : NetworkMessage(0x6B, 0x30) {}

	unsigned char m_player;	// +0x02
	CarState m_state;		// +0x03
	unsigned char m_unk31[1];		// +0x31, Player::m_unk4B8 as a byte
};

// name: inferred - 0x490430 sends it when the race is loaded
struct PlayerLoadedMessage : public NetworkMessage
{
	PlayerLoadedMessage() : NetworkMessage(0x6A, 1) {}

	unsigned char m_player;	// +0x02
};

// name: inferred - the host has started the countdown, 0x490390
struct CountdownMessage : public NetworkMessage
{
	CountdownMessage() : NetworkMessage(0x6F, 4) {}

	int m_time;	// +0x02, of g_networkClock
};

// name: inferred - how a player uses the car, read by 0x491e80
struct CarInputMessage : public RaceMessage
{
	signed char m_steering;		// +0x07, 127 is 1
	unsigned char m_throttle;	// +0x08, 255 is 1
	unsigned char m_brake;		// +0x09
	unsigned char m_unkA;		// +0x0A
};

// name: inferred - the same with a number, sent by 0x492280, 0x493310 and 0x493ea0
struct RaceValueMessage : public RaceMessage
{
	RaceValueMessage(unsigned char type, unsigned char player, int time, float value) : RaceMessage(type, 9, player, time)
	{
		m_value = value;
	}

	float m_value;			// +0x07
};

// name: inferred - one bit of an array of bytes. The shift uses "index & 8" and not "index & 7".
// evidence: 0x4a4ad0 calculates the address of the byte and does not use it, 0x4a4040 keeps four bytes more on the stack than the message needs
class BitReference
{
public:
	BitReference(unsigned char *byte, unsigned char shift) : m_byte(byte), m_shift(shift) {}
	BitReference &operator=(unsigned char value)
	{
		*m_byte |= value << m_shift;
		return *this;
	}
	operator bool() const { return (*m_byte >> m_shift) & 1; }

	unsigned char *m_byte;	// +0x0
	unsigned char m_shift;	// +0x4
};

// name: inferred - sent by 0x4a4740 every 500 units of time and by 0x4a4040
struct RaceTimeMessage : public NetworkMessage
{
	RaceTimeMessage() : NetworkMessage(0x73, 0x0E) {}
	// name: inferred - expanded twice in 0x4a4740 and once in 0x4a4040, 0x4a4ad0 and 0x4a4d90
	BitReference Disconnected(int index) { return BitReference(&m_disconnected[index / 8], index & 8); }

	unsigned char m_numFrames[12];	// +0x02, lowest byte of RaceMessageNode::m_numFrames, one for each entry of RaceMessages::m_nodes
	unsigned char m_disconnected[2];	// +0x0E, bits
	unsigned char m_unk10;			// +0x10, not part of the length: 0x4a4040, 0x4a4740 and 0x4a4d90 all reserve 20 bytes for the message
};

// name: inferred - a machine is gone, read by 0x492770, 0x4936b0 and 0x494070
struct ConnectionLostMessage : public NetworkMessage
{
	ConnectionLostMessage(int connection, int time) : NetworkMessage(0x88, 8)
	{
		m_connection = connection;
		m_time = time;
	}

	int m_connection;		// +0x02
	int m_time;				// +0x06
};

// name: inferred - the numbers of the connections in the order of RaceMessages::m_nodes, sent by 0x4a3f70 at the start of a race
struct RaceStartMessage : public NetworkMessage
{
	RaceStartMessage() : NetworkMessage(0x72, 0x30) {}

	int m_connections[12];	// +0x02
};

// name: inferred - 0x4a4ad0 reads a connection from the types 0x7e and 0x7f, 0x4a4f90 sends the first one
struct ConnectionMessage : public NetworkMessage
{
	ConnectionMessage(unsigned char type, int connection) : NetworkMessage(type, 4) { m_connection = connection; }

	int m_connection;		// +0x02
};

// name: inferred - asks a machine to pass on the messages of another one from a frame on, 0x4a4f90 and 0x4a4ad0
struct RelayMessage : public NetworkMessage
{
	RelayMessage(int connection, unsigned int frame) : NetworkMessage(0x7D, 8)
	{
		m_connection = connection;
		m_frame = frame;
	}

	int m_connection;		// +0x02
	unsigned int m_frame;	// +0x06
};

enum
{
	PACKET_SIZE = 0x100,		// name: inferred - header and messages, what is sent at most
	PACKET_DATA_SIZE = 0xF2,	// name: inferred - 0x4a3040 starts a new packet when the messages do not fit
	NUM_QUEUED_PACKETS = 512	// name: inferred - the queues have room for one more, which stays empty
};

// name: inferred - a whole packet inside another one, 0x4a3200 writes it and 0x4a2af0 takes it out again
struct PacketMessage : public NetworkMessage
{
	PacketMessage() : NetworkMessage(2, 3) {}

	unsigned short m_size;	// +0x02
	char m_data[PACKET_SIZE];	// +0x04, from NetworkPacket::m_machine on
};

// name: inferred - 0x4a38e0 fills in the time just before the packet is sent
struct PingMessage : public NetworkMessage
{
	PingMessage() : NetworkMessage(9, 4) {}

	int m_time;				// +0x02
};

// name: inferred - see 0x4a38e0
struct PingAnswerMessage : public NetworkMessage
{
	PingAnswerMessage(int time, unsigned short delay, int totalTime) : NetworkMessage(10, 10)
	{
		m_totalTime = totalTime;
		m_time = time;
		m_delay = delay;
	}

	int m_time;				// +0x02, from the PingMessage
	unsigned short m_delay;	// +0x06, first a time, then the time since then
	int m_totalTime;		// +0x08, name: inferred - 0x494800 sets NetworkClock::m_totalTime after it
};

// name: inferred - tells which packet has arrived, read by 0x4a3850
struct PacketReceivedMessage : public NetworkMessage
{
	explicit PacketReceivedMessage(int packetId) : NetworkMessage(1, 4) { m_packetId = packetId; }

	int m_packetId;			// +0x02
};

// name: inferred - a client wants to take part, 0x497e40 and 0x497f30
struct JoinMessage : public NetworkMessage
{
	JoinMessage() : NetworkMessage(3, 0x2D) {}
	// name: inferred - the number as it lies in the message, 0x499390 passes its address on
	const NetworkId &GetUserId(int player) const { return *(const NetworkId *)&m_players[player]; }

	NetId m_netId;				// +0x02
	unsigned char m_numPlayers;	// +0x1E
	int m_players[4];			// +0x1F, the numbers in NetworkId
};

// name: inferred - the addresses of another client, sent by the host in 0x496130
struct NetIdMessage : public NetworkMessage
{
	NetIdMessage() : NetworkMessage(0x0D, 0x20) {}

	int m_connection;		// +0x02
	NetId m_netId;			// +0x06
};

// name: inferred - looks for sessions in the local network, 0x495290 sends it to all machines
struct SearchMessage : public NetworkMessage
{
	SearchMessage() : NetworkMessage(0x12, 0x0C) {}

	int m_version;					// +0x02, the text that g_networkVersion points to
	unsigned long m_searchId[2];	// +0x06, NetworkManager::m_searchId
};

// name: inferred - the answer to it, 0x495460
struct SearchAnswerMessage : public NetworkMessage
{
	// The numbers are set after those of m_info, 0x495460
	SearchAnswerMessage()
	{
		m_subType = 0x68;
		m_type = 0x13;
	}

	int m_version;					// +0x02
	unsigned long m_searchId[2];	// +0x06
	SessionInfoMessage m_info;		// +0x0E
};

#pragma pack(pop)

// name: inferred - a message as argument of the function that handles its type. Class proven: 0x495b70 and 0x4985b0 construct it in its place among
// the arguments through a pointer, which needs a copy constructor
template <class T> class MessagePointer
{
public:
	explicit MessagePointer(const NetworkMessage *message) { m_message = (const T *)message; }
	MessagePointer(const MessagePointer &other) { m_message = other.m_message; }
	const T *operator->() const { return m_message; }
	const T &operator*() const { return *m_message; }

	const T *m_message;		// +0x00
};

// name: inferred - where a message came from, written by 0x4a16f0 and 0x4a1910
struct MessageSender
{
	int m_connection;		// +0x00
	NetId m_netId;			// +0x04
};

// name: inferred - gets every message, NetworkManager::m_handlers. Interface proven: 0x49a2a0 calls the second function through the vtable
class MessageHandler
{
public:
	virtual void Handle(const NetworkMessage *message, const MessageSender &sender) = 0;
	virtual bool IsEqual(const MessageHandler &other) const = 0;
	virtual void *GetReceiver() const = 0;
};

// name: inferred - calls a member function of an object
// INSTANCE: FLATOUT 0x00663714 ??_7?$MemberHandler@VSession@@@@6B@
// INSTANCE: FLATOUT 0x0049a240 ?Handle@?$MemberHandler@VSession@@@@UAEXPBUNetworkMessage@@ABUMessageSender@@@Z
// INSTANCE: FLATOUT 0x0049a250 ?IsEqual@?$MemberHandler@VSession@@@@UBE_NABVMessageHandler@@@Z
// INSTANCE: FLATOUT 0x0049a290 ?GetReceiver@?$MemberHandler@VSession@@@@UBEPAXXZ
template <class T> class MemberHandler : public MessageHandler
{
public:
	typedef void (T::*Function)(const NetworkMessage *message, const MessageSender &sender);

	MemberHandler(T *object, Function function)
	{
		m_function = function;
		m_object = object;
	}
	virtual void Handle(const NetworkMessage *message, const MessageSender &sender) { (m_object->*m_function)(message, sender); }
	virtual bool IsEqual(const MessageHandler &other) const
	{
		if (m_object != other.GetReceiver() || m_function != ((const MemberHandler &)other).m_function)
			return false;
		return true;
	}
	virtual void *GetReceiver() const { return m_object; }

	Function m_function;	// +0x08
	T *m_object;			// +0x10
};

// INSTANCE: FLATOUT 0x0044a7e0 ??_GLockedObject@@UAEPAXI@Z
// name: inferred - base of objects that several threads use. Class proven: NetworkTransport 0x4a1160 and NetworkClock 0x494650 first get the
// vtable 0x660590 and initialize the critical section behind it
// VTABLE: FLATOUT 0x00660590
class LockedObject
{
public:
	LockedObject() { InitializeCriticalSection(&m_lock); }
	virtual ~LockedObject() { DeleteCriticalSection(&m_lock); }

	CRITICAL_SECTION m_lock;	// +0x04
};

// name: inferred - average of the last N values that keeps the rest of the division, expanded in 0x494650 and 0x494800
template <int N> class TimeAverage
{
public:
	TimeAverage()
	{
		m_waitUntilFull = true;
		m_index = 0;
		m_rest = 0;
		m_sum = 0;
		m_average = 0;
		m_count = 0;
		for (int i = 0; i < N; i++)
			m_values[i] = 0;
	}
	// evidence: 0x494800 clears the values as one block with a zero of its own, the constructor 0x494650 with the zero that it has for all members
	void Clear()
	{
		m_index = 0;
		m_rest = 0;
		m_sum = 0;
		m_average = 0;
		m_count = 0;
		memset(m_values, 0, sizeof(m_values));
	}
	void Add(int value)
	{
		m_sum = m_sum - m_values[m_index] + value;
		m_values[m_index] = value;
		m_index = (m_index + 1) % N;
		int sum = m_sum + m_rest;
		m_average = sum / N;
		m_rest = sum % N;
		m_count++;
	}
	int GetAverage() const { return m_count <= N && m_waitUntilFull ? 0 : m_average; }

	int m_values[N];		// +0x00
	int m_sum;				// +0x14
	int m_rest;				// +0x18
	int m_index;			// +0x1C
	int m_average;			// +0x20
	bool m_waitUntilFull;	// +0x24
	unsigned int m_count;	// +0x28
};

// name: inferred - the time that the network threads use, 0x4915c0 and 0x4a1160
// INSTANCE: FLATOUT 0x00494730 ??_GNetworkClock@@UAEPAXI@Z
// VTABLE: FLATOUT 0x00663704
class NetworkClock : public LockedObject
{
public:
	NetworkClock();		// 0x00494650
	void Synchronize(const PingAnswerMessage *message);	// 0x00494800
	int GetSmallestDelay(int count) const;	// 0x004949d0

	void Update()
	{
		EnterCriticalSection(&m_lock);
		m_timer.Update();
		m_totalTime += m_timer.m_frameTime;
		LeaveCriticalSection(&m_lock);
	}
	int GetTime() const { return m_timer.m_time; }
	unsigned int GetTotalTime() const { return m_totalTime; }

	Timer m_timer;				// +0x20
	unsigned int m_totalTime;	// +0x40, name: inferred - sum of the times between two calls of Update
	bool m_synchronized;		// +0x44, name: inferred - more than 25 small corrections in a row
	RingBuffer<int, 64> m_delays;	// +0x48, name: inferred - how long messages were on the way to the host and back
	TimeAverage<5> m_corrections;	// +0x16C, name: inferred - differences to the time of the host
	int m_limitCountdown;		// +0x198, name: inferred - m_delayLimit is set again when it is 0
	int m_delayLimit;			// +0x19C, name: inferred - half of the messages are faster, the others are not used
	int m_numSmallCorrections;	// +0x1A0
};

extern NetworkClock g_networkClock;	// 0x006c3dd8
extern bool g_firewallChecked;		// 0x006c0034, name: inferred - only the first NetworkManager minimizes the window
extern NetId g_unk6B3260;			// 0x006b3260, only cleared by the constructor of NetworkManager

// name: inferred - follows the time of g_networkClock, 0x452470 has one among its variables
class NetworkTimer
{
public:
	// name: inferred - expanded in 0x452470
	NetworkTimer()
	{
		g_networkClock.Update();
		m_time = m_unk0 = g_networkClock.GetTotalTime();
		m_frameTime = 0;
		m_frameSeconds = 0.0f;
		m_unk10 = 0;
	}
	void Update();			// 0x00494780

	int m_unk0;				// +0x00
	unsigned int m_time;	// +0x04
	unsigned int m_frameTime;	// +0x08
	float m_frameSeconds;	// +0x0C
	int m_unk10;			// +0x10
};

extern MemoryPool g_connectionPool;		// 0x00694d5c, name: inferred - 0x4a1ac0 takes the memory of a connection from it
extern MemoryPool g_packetPool;			// 0x00694d74
extern LockedObject g_packetLock;		// 0x00694d8c, the initializer 0x62f3f0 sets up its lock, 0x630220 removes it at the end

#pragma pack(push, 1)
// name: inferred - what is sent of a NetworkPacket before the messages, 14 bytes in 0x4a5630
struct PacketHeader
{
	int m_machine;					// +0x00, name: inferred - NetId::m_address of the sender
	int m_version;					// +0x04, name: inferred - g_networkVersion, other packets are thrown away
	unsigned int m_reliable : 1;	// bit 0 of the word at +0x08
	unsigned int m_relay : 1;		// bit 1, name: inferred - the receiver shall pass it on to m_connection
	unsigned int m_relayed : 1;		// bit 2, name: inferred - it was passed on and comes from m_connection
	unsigned int m_rate : 3;		// bits 3 to 5, SendRate::m_rate
	unsigned int m_unk10 : 8;		// bits 6 to 13, SendRateList::m_unk48
	unsigned int m_unk11 : 1;		// bit 14, SendRate::m_unk20
	unsigned int m_sequence : 8;	// bits 15 to 22 of the word at +0x08, the lowest byte of m_id
	unsigned int m_number : 8;		// bits 23 to 30, name: inferred - lowest byte of the number of all packets, NetworkConnection::m_nextNumber
	unsigned int m_unk13 : 1;		// bit 31
	unsigned short m_connection;	// +0x0C, see m_relay
};
#pragma pack(pop)

// name: inferred - messages for one or more machines, 0x110 bytes from their own pool
class NetworkPacket
{
public:
	static NetworkPacket *Create();							// 0x004a1060
	static NetworkPacket *Create(int id, bool reliable);	// 0x004a2430
	// name: inferred - expanded twice in 0x4a3200
	void AddReference()
	{
		EnterCriticalSection(&g_packetLock.m_lock);
		m_numReferences++;
		LeaveCriticalSection(&g_packetLock.m_lock);
	}
	// name: inferred - expanded in 0x4a3040 and 0x4a3200
	bool Write(const NetworkMessage *message)
	{
		if (message->GetSize() > PACKET_DATA_SIZE - m_writePosition)
			return false;
		memcpy(&m_data[m_writePosition], message, message->GetSize());
		m_writePosition += message->GetSize();
		m_size = m_writePosition;
		return true;
	}
	static void Destroy(NetworkPacket *packet);				// 0x004a1120
	void Release();											// 0x004a10e0
	void SetTime(int time);									// 0x004a38e0

	// name: inferred - expanded in 0x4a16f0. In a packet that has arrived the first member is a second position to read from
	NetworkMessage *GetNextUnreadMessage()
	{
		if (m_writePosition < m_size)
		{
			NetworkMessage *message = (NetworkMessage *)&m_data[m_writePosition];
			m_writePosition += message->m_subType + 2;
			return message;
		}
		return NULL;
	}
	// name: inferred - these two are expanded in 0x4a2f50 and 0x4a38e0
	void Rewind() { m_position = 0; }
	NetworkMessage *GetNextMessage()
	{
		if (m_position < m_size)
		{
			NetworkMessage *message = (NetworkMessage *)&m_data[m_position];
			m_position += message->m_subType + 2;
			return message;
		}
		return NULL;
	}

	// name: inferred - expanded in 0x4a1540 and 0x4a3200: they store the word at +0x10 after each bit that changes, Create 0x4a2430 with the member itself only once
	PacketHeader *GetHeader() { return &m_header; }

	unsigned short m_writePosition;	// +0x00, end of the messages when they are written
	unsigned short m_position;		// +0x02, next message to read
	unsigned short m_size;			// +0x04, of all messages
	unsigned short m_voiceSize;		// +0x06, name: inferred - bytes behind the messages, from the voice manager in 0x4a1e20
	PacketHeader m_header;			// +0x08, sent in front of m_data
	char m_data[PACKET_DATA_SIZE];	// +0x16
	int m_numReferences;			// +0x108
	int m_id;						// +0x10C
};

extern const char *g_networkVersion;	// 0x0068bdd4, "FO02". name: inferred - 0x4a5630 puts it in every packet, 0x4a1540 compares it
extern int g_machineId;					// 0x006c003c, name: inferred - random or from the password on the command line, 0x4a0980


// name: inferred - packets that must be read in the order of their numbers, 0x814 bytes
class PacketWindow
{
public:
	PacketWindow();		// 0x004a3cb0
	~PacketWindow();	// 0x004a3d00
	// name: inferred - results of Add
	enum { ADD_OLD, ADD_TOO_EARLY, ADD_TWICE, ADD_DONE };
	int Add(unsigned int id, NetworkPacket *packet);	// 0x004a3d60

	NetworkPacket *GetFirst() const { return m_packets[m_first]; }
	void RemoveFirst()
	{
		NetworkPacket *&first = m_packets[m_first];
		if (first)
		{
			first = NULL;
			m_first++;
			if (m_first == NUM_QUEUED_PACKETS)
				m_first = 0;
			m_nextId++;
		}
	}

	FixedArray<NetworkPacket *, NUM_QUEUED_PACKETS> m_packets;	// +0x000, NULL for one that did not arrive yet
	int m_first;		// +0x80C
	int m_nextId;		// +0x810
};

class CarMessageBuffer;
class NetworkConnection;
class NetworkTransport;
class RaceMessages;

extern Heap g_raceMessageHeap;	// 0x00694da8, name: inferred - copies of the messages, the lists of them and ReceivedMessage

// name: inferred - entry of the list RaceMessages::m_received
struct ReceivedMessage
{
	static void *operator new(size_t size) { return g_raceMessageHeap.Alloc(size); }
	static void operator delete(void *memory, size_t size) { g_raceMessageHeap.Free(memory, size); }

	NetworkMessage *m_message;	// +0x00
	int m_order;				// +0x04, name: inferred - counts the messages of one machine in one frame, 0x4a41b0
};

// name: inferred - the messages between two messages 0x73
class RaceMessageFrame
{
public:
	RaceMessageFrame()
	{
		m_count = 0;
		m_position = 0;
		m_sendPosition = 0;
		m_messages = NULL;
	}
	~RaceMessageFrame() { Clear(); }

	void Add(NetworkMessage *message);	// 0x004a52f0
	void Clear();						// 0x004a5290
	// name: inferred - expanded twice in 0x4a41b0
	NetworkMessage *GetNext()
	{
		if (m_position < m_count)
			return m_messages[m_position++];
		return NULL;
	}
	// name: inferred - expanded in 0x4a5210
	NetworkMessage *GetNextToSend()
	{
		if (m_sendPosition < m_count)
			return m_messages[++m_sendPosition];
		return NULL;
	}

	NetworkMessage **m_messages;	// +0x00, grows by 8
	int m_count;					// +0x04
	int m_position;					// +0x08, next one for this machine
	int m_sendPosition;				// +0x0C, last one that was sent to another machine
};

// name: inferred - the last 64 frames, vtable 0x663f24
// VTABLE: FLATOUT 0x00663f24
class RaceMessageQueue
{
public:
	enum { NUM_FRAMES = 64 };

	RaceMessageQueue();				// 0x004a50a0
	virtual ~RaceMessageQueue();	// 0x004a5110

	bool Add(const NetworkMessage *message);	// 0x004a5160
	NetworkMessage *GetNextToSend();			// 0x004a5210
	// name: inferred - expanded in the constructor, the destructor, 0x4a49c0 and 0x4a4a50
	void Clear()
	{
		m_writeFrame = 0;
		m_sendFrame = 0;
		for (int i = 0; i < NUM_FRAMES; i++)
			m_frames[i].Clear();
	}
	// name: inferred - expanded twice in 0x4a41b0
	NetworkMessage *GetNext(int frame)
	{
		if (frame >= m_writeFrame)
			return NULL;
		return m_frames[frame % NUM_FRAMES].GetNext();
	}
	void ClearWriteFrame() { m_frames[m_writeFrame % NUM_FRAMES].Clear(); }
	// name: inferred - expanded in 0x4a4d90 and 0x4a5210
	void SetSendFrame(int frame)
	{
		m_sendFrame = frame;
		m_frames[frame % NUM_FRAMES].m_sendPosition = 0;
	}

	RaceMessageFrame m_frames[NUM_FRAMES];	// +0x004
	int m_writeFrame;						// +0x404
	int m_sendFrame;						// +0x408
};

// name: inferred - number of a frame.
// evidence: 0x4a4d90 compares and counts through the address of the number (lea, cmp [eax], inc [eax]), other members are read directly
class FrameNumber
{
public:
	FrameNumber() {}
	FrameNumber(unsigned int number) : m_number(number) {}
	// evidence: 0x4a41b0 copies a RaceNodeState number by number: the flag (one byte) is read through the address of the source, not as part of a dword
	FrameNumber(const FrameNumber &other) : m_number(other.m_number) {}
	operator unsigned int() const { return m_number; }
	FrameNumber &operator++()
	{
		m_number++;
		return *this;
	}
	// name: inferred - compares the lowest byte like Unwrap, expanded in 0x4a2c20
	bool IsOlder(unsigned char low) const
	{
		if (!(low & 0x80) && (m_number & 0x80))
			return true;
		return (m_number & 0xFF) < low;
	}
	void Unwrap(unsigned char low);		// 0x004a23e0

	unsigned int m_number;	// +0x0
};

// FUNCTION: FLATOUT 0x004a23e0
// name: inferred - replaces the lowest byte of the number and corrects the rest when the byte went past its end.
// Inline: 0x4a2c20 does not rely on eax, which this function leaves alone
inline void FrameNumber::Unwrap(unsigned char low)
{
	if (low < 0x40 && (m_number & 0xFF) >= 0x80)
		m_number += 0xFF;
	else if (low >= 0x80 && (m_number & 0xFF) < 0x40)
		m_number -= 0xFF;
	m_number &= ~0xFF;
	m_number |= low;
}

// name: inferred - a machine that wants the messages of another one, see RelayMessage
struct RaceMessageReceiver
{
	RaceMessageReceiver() {}
	RaceMessageReceiver(int connection, unsigned int frame) : m_connection(connection), m_frame(frame) {}
	bool operator==(int connection) const { return m_connection == connection; }

	int m_connection;		// +0x00
	FrameNumber m_frame;	// +0x04, next one to send
};

// name: inferred - what a machine knows about another one, from the message 0x73
struct RaceNodeState
{
	RaceNodeState() { m_frame = 0; }

	FrameNumber m_frame;	// +0x00
	bool m_disconnected;	// +0x04
};

// name: inferred - takes the messages about the race, one for this machine and one for each other one, vtable 0x663f2c
// VTABLE: FLATOUT 0x00663f2c
class RaceMessageNode
{
public:
	RaceMessageNode();			// 0x004a4860
	RaceMessageNode(RaceMessages *messages, NetworkConnection *connection);	// 0x004a4920
	virtual ~RaceMessageNode();

	void Start();				// 0x004a49c0
	void Stop();				// 0x004a4a50
	void Receive(const NetworkMessage *message, int connection, bool forwarded);	// 0x004a4ad0
	void SendToReceivers();		// 0x004a4d90
	void SetRelay(int connection);	// 0x004a4f90
	bool IsDisconnected() const;	// expanded in 0x4a4740, 0x4a41b0 and 0x4a4d90
	// name: inferred - expanded in 0x4a3dc0 and 0x4a4920
	void AddTo(RaceMessages *messages);
	int GetConnectionId() const;	// expanded in 0x4a3f70 and 0x4a41b0

	// name: inferred - expanded twice in 0x4a4ad0
	RaceMessageReceiver *FindReceiver(int connection) const { return m_receivers.Find(connection); }

	RaceMessageQueue m_queue;		// +0x004
	NetworkConnection *m_connection;	// +0x410, NULL for this machine
	RaceMessages *m_messages;		// +0x414
	bool m_active;					// +0x418, name: inferred - between Start and Stop
	bool m_lost;					// +0x419, name: inferred - no machine can reach this one any more, 0x4a41b0
	bool m_lostSent;				// +0x41A, name: inferred - the message about it is in the queue, 0x4a4d90
	int m_forwardTo;				// +0x41C, name: inferred - connection whose node gets the messages, -1 for none, 0x4a4ad0
	FixedArray<RaceMessageReceiver, 12> m_receivers;	// +0x420
	int m_relay;					// +0x48C, name: inferred - connection that passes on the messages, -1 for none, 0x4a4f90
	bool m_unk490;					// +0x490
	int m_lostTime;					// +0x494, -1 before
	FrameNumber m_numFrames;		// +0x498, name: inferred - counts the messages 0x73, 0x4a4ad0
	RaceNodeState m_states[12];		// +0x49C, one for each entry of RaceMessages::m_nodes
	int m_connections[12];			// +0x4FC, from RaceStartMessage
	bool m_unk52C;					// +0x52C, set by the message 0x75
	bool m_unk52D;					// +0x52D, set by the message 0x76
	int m_unk530;					// +0x530, m_numFrames when the message 0x76 came
};

class SendRateList;

// name: inferred - how often a connection sends packets, 0x4a2c20 takes a number of a table at 0x659f70
struct SendRate
{
	SendRate(SendRateList *list, bool add);
	~SendRate();
	// name: inferred - expanded in 0x4a3200
	bool TakeReady()
	{
		bool ready = m_ready;
		m_ready = false;
		return ready;
	}

	int m_rate;				// +0x00, index
	bool m_ready;			// +0x04, name: inferred - set by 0x494b30 when a packet may be sent
	int m_nextTime;			// +0x08, name: inferred - of the next packet, 0x494b30
	int m_time;				// +0x0C
	int m_unk10;			// +0x10
	SendRateList *m_list;	// +0x14
	int m_unk18;			// +0x18
	int m_unk1C;			// +0x1C
	bool m_unk20;			// +0x20
};

// name: inferred - the rates of all connections, updated by 0x494b30
class SendRateList
{
public:
	SendRateList()
	{
		m_started = false;
		m_time = -10000;
		m_unk44 = 999999;
		m_unk48 = 999999;
		m_unk4C = false;
	}
	void Update(int time);	// 0x00494b30
	void Start(int time);	// 0x00494bb0
	void Add(SendRate *rate)
	{
		m_rates.Add(rate);
		m_started = false;
	}
	// name: inferred - expanded in 0x4a26e0
	void Remove(SendRate *rate)
	{
		SendRate **position = m_rates.Find(rate);
		if (position != m_rates.GetEnd())
		{
			m_rates.Remove(position);
			m_started = false;
		}
	}

	FixedArray<SendRate *, 12> m_rates;	// +0x00
	bool m_started;			// +0x3C, name: inferred - 0x494bb0 sets it, a change of the list clears it
	int m_time;				// +0x40
	int m_unk44;			// +0x44
	int m_unk48;			// +0x48
	bool m_unk4C;			// +0x4C
};

// name: inferred - a packet that was sent and is not confirmed yet
struct SentPacket
{
	SentPacket() {}
	SentPacket(int time, unsigned char numTries, NetworkPacket *packet) : m_time(time), m_numTries(numTries), m_packet(packet) {}

	int m_time;				// +0x00, name: inferred - until it is sent again, 0x4a14d0 counts down
	unsigned char m_numTries;	// +0x04, name: inferred - after more than 5 the connection is given up, 0x4a3200
	NetworkPacket *m_packet;	// +0x08
};

// name: inferred - address and port that a connection sends to; always read and set together, and the constructor 0x4a24d0 clears them as one object
struct MachineAddress
{
	MachineAddress() : m_address(0), m_port(0) {}

	unsigned long m_address;	// +0x00
	int m_port;					// +0x04
};

// name: inferred - one other machine, vtable 0x663f20
// VTABLE: FLATOUT 0x00663f20
// INSTANCE: FLATOUT 0x004a26c0 ??_GNetworkConnection@@UAEPAXI@Z
class NetworkConnection
{
public:
	NetworkConnection(const NetId &netId, int id, NetworkTransport *transport, bool disconnect);	// 0x004a24d0
	virtual ~NetworkConnection();				// 0x004a26e0

	static void Destroy(NetworkConnection *connection)
	{
		if (connection)
		{
			connection->~NetworkConnection();
			g_connectionPool.Free(connection);
		}
	}

	NetworkPacket *GetNextPacket();				// 0x004a2f50
	void Send(const NetworkMessage *message, int reliable);	// 0x004a3040
	void ReadPacket(NetworkPacket *packet, FixedArray<NetworkPacket *, 512> *packets);	// 0x004a2af0
	void Receive(NetworkPacket *packet, const sockaddr_in *address);	// 0x004a2c20
	void RemoveCarMessage(CarMessageBuffer *message);	// 0x004a31c0
	NetworkPacket *GetPacketToSend(int time);	// 0x004a3200
	// name: inferred - expanded in 0x4a14d0
	void AddTime(int elapsed)
	{
		m_unk3904 += elapsed;
		m_unk3900 = elapsed;
		for (SentPacket *sent = m_sent.m_begin; sent != m_sent.m_end; sent++)
			sent->m_time -= elapsed;
	}
	// name: inferred - expanded in 0x4a1540, which compares and stores the same copy of the number
	int GetId() const { return m_id; }
	// name: inferred - expanded twice in 0x4a1e20
	sockaddr_in GetAddress() const
	{
		sockaddr_in address;
		address.sin_family = AF_INET;
		address.sin_port = m_address.m_port;
		address.sin_addr.s_addr = m_address.m_address;
		return address;
	}
	void Confirm(const PacketReceivedMessage *message);	// 0x004a3850
	void SortAddresses();						// 0x004a39c0
	void UseNextAddress();						// 0x004a3bc0
	void UseOtherConnection();					// 0x004a3c10

	int m_id;						// +0x04
	NetId m_netId;					// +0x08
	NetworkTransport *m_transport;	// +0x24
	MachineAddress m_address;		// +0x28
	FixedArray<CarMessageBuffer *, 8> m_carMessages;	// +0x30, name: inferred - of the players here, 0x48fe40 adds them
	int m_nextUnreliableId;			// +0x5C
	int m_nextReliableId;			// +0x60
	FrameNumber m_receivedReliableId;	// +0x64, name: inferred - NetworkPacket::m_id of the last one that was reliable, 0x4a2c20
	unsigned int m_nextNumber;		// +0x68, name: inferred - counts all packets that are sent, 0x4a3200
	FrameNumber m_receivedNumber;	// +0x6C, name: inferred - NetworkPacket::m_number of the last one, 0x4a2c20
	RingBuffer<NetworkPacket *, NUM_QUEUED_PACKETS> m_received;		// +0x70
	PacketWindow m_receivedReliable;									// +0x894
	RingBuffer<NetworkPacket *, NUM_QUEUED_PACKETS> m_unreliable;		// +0x10A8, to be sent
	RingBuffer<NetworkPacket *, NUM_QUEUED_PACKETS> m_reliable;		// +0x18CC, to be sent
	FixedArray<SentPacket, 512> m_sent;	// +0x20F0
	bool m_disconnect;				// +0x38FC, name: inferred - set for all connections by 0x495370
	bool m_unk38FD;					// +0x38FD, only then other messages than 9 and 11 may be sent
	bool m_unk38FE;					// +0x38FE
	int m_unk3900;					// +0x3900
	unsigned int m_unk3904;			// +0x3904
	int m_unk3908;					// +0x3908
	int m_otherConnection;			// +0x390C, name: inferred - the one whose address was used last by 0x4a3c10
	SendRate m_sendRate;			// +0x3910
	PacketStatistics m_statistics;	// +0x3934
	RaceMessageNode m_raceNode;		// +0x3C60
	bool m_unk4194;					// +0x4194
	int m_unk4198;					// +0x4198
	int m_addressIndex;				// +0x419C
};

inline SendRate::SendRate(SendRateList *list, bool add)
{
	m_rate = 2;
	m_nextTime = -10000;
	m_time = -10000;
	m_unk18 = 0;
	m_unk1C = 999999;
	m_ready = false;
	m_list = list;
	m_unk20 = false;
	if (add)
		m_list->Add(this);
}

inline SendRate::~SendRate() { m_list->Remove(this); }

inline bool RaceMessageNode::IsDisconnected() const { return m_connection ? m_connection->m_disconnect : false; }

extern FixedArray<int, 8> g_unk694D30;	// 0x00694d30

// name: inferred - the messages about the running race, 0x4a4040 puts it back to the start, vtable 0x663f28
// VTABLE: FLATOUT 0x00663f28
class RaceMessages
{
public:
	explicit RaceMessages(NetworkTransport *transport);	// 0x004a3dc0
	virtual ~RaceMessages();	// 0x004a3e60

	void Start();				// 0x004a3f70
	void Stop();				// 0x004a4040
	void SendUnk75();			// 0x004a4150
	void Update(int time);		// 0x004a41b0
	void RemoveNode(RaceMessageNode *node);	// 0x004a4640
	int FindNode(int connection) const;		// 0x004a4690
	static int Compare(const void *a, const void *b);	// 0x004a46e0

	// name: inferred - expanded in 0x496560, 0x492770, 0x4936b0 and 0x494070. Takes the last one of the list
	NetworkMessage *GetNext()
	{
		m_current = NULL;
		if (!m_received.IsEmpty())
		{
			ReceivedMessage *received = m_received.m_end[-1];
			m_current = received->m_message;
			delete received;
			m_received.RemoveLast();
		}
		return m_current;
	}

	// name: inferred - expanded in 0x496510 and 0x4a4740. To the other machines and to this one
	void Send(const NetworkMessage *message);
	void SetTime(int time);		// 0x004a4740, name: inferred - sends the message 0x73 each time another 500 units have passed

	FixedArray<RaceMessageNode *, 13> m_nodes;	// +0x0004, this machine and up to 12 others
	RaceMessageNode m_unk44;	// +0x0044
	char m_pad578[0x14D0];		// +0x0578
	NetworkMessage *m_current;	// +0x1A48
	int m_time;					// +0x1A4C
	bool m_unk1A50;				// +0x1A50
	int m_frame;				// +0x1A54, name: inferred - the next one to take from the queues, 0x4a41b0
	FixedArray<ReceivedMessage *, 64> m_received;	// +0x1A58
	NetworkTransport *m_transport;	// +0x1B64, name: inferred - 0x496510 sends through it
	bool m_unk1B68;				// +0x1B68
	bool m_unk1B69;				// +0x1B69
};

// name: inferred - a packet and where it came from
struct ReceivedPacket
{
	int m_connection;			// +0x00, -1 for a connection that was removed
	NetId m_netId;				// +0x04
	NetworkPacket *m_packet;	// +0x20
};

// name: inferred - a UDP socket. Class proven: 0x495080 ends the use of Winsock once for each of the two in NetworkManager
class Socket
{
public:
	Socket() { Startup(); }
	static void Startup();		// 0x004a0980
	~Socket()
	{
		Close();
		if (s_numSockets == 1)
			WSACleanup();
		s_numSockets--;
	}

	// name: inferred - expanded in 0x494c00
	void Open(bool broadcast)
	{
		m_socket = socket(AF_INET, SOCK_DGRAM, 0);
		if (broadcast && m_socket != INVALID_SOCKET)
		{
			int value = 1;
			setsockopt(m_socket, SOL_SOCKET, SO_BROADCAST, (const char *)&value, sizeof(value));
		}
	}
	bool Bind(sockaddr_in address) { return bind(m_socket, (const sockaddr *)&address, sizeof(address)) != SOCKET_ERROR; }
	// name: inferred - expanded in 0x495080
	void Close()
	{
		if (m_socket != INVALID_SOCKET && closesocket(m_socket) != SOCKET_ERROR)
			m_socket = INVALID_SOCKET;
	}
	bool SendTo(const void *data, int size, const sockaddr_in &address);	// 0x004a0b70
	bool Select(bool *readable, bool *writable, bool *failed, unsigned int time);	// 0x004a0ba0
	int ReceiveFrom(void *data, int size, sockaddr_in *address)
	{
		int addressSize = sizeof(*address);
		int received = recvfrom(m_socket, (char *)data, size, 0, (sockaddr *)address, &addressSize);
		WSAGetLastError();
		return received;
	}

	static int s_numSockets;	// 0x006c0038

	SOCKET m_socket;	// +0x00
};

// name: inferred - address of this machine, expanded twice in 0x494c00
inline sockaddr_in GetLocalAddress(unsigned short port)
{
	sockaddr_in address;
	address.sin_family = AF_INET;
	address.sin_port = port;
	address.sin_addr.s_addr = INADDR_ANY;
	memset(address.sin_zero, 0, sizeof(address.sin_zero));
	return address;
}
sockaddr_in GetBroadcastAddress(unsigned short port);	// 0x004a0d20

// name: inferred - a packet that another machine wants to have passed on
struct RelayedPacket
{
	RelayedPacket() {}
	RelayedPacket(int connection, NetworkPacket *packet) : m_connection(connection), m_packet(packet) {}
	// evidence: 0x4a1540 puts both members into the array from registers, 0x4a1e20 reads them one after the other
	RelayedPacket(const RelayedPacket &other) : m_connection(other.m_connection), m_packet(other.m_packet) {}

	int m_connection;			// +0x00
	NetworkPacket *m_packet;	// +0x04
};

// name: inferred - a packet as it came from the socket
struct ReceivedData
{
	ReceivedData() {}
	ReceivedData(NetworkPacket *packet, const sockaddr_in &address, DWORD size) : m_packet(packet), m_address(address), m_size(size) {}

	NetworkPacket *m_packet;	// +0x00
	sockaddr_in m_address;		// +0x04
	DWORD m_size;				// +0x14
};

// name: inferred - owns the connections, 0x4a1160
// VTABLE: FLATOUT 0x00663f1c
// INSTANCE: FLATOUT 0x004a1300 ??_GNetworkTransport@@UAEPAXI@Z
class NetworkTransport : public LockedObject
{
public:

	void AddTime(int elapsed);	// 0x004a14d0
	void Receive(NetworkPacket *packet, const sockaddr_in *address);	// 0x004a1540
	NetworkTransport();				// 0x004a1160
	~NetworkTransport();	// 0x004a1320

	NetworkMessage *GetNextMessage(MessageSender *sender);		// 0x004a16f0
	NetworkMessage *GetNextNewMessage(MessageSender *sender);	// 0x004a1910
	void SendPackets();		// 0x004a1e20
	void Send(int connection, const NetworkMessage *message, int reliable);	// 0x004a19b0
	void SendToAll(const FixedArray<int, 8> &excluded, const NetworkMessage *message, int reliable);	// 0x004a1a00
	void Disconnect(int connection);	// 0x004a1b40
	bool IsDisconnected(int connection) const;	// 0x004a1b90
	void RemoveCarMessage(int connection, CarMessageBuffer *message);	// 0x004a1a70
	// name: inferred - expanded in 0x48fe40
	void AddCarMessage(int connection, CarMessageBuffer *message)
	{
		int index = FindConnection(connection);
		if (index >= 0)
			m_connections[index]->m_carMessages.Add(message);
	}
	int AddConnection(const NetId &netId, int id, bool disconnect);	// 0x004a1ac0
	bool GetUnk38FD(int connection) const;		// 0x004a1be0
	int FindNetId(const NetId &netId) const;	// 0x004a1c70
	// name: inferred - expanded in 0x4a1540
	NetworkConnection **FindMachine(const NetId &netId)
	{
		NetworkConnection **end = m_connections.m_end;
		for (NetworkConnection **position = m_connections.m_begin; position != end; position++)
			if ((*position)->m_netId == netId)
				return position;
		return end;
	}
	void CollectPackets();						// 0x004a1cc0
	// name: inferred - expanded twice in 0x4a1cc0
	void AddPacket(int connection, const NetId &netId, NetworkPacket *packet)
	{
		ReceivedPacket &received = *m_packets.m_last;
		received.m_connection = connection;
		received.m_netId = netId;
		received.m_packet = packet;
		m_packets.Grow();
	}
	int GetUnk3908(int connection) const;		// 0x004a2390

	int FindConnection(int connection) const;	// 0x004a1c30

	static int s_lastConnection;	// 0x006c5290, name: inferred - the one that sent last, 0x4a1e20

	FixedArray<NetworkConnection *, 12> m_connections;	// +0x1C
	FixedArray<NetworkConnection *, 12> m_removed;	// +0x58, name: inferred - 0x4a1cc0 empties their queues and deletes them
	int m_nextId;			// +0x94
	int m_elapsed;			// +0x98
	RingBuffer<ReceivedPacket, 512> m_packets;	// +0x9C
	FixedArray<RelayedPacket, 512> m_relayed;	// +0x48E0
	RingBufferIterator<ReceivedPacket, 512> m_nextPacket;	// +0x58EC
	PacketSocket m_packetSocket;	// +0x58F4
	int m_time;				// +0x5AC4
	HANDLE m_sendEvent;		// +0x5AC8, name: inferred - set in 0x490430 after the messages of a frame
	SendRateList m_sendRates;	// +0x5ACC
	RaceMessages m_raceMessages;	// +0x5B1C
	FixedArray<ReceivedData, 512> m_received;	// +0x7688
	bool m_unkA694;			// +0xA694, off during a race: 0x4965c0 clears it and 0x496630 sets it
	Socket *m_socket;		// +0xA698, that of NetworkManager
};

// name: inferred - expanded in the deleting destructor 0x4a48e0, 0x4a26e0 and 0x4a3e60
inline RaceMessageNode::~RaceMessageNode()
{
	m_messages->RemoveNode(this);
}

inline void RaceMessageNode::AddTo(RaceMessages *messages)
{
	m_messages = messages;
	m_messages->m_nodes.Add(this);
}

inline int RaceMessageNode::GetConnectionId() const { return m_connection->m_id; }

inline void RaceMessages::Send(const NetworkMessage *message)
{
	m_transport->SendToAll(g_unk694D30, message, 1);
	m_unk44.Receive(message, -1, false);
}

// name: inferred - NetworkManager::m_transport. A class of its own: 0x49ce40, 0x49cea0, 0x4a4150 and 0x4a4f90 take its address and read the pointer
// again after they have entered the lock, which only an inline function of the pointer explains
class NetworkTransportPointer
{
public:
	void Lock() { EnterCriticalSection(&m_transport->m_lock); }
	void Unlock() { LeaveCriticalSection(&m_transport->m_lock); }
	NetworkTransport *operator->() const { return m_transport; }
	operator NetworkTransport *() const { return m_transport; }

	NetworkTransport *m_transport;	// +0x00
};

// name: inferred - holds the lock of the transport while in scope, expanded in 0x4580d0, 0x498300, 0x49ce40, 0x49cea0, 0x49d490 and 0x4a3f70..0x4a4f90
class NetworkLock
{
public:
	explicit NetworkLock(NetworkTransportPointer &pointer) : m_pointer(pointer) { m_pointer.Lock(); }
	~NetworkLock() { LeaveCriticalSection(&m_pointer.m_transport->m_lock); }
	NetworkTransport *operator->() const { return m_pointer.m_transport; }

	NetworkTransportPointer &m_pointer;	// its only member, NetworkManager::m_transport
};

// name: inferred - calls a member function of an object again and again. A template: the pointer to the function has 4 bytes in 0x494c00
template <class T> class TimedCall
{
public:
	TimedCall()
	{
		m_active = true;
		m_elapsed = 0;
	}
	// name: inferred - expanded five times in 0x494c00, which leaves m_elapsed of the last two at 0
	void Set(T *object, void (T::*function)())
	{
		m_object = object;
		m_function = function;
	}
	// name: inferred - expanded in 0x494c00, 0x497e40 and 0x497f30, the next call follows at once
	void Restart() { m_elapsed = m_interval; }
	// name: inferred - expanded in 0x495690
	void Update(int time)
	{
		if (m_active)
		{
			m_elapsed += time;
			if (m_elapsed >= m_interval)
			{
				m_elapsed = 0;
				(m_object->*m_function)();
			}
		}
	}

	bool m_active;				// +0x00
	unsigned int m_interval;	// +0x04
	unsigned int m_elapsed;		// +0x08
	void (T::*m_function)();	// +0x0C
	T *m_object;				// +0x10
};

// name: inferred - the thread, the sockets and the host's data, 0x494c00
class NetworkManager
{
public:
	NetworkManager();		// 0x00494c00
	~NetworkManager();		// 0x00495080
	static void Create();	// 0x004967c0

	// name: inferred - expanded in the destructor of Session 0x497630
	static void Release();

	int Connect(const NetId &netId);	// 0x004951a0, name: inferred - called by Session::JoinSession
	bool IsJoined();		// 0x00495220
	void Disconnect();		// 0x00495370
	void SearchSessions();	// 0x00495290, name: inferred - sends a broadcast, called by SystemLinkSessionList::Refresh 0x49ca00
	void SendJoin();		// 0x00495400
	void ReceiveSearch();	// 0x00495460
	void Update(int time);	// 0x00495690
	void UpdateRace(int time);	// 0x00495b40
	NetworkMessage *GetNextMessage(MessageSender *sender);	// 0x00495b70
	void SendPingToAll();	// 0x00495c70
	void SendPing();		// 0x00495cd0
	void SendKeepAlive();	// 0x00495d30
	void OnNetId(MessagePointer<NetIdMessage> message);			// 0x00495d70
	void OnJoined(MessagePointer<ConnectionMessage> message);	// 0x00495df0
	void OnConnectionLost(MessagePointer<ConnectionMessage> message);	// 0x00495e30
	void OnDisconnect(MessagePointer<NetworkMessage> message, const MessageSender &sender);	// 0x00495e80
	void OnStartRace(MessagePointer<NetworkMessage> message, const MessageSender &sender);	// 0x00495ee0
	void OnRaceReady(MessagePointer<NetworkMessage> message, const MessageSender &sender);	// 0x00496010
	void OnEndRace(MessagePointer<NetworkMessage> message);		// 0x004960e0
	int AddClient(const NetId &netId, const NetId &sender);		// 0x00496130
	void Send(int connection, const NetworkMessage *message, int reliable);	// 0x004964a0
	void SendToAll(const NetworkMessage *message, int reliable, const FixedArray<int, 8> &excluded);	// 0x004964d0
	void StartRace();		// 0x004965c0, name: inferred - called by GameSpySession::StartRace
	void Unk496630();		// 0x00496630
	static DWORD WINAPI Thread(void *parameter);	// 0x004966b0
	static bool HostIsConnected();	// 0x004580d0
	NetworkMessage *GetRaceMessage();	// 0x00496560
	void SendRaceMessage(const RaceMessage *message);	// 0x00496510

	// name: inferred - expanded in 0x497e40 and 0x497f30. From now on m_joinEvent sends the message until the host answers
	bool Join(const JoinMessage &message)
	{
		if (!m_joining)
		{
			m_joining = true;
			m_numJoins = 0;
			m_joinMessage = message;
			m_joinEvent.m_active = true;
			m_joinEvent.Restart();
		}
		return true;
	}
	// name: inferred - expanded in 0x4580d0, 0x49cea0 and 0x4984e0
	bool IsConnected(int connection)
	{
		NetworkLock transport(m_transport);
		return !transport->IsDisconnected(connection);
	}
	// name: inferred - expanded in 0x495df0 and 0x495e80
	void DisconnectFrom(int connection)
	{
		NetworkTransport *transport = m_transport;
		EnterCriticalSection(&transport->m_lock);
		transport->Disconnect(connection);
		LeaveCriticalSection(&transport->m_lock);
	}
	// name: inferred - expanded in 0x48fe40 and 0x490190
	void AddCarMessage(int connection, CarMessageBuffer *message)
	{
		NetworkLock transport(m_transport);
		transport->AddCarMessage(connection, message);
	}
	void RemoveCarMessage(int connection, CarMessageBuffer *message)
	{
		NetworkLock transport(m_transport);
		transport->RemoveCarMessage(connection, message);
	}
	void StopRaceMessages()
	{
		NetworkLock transport(m_transport);
		transport->m_raceMessages.Stop();
	}
	// name: inferred - these three are expanded in 0x490430
	void Lock() { m_transport.Lock(); }
	void UnlockAndSend()
	{
		NetworkTransport *transport = m_transport;
		LeaveCriticalSection(&transport->m_lock);
		SetEvent(transport->m_sendEvent);
	}
	void UpdateRaceMessages(int time)
	{
		NetworkTransport *transport = m_transport;
		EnterCriticalSection(&transport->m_lock);
		transport->m_raceMessages.Update(time);
		LeaveCriticalSection(&transport->m_lock);
	}
	// name: inferred - expanded in the constructor of Session 0x4974c0
	template <class T> void AddHandler(T *object, void (T::*function)(const NetworkMessage *message, const MessageSender &sender))
	{
		m_handlers.Add(new MemberHandler<T>(object, function));
	}
	// name: inferred - called by the destructor of Session 0x497630
	// INSTANCE: FLATOUT 0x0049a2a0 ??$RemoveHandler@VSession@@@NetworkManager@@QAEXPAVSession@@P81@AEXPBUNetworkMessage@@ABUMessageSender@@@Z@Z
	template <class T> void RemoveHandler(T *object, void (T::*function)(const NetworkMessage *message, const MessageSender &sender))
	{
		MemberHandler<T> handler(object, function);
		for (MessageHandler **position = m_handlers.m_begin; position != m_handlers.m_end; position++)
		{
			if ((*position)->IsEqual(handler))
			{
				delete *position;
				m_handlers.Remove(position);
				break;
			}
		}
	}

	DWORD m_threadId;		// +0x00, name: inferred - last argument of CreateThread in 0x494c00
	HANDLE m_thread;		// +0x04
	HANDLE m_stopEvent;		// +0x08
	bool m_isHost;			// +0x0C
	bool m_joining;			// +0x0D, name: inferred - between JoinSession and the answer of the host
	bool m_searching;		// +0x0E, name: inferred - between SearchSessions and the last broadcast
	bool m_unkF;			// +0x0F, only then the host answers to broadcasts
	bool m_unk10;			// +0x10
	int m_hostConnection;	// +0x14, name: inferred - messages for the host go to it (0x49d490)
	bool m_unk18;			// +0x18
	int m_ownConnection;	// +0x1C, name: inferred - the number that the host has given to this machine
	int m_numJoins;			// +0x20, name: inferred - how often m_joinMessage was sent
	JoinMessage m_joinMessage;	// +0x24
	bool m_unk53;			// +0x53
	bool m_unk54;			// +0x54
	bool m_unk55;			// +0x55
	FixedArray<int, 12> m_unk58;	// +0x58
	FixedArray<int, 12> m_unk94;	// +0x94
	Socket m_socket;		// +0xD0
	Socket m_broadcastSocket;	// +0xD4, name: inferred - 0x494c00 sets SO_BROADCAST for it
	NetworkTransportPointer m_transport;	// +0xD8
	int m_frameTime;		// +0xDC
	int m_unkE0;			// +0xE0
	int m_joinedTime;		// +0xE4, name: inferred - time since the answer of the host
	FixedArray<int, 8> m_newConnections;	// +0xE8, name: inferred - clients that the host has named and that did not answer yet
	// The constructor 0x494c00 sets up all five one by one
	TimedCall<NetworkManager> m_pingAllEvent;	// +0x114, name: inferred - calls SendPingToAll
	TimedCall<NetworkManager> m_pingEvent;		// +0x128, name: inferred - calls SendPing
	TimedCall<NetworkManager> m_keepAliveEvent;	// +0x13C, name: inferred - calls SendKeepAlive
	TimedCall<NetworkManager> m_joinEvent;		// +0x150
	TimedCall<NetworkManager> m_searchEvent;		// +0x164
	int m_numSearches;		// +0x178
	unsigned long m_searchId[2];	// +0x17C
	FixedArray<MessageHandler *, 5> m_handlers;	// +0x184

	// name: inferred - the system link list and the session store functions and the object that these get as first argument here
	void (*m_sessionFound)(void *list, const SessionInfoMessage *message);	// +0x1A4
	void *m_sessionFoundObject;			// +0x1A8
	void (*m_searchCompleted)(void *list);	// +0x1AC
	void *m_searchCompletedObject;		// +0x1B0
	SessionInfoMessage (*m_getSessionInfo)(void *session);	// +0x1B4
	void *m_getSessionInfoObject;		// +0x1B8
};

extern const int g_sendIntervals[4];	// 0x00659f70, name: inferred - units of time between two packets, SendRate::m_rate is the index

extern NetworkManager *g_network;	// 0x006c522c
extern unsigned int g_numNetworkUsers;	// 0x006c5278

inline void NetworkManager::Release()
{
	if (g_numNetworkUsers > 0)
		g_numNetworkUsers--;
	if (g_network && g_numNetworkUsers == 0)
	{
		delete g_network;
		g_network = NULL;
	}
}

extern char g_transportMemory[];	// 0x006b3280, name: inferred - the constructor 0x494c00 creates the object there
extern const char *g_networkVersion;	// 0x0068bdd4, name: inferred - "FO02", in all messages of the local network
void TakeAddresses(int *count, NetId *source, NetId *destination, unsigned long network, unsigned long mask);	// 0x004a3940

// name: inferred - whether one of the four addresses belongs to a network, expanded three times in 0x4a39c0
inline bool HasAddress(const NetId &id, unsigned long network, unsigned long mask)
{
	network = htonl(network);
	mask = htonl(mask);
	for (int i = 0; i < 4; i++)
	{
		if ((id.m_addresses[i] & mask) == network)
			return true;
	}
	return false;
}
NetId GetOwnNetId();	// 0x004a0d50
NetId GetCommandLineNetId();	// 0x004a0ee0, name: inferred - the address after "-join"

extern FixedArray<int, 8> g_noConnections;	// 0x00694d00, name: inferred - the list that SendToAll gets when nobody is left out

#endif
