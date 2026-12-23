// Network play: the thread that drives it, the sockets and the connections to other machines.
// File name: string - "Network" 0x65f1c8 is the name of the script class.
#ifndef NETWORK_H
#define NETWORK_H

#include <windows.h>
#include "FixedArray.h"
#include "GameString.h"
#include "LuaScript.h"

// name: inferred - number of a user or of a session. Class proven: 0x498f20 and 0x4a0210 copy it through a pointer, results come through a hidden pointer
class NetworkId
{
public:
	NetworkId() {}
	explicit NetworkId(int id) { m_id = id; }
	NetworkId(const NetworkId &other) { m_id = other.m_id; }
	NetworkId &operator=(const NetworkId &other)
	{
		m_id = other.m_id;
		return *this;
	}
	bool operator==(const NetworkId &other) const { return m_id == other.m_id; }

	int m_id;		// +0x00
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

#pragma pack(pop)

// name: inferred - one other machine
class NetworkConnection
{
public:
	void Send(const NetworkMessage *message, int reliable);	// 0x004a3040

	int m_unk0;				// +0x00
	int m_id;				// +0x04
	char m_pad8[0x38F4];	// +0x08
	bool m_disconnect;		// +0x38FC, name: inferred - set for all connections by 0x495370
};

// name: inferred - owns the connections, 0x4a1160
class NetworkTransport
{
public:
	void Send(int connection, const NetworkMessage *message, int reliable);	// 0x004a19b0
	void SendToAll(const FixedArray<int, 8> &excluded, const NetworkMessage *message, int reliable);	// 0x004a1a00
	void Disconnect(int connection);	// 0x004a1b40
	bool IsDisconnected(int connection) const;	// 0x004a1b90

	// name: inferred - expanded in 0x4a19b0, 0x4a1b40 and 0x4a1b90
	int FindConnection(int connection) const
	{
		for (unsigned int i = 0; i < m_connections.GetCount(); i++)
		{
			if (m_connections[i]->m_id == connection)
				return i;
		}
		return -1;
	}

	int m_unk0;					// +0x00
	CRITICAL_SECTION m_lock;	// +0x04
	FixedArray<NetworkConnection *, 8> m_connections;	// +0x1C
};

// name: inferred - holds the lock of the transport while in scope, expanded in 0x4580d0, 0x498300, 0x49ce40, 0x49cea0 and 0x49d490. A reference to the
// pointer: all of them first take the address of NetworkManager::m_transport
class NetworkLock
{
public:
	explicit NetworkLock(NetworkTransport *const &transport) : m_transport(transport)
	{
		EnterCriticalSection(&m_transport->m_lock);
	}
	~NetworkLock() { LeaveCriticalSection(&m_transport->m_lock); }
	NetworkTransport *operator->() const { return m_transport; }

	NetworkTransport *const &m_transport;	// its only member, NetworkManager::m_transport
};

// name: inferred - the thread, the sockets and the host's data, 0x494c00
class NetworkManager
{
public:
	void Disconnect();		// 0x00495370
	bool HostIsConnected();	// 0x004580d0

	// name: inferred - expanded in 0x4580d0, 0x49cea0 and 0x4984e0
	bool IsConnected(int connection) const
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
	char m_pad19[0xBF];		// +0x19
	NetworkTransport *m_transport;	// +0xD8
};

extern NetworkManager *g_network;	// 0x006c522c
extern FixedArray<int, 8> g_noConnections;	// 0x00694d00, name: inferred - the list that SendToAll gets when nobody is left out

#endif
