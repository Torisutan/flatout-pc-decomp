// The network thread and what the game asks of it.
// File name: inferred (0x495290..0x495ed0 are neighbours and share the class).
#include "Network.h"

NetworkManager *g_network;

// FUNCTION: FLATOUT 0x004580d0
// name: string - "HostIsConnected", the script function 0x498ba0 only returns its result
bool NetworkManager::HostIsConnected()
{
	NetworkLock transport(m_transport);
	if (m_isHost)
		return true;
	return !transport->IsDisconnected(m_hostConnection);
}

// FUNCTION: FLATOUT 0x00495370
// name: inferred - called by SessionPlayer::Disconnect 0x49ce40 for a player on this machine. Tells the host and marks all connections
void NetworkManager::Disconnect()
{
	NetworkMessage message(5, 0);
	NetworkTransport *transport = m_transport;
	EnterCriticalSection(&transport->m_lock);
	transport->Send(m_hostConnection, &message, 1);
	LeaveCriticalSection(&transport->m_lock);
	if (!m_isHost)
		m_unk18 = false;
	EnterCriticalSection(&transport->m_lock);
	for (unsigned int i = 0; i < transport->m_connections.GetCount(); i++)
		transport->m_connections[i]->m_disconnect = true;
	LeaveCriticalSection(&transport->m_lock);
}
