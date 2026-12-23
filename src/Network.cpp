// The network thread and what the game asks of it.
// File name: inferred (0x495290..0x495ed0 are neighbours and share the class).
#include "Network.h"

NetworkManager *g_network;
NetworkClock g_networkClock;
Heap g_receivedMessageHeap;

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

// FUNCTION: FLATOUT 0x00496510
// name: inferred - the results of the drivers send with it (0x492280, 0x493310, 0x493ea0)
void NetworkManager::SendRaceMessage(const RaceMessage *message)
{
	NetworkTransport *transport = m_transport;
	EnterCriticalSection(&transport->m_lock);
	RaceMessages &messages = transport->m_raceMessages;
	messages.SetTime(message->m_time);
	messages.Send(message);
	LeaveCriticalSection(&transport->m_lock);
}

// FUNCTION: FLATOUT 0x00496560
// name: inferred - only the results of the drivers take them (0x492770, 0x4936b0, 0x494070). NULL if there is none
NetworkMessage *NetworkManager::GetRaceMessage()
{
	NetworkTransport *transport = m_transport;
	EnterCriticalSection(&transport->m_lock);
	NetworkMessage *message = transport->m_raceMessages.GetNext();
	LeaveCriticalSection(&transport->m_lock);
	return message;
}

// FUNCTION: FLATOUT 0x004965c0
// name: inferred - called by GameSpySession::StartRace 0x4a5cf0. Tells all clients
void NetworkManager::StartRace()
{
	NetworkTransport *transport = m_transport;
	EnterCriticalSection(&transport->m_lock);
	m_unk54 = true;
	NetworkMessage message(6, 0);
	EnterCriticalSection(&transport->m_lock);
	transport->SendToAll(g_noConnections, &message, 1);
	LeaveCriticalSection(&transport->m_lock);
	m_unk58.Clear();
	m_unk94.Clear();
	m_transport->m_unkA694 = false;
	LeaveCriticalSection(&m_transport->m_lock);
}

// FUNCTION: FLATOUT 0x00496630
// name: inferred - called by 0x498210 at the end of the race. Tells all clients
void NetworkManager::Unk496630()
{
	EnterCriticalSection(&m_transport->m_lock);
	m_unk58.Clear();
	m_unk94.Clear();
	m_unk54 = false;
	m_unk55 = false;
	NetworkTransport *transport = m_transport;
	transport->m_unkA694 = true;
	NetworkMessage message(8, 0);
	EnterCriticalSection(&transport->m_lock);
	transport->SendToAll(g_noConnections, &message, 1);
	LeaveCriticalSection(&transport->m_lock);
	LeaveCriticalSection(&transport->m_lock);
}
