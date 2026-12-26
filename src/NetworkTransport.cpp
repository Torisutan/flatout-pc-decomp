// The connections to other machines.
// File name: inferred (0x4a1160..0x4a1cc0 are neighbours and share the class).
#include "Network.h"
#include "Session.h"
#include <algorithm>

FixedArray<int, 8> g_noConnections;
static NetworkMessage s_disconnectMessage(5, 0);	// 0x00694d2c, name: inferred - 0x4a16f0 returns it once for a connection that has ended
int NetworkTransport::s_lastConnection;
FixedArray<int, 8> g_unk694D30;

// FUNCTION: FLATOUT 0x004a19b0
// name: inferred - to one machine, nothing happens if it is gone
void NetworkTransport::Send(int connection, const NetworkMessage *message, int reliable)
{
	int index = FindConnection(connection);
	if (index >= 0)
		m_connections[index]->Send(message, reliable);
}

// FUNCTION: FLATOUT 0x004a1a00
// name: inferred - to every machine that is not in the list
void NetworkTransport::SendToAll(const FixedArray<int, 8> &excluded, const NetworkMessage *message, int reliable)
{
	for (unsigned int i = 0; i < m_connections.GetCount(); i++)
	{
		int id = m_connections[i]->m_id;
		if (std::find(excluded.m_begin, excluded.m_end, id) == excluded.m_end)
			m_connections[i]->Send(message, reliable);
	}
}

// FUNCTION: FLATOUT 0x004a1b40
// name: inferred - marks the connection, called by SessionPlayer::Disconnect 0x49ce40
void NetworkTransport::Disconnect(int connection)
{
	int index = FindConnection(connection);
	if (index != -1)
		m_connections[index]->m_disconnect = true;
}

// FUNCTION: FLATOUT 0x004a1b90
// name: inferred - "HostIsConnected" 0x498ba0 returns the opposite
bool NetworkTransport::IsDisconnected(int connection) const
{
	int index = FindConnection(connection);
	if (index < 0)
		return true;
	return m_connections[index]->m_disconnect;
}

// FUNCTION: FLATOUT 0x004a1a70
// name: inferred - calls 0x4a31c0 for one machine
void NetworkTransport::RemoveCarMessage(int connection, CarMessageBuffer *message)
{
	int index = FindConnection(connection);
	if (index >= 0)
		m_connections[index]->RemoveCarMessage(message);
}

// FUNCTION: FLATOUT 0x004a1ac0
// name: inferred - makes a connection unless there is one, returns its number. -1 stands for a new number and for an error
int NetworkTransport::AddConnection(const NetId &netId, int id, bool disconnect)
{
	int connection = FindNetId(netId);
	if (connection == -1)
	{
		void *memory = g_connectionPool.Alloc();
		if (memory)
		{
			connection = id == -1 ? m_nextId++ : id;
			m_connections.Add(new (memory) NetworkConnection(netId, connection, this, disconnect));
		}
		else
			return -1;
	}
	return connection;
}

// FUNCTION: FLATOUT 0x004a1be0
// name: inferred - returns a flag of a connection, true if it is gone
bool NetworkTransport::GetUnk38FD(int connection) const
{
	int index = FindConnection(connection);
	if (index < 0)
		return true;
	return m_connections[index]->m_unk38FD;
}

// FUNCTION: FLATOUT 0x004a1c30
// name: inferred - index of a connection or -1
int NetworkTransport::FindConnection(int connection) const
{
	for (unsigned int i = 0; i < m_connections.GetCount(); i++)
	{
		if (m_connections[i]->m_id == connection)
			return i;
	}
	return -1;
}

// FUNCTION: FLATOUT 0x004a1c70
// name: inferred - number of the connection to a machine or -1
int NetworkTransport::FindNetId(const NetId &netId) const
{
	for (unsigned int i = 0; i < m_connections.GetCount(); i++)
	{
		NetworkConnection *connection = m_connections[i];
		if (connection->m_netId == netId)
			return connection->m_id;
	}
	return -1;
}

// FUNCTION: FLATOUT 0x004a1cc0
// name: inferred - puts the next packet of every connection in one queue
void NetworkTransport::CollectPackets()
{
	m_nextPacket = m_packets.GetEnd();
	for (unsigned int i = 0; i < m_connections.GetCount(); i++)
	{
		NetworkPacket *packet = m_connections[i]->GetNextPacket();
		if (packet)
			AddPacket(m_connections[i]->m_id, m_connections[i]->m_netId, packet);
	}
	while (!m_removed.IsEmpty())
	{
		NetworkConnection *connection = m_removed.GetLast();
		NetworkPacket *packet = connection->GetNextPacket();
		if (packet)
			AddPacket(-1, connection->m_netId, packet);
		else
		{
			NetworkConnection::Destroy(connection);
			m_removed.RemoveLast();
		}
	}
}

