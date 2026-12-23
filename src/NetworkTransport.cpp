// The connections to other machines.
// File name: inferred (0x4a1160..0x4a1cc0 are neighbours and share the class).
#include "Network.h"
#include <algorithm>

FixedArray<int, 8> g_noConnections;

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
		if (std::find(excluded.m_begin, excluded.m_end, m_connections[i]->m_id) == excluded.m_end)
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
