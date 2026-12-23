// Network play: the thread that drives it, the sockets and the connections to other machines.
// File name: string - "Network" 0x65f1c8 is the name of the script class.
#ifndef NETWORK_H
#define NETWORK_H

#include <windows.h>
#include <string.h>
#include <algorithm>
#include "FixedArray.h"
#include "Memory.h"
#include "GameString.h"
#include "LuaScript.h"
#include "Timer.h"

// name: inferred - number of a user or of a session. Class proven: 0x498f20 and 0x4a0210 copy it through a pointer, results come through a hidden pointer
class NetworkId
{
public:
	NetworkId() {}
	explicit NetworkId(int id) { m_id = id; }
	// memcmp proven: 0x499fd0 and 0x491870 compare through the addresses of both
	bool operator==(const NetworkId &other) const { return memcmp(this, &other, sizeof(NetworkId)) == 0; }

	int m_id;		// +0x00
};

// name: string - "NetId" 0x663a54, the 28 bytes that 0x497220 reads from the script field of this name
struct NetId
{
	bool operator==(const NetId &other) const { return m_address == other.m_address; }
	// name: inferred - expanded three times in 0x4a39c0
	bool HasAddress(unsigned long network, unsigned long mask) const
	{
		network = htonl(network);
		mask = htonl(mask);
		for (int i = 0; i < 4; i++)
		{
			if ((m_addresses[i] & mask) == network)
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

// name: inferred - the first two bytes of every message
struct NetworkMessage
{
	NetworkMessage(unsigned char type, unsigned char subType)
	{
		m_subType = subType;
		m_type = type;
	}
	int GetSize() const { return m_subType + 2; }	// name: inferred - all messages follow this, 0x4a5160 copies that many bytes

	unsigned char m_type;		// +0x00
	unsigned char m_subType;	// +0x01
};

// name: inferred - a client tells the host that its player is ready, 0x49d490
struct PlayerReadyMessage : public NetworkMessage
{
	PlayerReadyMessage(const NetworkId &user, bool ready) : NetworkMessage(0x68, 5)
	{
		m_userId = user;
		m_ready = ready;
	}

	NetworkId m_userId;	// +0x02
	bool m_ready;		// +0x06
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

	int m_connection;				// +0x02
	NetworkId m_userId;				// +0x06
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
	NetworkId m_sessionId;		// +0x00
	NetId m_netId;				// +0x04
	wchar_t m_sessionName[16];	// +0x20
	unsigned char m_stageNr;	// +0x40
	__int64 m_oldSessionId;		// +0x41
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

// name: inferred - the same with a number, sent by 0x492280, 0x493310 and 0x493ea0
struct RaceValueMessage : public RaceMessage
{
	RaceValueMessage(unsigned char type, unsigned char player, int time, float value) : RaceMessage(type, 9, player, time)
	{
		m_value = value;
	}

	float m_value;			// +0x07
};

// name: inferred - sent by 0x4a4740 every 500 units of time and by 0x4a4040
struct RaceTimeMessage : public NetworkMessage
{
	RaceTimeMessage() : NetworkMessage(0x73, 0x0E) {}
	// name: inferred - expanded twice in 0x4a4740 and once in 0x4a4040 and 0x4a4d90. The shift uses "index & 8" and not "index & 7"
	void SetDisconnected(int index, bool disconnected) { m_disconnected[index / 8] |= disconnected << (index & 8); }
	bool IsDisconnected(int index) const { return (m_disconnected[index / 8] >> (index & 8)) & 1; }

	unsigned char m_numFrames[12];	// +0x02, lowest byte of RaceMessageNode::m_numFrames, one for each entry of RaceMessages::m_nodes
	unsigned char m_disconnected[2];	// +0x0E, bits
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

// name: inferred - 0x4a38e0 fills in the time just before the packet is sent
struct PingMessage : public NetworkMessage
{
	int m_time;				// +0x02
};

// name: inferred - see 0x4a38e0
struct PingAnswerMessage : public NetworkMessage
{
	int m_unk2;				// +0x02
	unsigned short m_delay;	// +0x06, first a time, then the time since then
};

// name: inferred - tells which packet has arrived, read by 0x4a3850
struct PacketReceivedMessage : public NetworkMessage
{
	int m_packetId;			// +0x02
};

#pragma pack(pop)

// name: inferred - base of objects that several threads use. Class proven: NetworkTransport 0x4a1160 and NetworkClock 0x494650 first get the
// vtable 0x660590 and initialize the critical section behind it
class LockedObject
{
public:
	LockedObject() { InitializeCriticalSection(&m_lock); }
	virtual ~LockedObject() { DeleteCriticalSection(&m_lock); }

	CRITICAL_SECTION m_lock;	// +0x04
};

// name: inferred - the time that the network threads use, 0x4915c0 and 0x4a1160
class NetworkClock : public LockedObject
{
public:
	void Update()
	{
		EnterCriticalSection(&m_lock);
		m_timer.Update();
		m_totalTime += m_timer.m_frameTime;
		LeaveCriticalSection(&m_lock);
	}
	int GetTime() const { return m_timer.m_time; }

	Timer m_timer;				// +0x20
	unsigned int m_totalTime;	// +0x40, name: inferred - sum of the times between two calls of Update
};

extern NetworkClock g_networkClock;	// 0x006c3dd8

enum
{
	PACKET_HEADER_SIZE = 0x16,	// name: inferred - offset of the messages in a packet
	PACKET_DATA_SIZE = 0xF2,	// name: inferred - 0x4a3040 starts a new packet when the messages do not fit
	NUM_QUEUED_PACKETS = 512	// name: inferred - the queues have room for one more, which stays empty
};

// name: inferred - messages for one or more machines, 0x110 bytes from their own pool
class NetworkPacket
{
public:
	static NetworkPacket *Create(int id, bool reliable);	// 0x004a2430
	static void Destroy(NetworkPacket *packet);				// 0x004a1120
	void Release();											// 0x004a10e0
	void SetTime(int time);									// 0x004a38e0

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

	unsigned short m_writePosition;	// +0x00, end of the messages when they are written
	unsigned short m_position;		// +0x02, next message to read
	unsigned short m_size;			// +0x04, of all messages
	unsigned short m_unk6;			// +0x06
	int m_unk8[2];					// +0x08
	unsigned int m_reliable : 1;	// bit 0 of the word at +0x10
	unsigned int m_unk10 : 14;		// bits 1 to 14 of the word at +0x10
	unsigned int m_sequence : 8;	// bits 15 to 22 of the word at +0x10, the lowest byte of m_id
	unsigned int m_unk12 : 9;		// bits 23 to 31 of the word at +0x10
	unsigned short m_unk14;			// +0x14
	char m_data[PACKET_DATA_SIZE];	// +0x16
	int m_numReferences;			// +0x108
	int m_id;						// +0x10C
};

extern MemoryPool g_connectionPool;		// 0x00694d5c, name: inferred - 0x4a1ac0 takes the memory of a connection from it
extern MemoryPool g_packetPool;			// 0x00694d74
extern CRITICAL_SECTION g_packetLock;	// 0x00694d90

// name: inferred - the array and a position in it
template <class T, int N> class RingBufferIterator
{
public:
	RingBufferIterator() {}
	RingBufferIterator(FixedArray<T, N + 1> *elements, T *position) : m_elements(elements), m_position(position) {}
	T &operator*() const { return *m_position; }
	bool operator==(const RingBufferIterator &other) const { return m_position == other.m_position; }
	bool operator!=(const RingBufferIterator &other) const { return m_position != other.m_position; }
	RingBufferIterator &operator++()
	{
		m_position++;
		if (m_position == m_elements->m_end)
			m_position = m_elements->m_begin;
		return *this;
	}
	RingBufferIterator &operator--()
	{
		if (m_position == m_elements->m_begin)
			m_position = m_elements->m_end;
		m_position--;
		return *this;
	}

	FixedArray<T, N + 1> *m_elements;	// +0x00
	T *m_position;						// +0x04
};

// name: inferred - array that is used in a circle, elements are added at the end and taken from the start
template <class T, int N> class RingBuffer
{
public:
	RingBuffer()
	{
		m_count = 0;
		m_elements.m_end = m_elements.m_begin + N + 1;
		m_first = RingBufferIterator<T, N>(&m_elements, m_elements.m_begin);
		m_last = RingBufferIterator<T, N>(&m_elements, m_elements.m_begin);
	}
	bool IsEmpty() const { return m_first == m_last; }
	void Push(const T &element)
	{
		*m_last = element;
		++m_last;
		m_count++;
	}
	// name: inferred - keeps the element that was written behind the last one
	void Grow()
	{
		++m_last;
		m_count++;
	}
	void Pop()
	{
		if (m_first != m_last)
		{
			++m_first;
			m_count--;
		}
	}

	int m_count;						// +0x00
	FixedArray<T, N + 1> m_elements;	// +0x04
	RingBufferIterator<T, N> m_first;					// behind the elements
	RingBufferIterator<T, N> m_last;					// behind m_first
};

// name: inferred - packets that must be read in the order of their numbers, 0x814 bytes
class PacketWindow
{
public:
	PacketWindow();		// 0x004a3cb0
	~PacketWindow();	// 0x004a3d00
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

// name: inferred - a machine that wants the messages of another one, see RelayMessage
struct RaceMessageReceiver
{
	RaceMessageReceiver() {}
	RaceMessageReceiver(int connection, unsigned int frame) : m_connection(connection), m_frame(frame) {}
	bool operator==(int connection) const { return m_connection == connection; }

	int m_connection;		// +0x00
	unsigned int m_frame;	// +0x04, next one to send
};

// name: inferred - what a machine knows about another one, from the message 0x73
struct RaceNodeState
{
	RaceNodeState() { m_frame = 0; }

	unsigned int m_frame;	// +0x00
	bool m_disconnected;	// +0x04
};

// name: inferred - takes the messages about the race, one for this machine and one for each other one, vtable 0x663f2c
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
	RaceMessageReceiver *FindReceiver(int connection) const
	{
		return std::find(m_receivers.m_begin, m_receivers.m_end, connection);
	}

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
	unsigned int m_numFrames;		// +0x498, name: inferred - counts the messages 0x73, 0x4a4ad0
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

	int m_rate;				// +0x00, index
	bool m_unk4;			// +0x04
	int m_unk8;				// +0x08
	int m_unkC;				// +0x0C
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
		m_unk3C = false;
		m_unk40 = -10000;
		m_unk44 = 999999;
		m_unk48 = 999999;
		m_unk4C = false;
	}
	void Add(SendRate *rate)
	{
		m_rates.Add(rate);
		m_unk3C = false;
	}
	// name: inferred - expanded in 0x4a26e0
	void Remove(SendRate *rate)
	{
		SendRate **position = std::find(m_rates.m_begin, m_rates.m_end, rate);
		if (position != m_rates.m_end)
		{
			m_rates.Remove(position);
			m_unk3C = false;
		}
	}

	FixedArray<SendRate *, 12> m_rates;	// +0x00
	bool m_unk3C;			// +0x3C
	int m_unk40;			// +0x40
	int m_unk44;			// +0x44
	int m_unk48;			// +0x48
	bool m_unk4C;			// +0x4C
};

// name: inferred - a packet that was sent and is not confirmed yet
struct SentPacket
{
	int m_unk0;				// +0x00
	int m_unk4;				// +0x04
	NetworkPacket *m_packet;	// +0x08
};

// name: inferred - one other machine, vtable 0x663f20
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
	void RemoveUnk30(int value);				// 0x004a31c0
	void Confirm(const PacketReceivedMessage *message);	// 0x004a3850
	void SortAddresses();						// 0x004a39c0
	void UseNextAddress();						// 0x004a3bc0
	void UseOtherConnection();					// 0x004a3c10

	int m_id;						// +0x04
	NetId m_netId;					// +0x08
	NetworkTransport *m_transport;	// +0x24
	unsigned long m_address;		// +0x28
	int m_port;						// +0x2C
	FixedArray<int, 8> m_unk30;		// +0x30
	int m_nextUnreliableId;			// +0x5C
	int m_nextReliableId;			// +0x60
	int m_unk64[3];					// +0x64
	RingBuffer<NetworkPacket *, NUM_QUEUED_PACKETS> m_received;		// +0x70
	PacketWindow m_receivedReliable;									// +0x894
	RingBuffer<NetworkPacket *, NUM_QUEUED_PACKETS> m_unreliable;		// +0x10A8, to be sent
	RingBuffer<NetworkPacket *, NUM_QUEUED_PACKETS> m_reliable;		// +0x18CC, to be sent
	FixedArray<SentPacket, 512> m_sent;	// +0x20F0
	bool m_disconnect;				// +0x38FC, name: inferred - set for all connections by 0x495370
	bool m_unk38FD;					// +0x38FD, only then other messages than 9 and 11 may be sent
	bool m_unk38FE;					// +0x38FE
	int m_unk3900;					// +0x3900
	int m_unk3904;					// +0x3904
	int m_unk3908;					// +0x3908
	int m_otherConnection;			// +0x390C, name: inferred - the one whose address was used last by 0x4a3c10
	SendRate m_sendRate;			// +0x3910
	char m_pad3934[0x32C];			// +0x3934
	RaceMessageNode m_raceNode;		// +0x3C60
	bool m_unk4194;					// +0x4194
	int m_unk4198;					// +0x4198
	int m_addressIndex;				// +0x419C
};

inline SendRate::SendRate(SendRateList *list, bool add)
{
	m_rate = 2;
	m_unk4 = false;
	m_unk8 = -10000;
	m_unkC = -10000;
	m_list = list;
	m_unk18 = 0;
	m_unk1C = 999999;
	m_unk20 = false;
	if (add)
		m_list->Add(this);
}

inline bool RaceMessageNode::IsDisconnected() const { return m_connection ? m_connection->m_disconnect : false; }

extern FixedArray<int, 8> g_unk694D30;	// 0x00694d30

// name: inferred - the messages about the running race, 0x4a4040 puts it back to the start, vtable 0x663f28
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
	// name: inferred - expanded in 0x4a41b0
	bool AllFinished() const
	{
		for (unsigned int i = 0; i < m_nodes.GetCount(); i++)
		{
			if (!m_nodes[i]->m_lost && !m_nodes[i]->m_unk52C)
				return false;
		}
		return true;
	}

	// name: inferred - expanded in 0x496560, 0x492770, 0x4936b0 and 0x494070. Takes the last one of the list
	NetworkMessage *GetNext()
	{
		m_current = NULL;
		if (m_received.m_end != m_received.m_begin)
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

// name: inferred - owns the connections, 0x4a1160
class NetworkTransport : public LockedObject
{
public:
	void Send(int connection, const NetworkMessage *message, int reliable);	// 0x004a19b0
	void SendToAll(const FixedArray<int, 8> &excluded, const NetworkMessage *message, int reliable);	// 0x004a1a00
	void Disconnect(int connection);	// 0x004a1b40
	bool IsDisconnected(int connection) const;	// 0x004a1b90
	void RemoveUnk30(int connection, int value);	// 0x004a1a70
	int AddConnection(const NetId &netId, int id, bool disconnect);	// 0x004a1ac0
	bool GetUnk38FD(int connection) const;		// 0x004a1be0
	int FindNetId(const NetId &netId) const;	// 0x004a1c70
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

	FixedArray<NetworkConnection *, 12> m_connections;	// +0x1C
	FixedArray<NetworkConnection *, 12> m_removed;	// +0x58, name: inferred - 0x4a1cc0 empties their queues and deletes them
	int m_nextId;			// +0x94
	int m_unk98;			// +0x98
	RingBuffer<ReceivedPacket, 512> m_packets;	// +0x9C
	char m_pad48E0[0x100C];	// +0x48E0
	RingBufferIterator<ReceivedPacket, 512> m_nextPacket;	// +0x58EC
	char m_pad58F4[0x1D8];	// +0x58F4
	SendRateList m_sendRates;	// +0x5ACC
	RaceMessages m_raceMessages;	// +0x5B1C
	char m_pad7688[0x300C];	// +0x7688
	bool m_unkA694;			// +0xA694, off during a race: 0x4965c0 clears it and 0x496630 sets it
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

// name: inferred - the thread, the sockets and the host's data, 0x494c00
class NetworkManager
{
public:
	void Disconnect();		// 0x00495370
	void SearchSessions();	// 0x00495290, name: inferred - sends a broadcast, called by SystemLinkSessionList::Refresh 0x49ca00
	void Update(int time);	// 0x00495690
	void StartRace();		// 0x004965c0, name: inferred - called by GameSpySession::StartRace
	void Unk496630();		// 0x00496630
	bool HostIsConnected();	// 0x004580d0
	NetworkMessage *GetRaceMessage();	// 0x00496560
	void SendRaceMessage(const RaceMessage *message);	// 0x00496510

	// name: inferred - expanded in 0x4580d0, 0x49cea0 and 0x4984e0
	bool IsConnected(int connection)
	{
		NetworkLock transport(m_transport);
		return !transport->IsDisconnected(connection);
	}

	int m_unk0;				// +0x00
	HANDLE m_thread;		// +0x04
	HANDLE m_stopEvent;		// +0x08
	bool m_isHost;			// +0x0C
	bool m_unkD;			// +0x0D
	bool m_unkE;			// +0x0E
	bool m_unkF;			// +0x0F
	bool m_unk10;			// +0x10
	int m_hostConnection;	// +0x14, name: inferred - messages for the host go to it (0x49d490)
	bool m_unk18;			// +0x18
	int m_unk1C;			// +0x1C
	char m_pad20[0x34];		// +0x20
	bool m_unk54;			// +0x54
	bool m_unk55;			// +0x55
	FixedArray<int, 12> m_unk58;	// +0x58
	FixedArray<int, 12> m_unk94;	// +0x94
	SOCKET m_socket;		// +0xD0
	SOCKET m_broadcastSocket;	// +0xD4, name: inferred - 0x494c00 sets SO_BROADCAST for it
	NetworkTransportPointer m_transport;	// +0xD8
	char m_padDC[0xC8];		// +0xDC

	// name: inferred - the system link list and the session store functions and the object that these get as first argument here
	void (*m_sessionFound)(void *list, const SessionInfoMessage *message);	// +0x1A4
	void *m_sessionFoundObject;			// +0x1A8
	void (*m_searchCompleted)(void *list);	// +0x1AC
	void *m_searchCompletedObject;		// +0x1B0
	SessionInfoMessage (*m_getSessionInfo)(void *session);	// +0x1B4
	void *m_getSessionInfoObject;		// +0x1B8
};

extern NetworkManager *g_network;	// 0x006c522c
void UnwrapSequence(unsigned int *sequence, unsigned char low);	// 0x004a23e0
void TakeAddresses(int *count, NetId *source, NetId *destination, unsigned long network, unsigned long mask);	// 0x004a3940
NetId GetOwnNetId();	// 0x004a0d50

extern FixedArray<int, 8> g_noConnections;	// 0x00694d00, name: inferred - the list that SendToAll gets when nobody is left out

#endif
