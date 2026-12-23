// The connections to other machines.
// File name: inferred (0x4a1160..0x4a1cc0 are neighbours and share the class).
#include "Network.h"
#include <algorithm>

FixedArray<int, 8> g_noConnections;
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
	m_nextPacket = m_packets.m_last;
	for (unsigned int i = 0; i < m_connections.GetCount(); i++)
	{
		NetworkPacket *packet = m_connections[i]->GetNextPacket();
		if (packet)
			AddPacket(m_connections[i]->m_id, m_connections[i]->m_netId, packet);
	}
	while (m_removed.m_end != m_removed.m_begin)
	{
		NetworkConnection *connection = m_removed.m_end[-1];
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