// FUNCTION: FLATOUT 0x004a2390
// name: inferred - returns a number of a connection, 0 if it is gone
int NetworkTransport::GetUnk3908(int connection) const
{
	int index = FindConnection(connection);
	if (index != -1)
		return m_connections[index]->m_unk3908;
	return 0;
}

// INSTANCE: FLATOUT 0x004a1300 ??_GNetworkTransport@@UAEPAXI@Z

// FUNCTION: FLATOUT 0x004a1060
// name: inferred - an empty packet with one reference, for data from the socket
NetworkPacket *NetworkPacket::Create()
{
	EnterCriticalSection(&g_packetLock.m_lock);
	NetworkPacket *packet = (NetworkPacket *)g_packetPool.Alloc();
	if (packet)
	{
		packet->m_writePosition = 0;
		packet->m_position = 0;
		packet->m_size = 0;
		packet->m_voiceSize = 0;
		packet->m_numReferences = 1;
	}
	LeaveCriticalSection(&g_packetLock.m_lock);
	return packet;
}

// FUNCTION: FLATOUT 0x004a1160
// name: inferred - constructor, sets the vtable 0x663f1c
NetworkTransport::NetworkTransport()
	: m_nextId(1), m_raceMessages(this), m_unkA694(true)
{
	m_nextPacket = m_packets.GetBegin();
	g_networkClock.Update();
	m_time = g_networkClock.GetTime();
	m_sendEvent = CreateEvent(NULL, FALSE, FALSE, NULL);
}

// FUNCTION: FLATOUT 0x004a1320
// name: inferred - destructor, sets the vtable 0x663f1c
NetworkTransport::~NetworkTransport()
{
	NetworkConnection **connection;
	for (connection = m_connections.m_begin; connection != m_connections.m_end; connection++)
		NetworkConnection::Destroy(*connection);
	for (connection = m_removed.m_begin; connection != m_removed.m_end; connection++)
		NetworkConnection::Destroy(*connection);
	for (int i = 0; i < m_packets.m_count; i++)
		m_packets[i].m_packet->Release();
}

// FUNCTION: FLATOUT 0x004a14d0
// name: inferred - tells all connections how much time has passed
void NetworkTransport::AddTime(int elapsed)
{
	m_elapsed = elapsed;
	for (unsigned int i = 0; i < m_connections.GetCount(); i++)
		m_connections[i]->AddTime(elapsed);
}

// FUNCTION: FLATOUT 0x004a1540
// name: inferred - finds the connection a packet belongs to, a stranger gets one without a number
void NetworkTransport::Receive(NetworkPacket *packet, const sockaddr_in *address)
{
	NetId netId;
	memset(&netId, 0, sizeof(NetId));
	if (memcmp(&packet->m_header.m_version, g_networkVersion, sizeof(packet->m_header.m_version)) != 0)
	{
		packet->Release();
		return;
	}
	netId.m_address = packet->m_header.m_machine;
	NetworkConnection **position = FindMachine(netId);
	if (packet->m_header.m_relayed)
	{
		int index = FindConnection(packet->m_header.m_connection);
		if (index != -1)
		{
			m_connections[index]->Receive(packet, address);
			return;
		}
	}
	NetworkConnection *connection;
	if (position == m_connections.GetEnd())
	{
		netId.m_addresses[0] = address->sin_addr.s_addr;
		netId.m_ports[0] = address->sin_port;
		void *memory = g_connectionPool.Alloc();
		connection = memory ? new (memory) NetworkConnection(netId, -1, this, false) : NULL;
		if (connection)
			m_removed.Add(connection);
	}
	else
		connection = *position;
	if (connection)
	{
		if (packet->m_header.m_relay && connection->GetId() != -1)
		{
			int destination = packet->m_header.m_connection;
			packet->m_header.m_connection = connection->GetId();
			packet->GetHeader()->m_relay = false;
			packet->GetHeader()->m_relayed = true;
			m_relayed.Add(RelayedPacket(destination, packet));
		}
		else
			connection->Receive(packet, address);
	}
	else
		packet->Release();
}

// FUNCTION: FLATOUT 0x004a16f0
// name: inferred - takes the next message out of the queue, those of the race are left out. A connection that has ended gives one message and is
// deleted later
NetworkMessage *NetworkTransport::GetNextMessage(MessageSender *sender)
{
	while (m_packets.m_first != m_packets.GetEnd())
	{
		ReceivedPacket &received = m_packets.GetFirst();
		NetworkMessage *message = received.m_packet->GetNextUnreadMessage();
		if (message)
		{
			sender->m_connection = received.m_connection;
			sender->m_netId = received.m_netId;
			if (message->m_type <= 0x71)
				return message;
		}
		else
		{
			received.m_packet->Release();
			m_packets.Pop();
		}
	}
	if (m_unkA694)
	{
		int count = m_connections.GetCount();
		for (int i = 0; i < count; i++)
		{
			if (m_connections[i]->m_disconnect)
			{
				if (!m_connections[i]->m_unk4194)
				{
					sender->m_netId = m_connections[i]->m_netId;
					sender->m_connection = m_connections[i]->m_id;
					m_connections[i]->m_unk4194 = true;
					return &s_disconnectMessage;
				}
				if (m_connections[i]->m_raceNode.m_unk490)
				{
					NetworkConnection::Destroy(m_connections[i]);
					m_connections.Remove(&m_connections[i]);
					i--;
					count--;
				}
			}
		}
	}
	return NULL;
}

// FUNCTION: FLATOUT 0x004a1910
// name: inferred - next message of the packets that CollectPackets has put in the queue, NULL at the end
NetworkMessage *NetworkTransport::GetNextNewMessage(MessageSender *sender)
{
	while (m_nextPacket != m_packets.GetEnd())
	{
		ReceivedPacket &received = *m_nextPacket;
		NetworkMessage *message = received.m_packet->GetNextMessage();
		if (message)
		{
			sender->m_connection = received.m_connection;
			sender->m_netId = received.m_netId;
			return message;
		}
		++m_nextPacket;
	}
	return NULL;
}

// FUNCTION: FLATOUT 0x004a1e20
// name: inferred - passes packets on, sends those of the connections and takes the ones that have arrived
void NetworkTransport::SendPackets()
{
	m_packetSocket.m_socket = &m_socket->m_socket;
	EnterCriticalSection(&m_lock);
	g_networkClock.Update();
	int time = g_networkClock.GetTime();
	int elapsed = time - m_time;
	m_time = time;
	AddTime(elapsed);
	m_sendRates.Update(m_elapsed);
	while (!m_relayed.IsEmpty() && m_packetSocket.CanSend())
	{
		NetworkPacket *packet = m_relayed.GetLast().m_packet;
		int connection = m_relayed.GetLast().m_connection;
		int index = FindConnection(connection);
		if (index != -1)
		{
			sockaddr_in address = m_connections[index]->GetAddress();
			m_packetSocket.Send(packet, &address);
		}
		else
			packet->Release();
		m_relayed.RemoveLast();
	}
	if (m_connections.GetCount() > 0)
	{
		if (s_lastConnection >= (int)m_connections.GetCount())
			s_lastConnection = 0;
		int index = s_lastConnection;
		do
		{
			if (!m_packetSocket.CanSend())
				break;
			index++;
			if (index >= (int)m_connections.GetCount())
				index = 0;
			NetworkConnection *connection = m_connections[index];
			NetworkPacket *packet = connection->GetPacketToSend(m_time);
			if (packet)
			{
				if (g_session && g_session->m_voiceManager)
				{
					unsigned short size;
					g_session->m_voiceManager->GetData(&packet->m_data[packet->m_size], &size, connection->m_id);
					packet->m_voiceSize = size;
				}
				sockaddr_in address = connection->GetAddress();
				m_packetSocket.Send(packet, &address);
				if (!m_packetSocket.CanSend())
					break;
			}
		} while (index != s_lastConnection);
		s_lastConnection = index;
	}
	LeaveCriticalSection(&m_lock);
	m_received.Clear();
	m_packetSocket.Wait(20, m_sendEvent);
	sockaddr_in address;
	DWORD size;
	NetworkPacket *receivedPacket = m_packetSocket.GetReceivedPacket(&address, &size);
	if (receivedPacket)
		m_received.Add(ReceivedData(receivedPacket, address, size));
	for (int numTries = 0; m_packetSocket.CanReceive() && numTries < 20; )
	{
		numTries++;
		NetworkPacket *packet = NetworkPacket::Create();
		if (!packet)
			break;
		if (m_packetSocket.Receive(packet, &address, &size))
			m_received.Add(ReceivedData(packet, address, size));
	}
	EnterCriticalSection(&m_lock);
	for (unsigned int i = 0; i < m_received.GetCount(); i++)
	{
		ReceivedData &received = m_received[i];
		NetworkPacket *packet = received.m_packet;
		address = received.m_address;
		packet->m_size = (unsigned short)received.m_size - (int)sizeof(PacketHeader);
		if (g_session)
		{
			VoiceManager *voiceManager = g_session->m_voiceManager;
			if (voiceManager)
				voiceManager->PutData(&packet->m_data[packet->m_size], packet->m_voiceSize);
		}
		g_networkClock.Update();
		Receive(packet, &address);
	}
	LeaveCriticalSection(&m_lock);
	if (m_packetSocket.m_sentPacket)
		m_packetSocket.m_sentPacket->Release();
}
