// The network thread and what the game asks of it.
// File name: inferred (0x494650..0x496630 are neighbours and most share the class NetworkManager).
#ifndef WIN32
#define WIN32		// as the projects of Visual C++ do. Without it WSAEVENT of winsock2.h is a DWORD
#endif
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <windows.h>
#include <winsock2.h>
#include "Network.h"
#include "CommandLine.h"
#include "Random.h"
#include "Settings.h"
#include <new>

NetworkManager *g_network;
unsigned int g_numNetworkUsers;
NetworkClock g_networkClock;
Heap g_receivedMessageHeap;
char g_transportMemory[sizeof(NetworkTransport)];
const char *g_networkVersion = "FO02";
NetId g_unk6B3260;

// FUNCTION: FLATOUT 0x004580d0
// name: string - "HostIsConnected", the script function 0x498ba0 only returns its result
bool NetworkManager::HostIsConnected()
{
	NetworkManager *network = g_network;
	NetworkLock transport(network->m_transport);
	if (network->m_isHost)
		return true;
	return !transport->IsDisconnected(network->m_hostConnection);
}

// FUNCTION: FLATOUT 0x00494650
// name: inferred - constructor
NetworkClock::NetworkClock()
	: m_totalTime(0), m_synchronized(false)
{
	m_limitCountdown = 0;
	m_delayLimit = -1;
	m_timer.Update();
	m_numSmallCorrections = 0;
}

// FUNCTION: FLATOUT 0x00494780
// name: inferred - time since the last call, by the clock that agrees with that of the host
void NetworkTimer::Update()
{
	g_networkClock.Update();
	unsigned int time = g_networkClock.GetTotalTime();
	m_frameTime = time - m_time;
	if (m_time > time)
		m_frameTime = 0;
	m_frameSeconds = m_frameTime * 0.001f;
	m_time += m_frameTime;
}

// FUNCTION: FLATOUT 0x00494800
// name: inferred - brings m_totalTime closer to that of the host, 0x4966b0 calls it for the answer to a PingMessage
void NetworkClock::Synchronize(const PingAnswerMessage *message)
{
	EnterCriticalSection(&m_lock);
	int answerDelay = message->m_delay;
	int delay = m_timer.m_time - message->m_time - answerDelay;
	if (delay > 2000)
		return;
	m_delays.Add(delay);
	if (m_limitCountdown == 0)
	{
		m_delayLimit = GetSmallestDelay((unsigned int)(m_delays.GetCount() * 0.5f));
		m_limitCountdown = 5;
	}
	else
		m_limitCountdown--;
	if (delay <= m_delayLimit)
	{
		m_corrections.Add(delay / 2 + message->m_totalTime - m_totalTime + answerDelay);
		int size = abs(m_corrections.GetAverage());
		if (size < 10)
			m_numSmallCorrections++;
		else
			m_numSmallCorrections = 0;
		if (size > 0)
		{
			m_totalTime += m_corrections.GetAverage();
			m_corrections.Clear();
		}
		m_synchronized = m_numSmallCorrections > 25;
	}
	LeaveCriticalSection(&m_lock);
}

// FUNCTION: FLATOUT 0x004949d0
// name: inferred - so many of the last delays are not longer
int NetworkClock::GetSmallestDelay(int count) const
{
	if (count == 0)
		count = 1;
	int numValues = m_delays.GetCount();
	int values[65];
	int *value = &values[1];
	for (RingBufferIterator<int, 64> i = m_delays.m_first; i != m_delays.m_last; ++i)
		*value++ = *i;

	// Selection by partitions as in "select" of Numerical Recipes in C, only the part that holds the wanted place is looked at again.
	int left = 1;
	int right = numValues;
	while (right > left + 1)
	{
		std::swap(values[(left + right) >> 1], values[left + 1]);
		if (values[left] > values[right])
			std::swap(values[left], values[right]);
		if (values[left + 1] > values[right])
			std::swap(values[left + 1], values[right]);
		if (values[left] > values[left + 1])
			std::swap(values[left], values[left + 1]);
		int i = left + 1;
		int j = right;
		int middle = values[left + 1];
		for (;;)
		{
			do
				i++;
			while (values[i] < middle);
			do
				j--;
			while (values[j] > middle);
			if (j < i)
				break;
			std::swap(values[i], values[j]);
		}
		values[left + 1] = values[j];
		values[j] = middle;
		if (j >= count)
			right = j - 1;
		if (j <= count)
			left = i;
	}
	if (right == left + 1 && values[right] < values[left])
		std::swap(values[left], values[right]);
	return values[count];
}

// FUNCTION: FLATOUT 0x00494b30
// name: inferred - decides which connections may send a packet now
void SendRateList::Update(int time)
{
	m_time += time;
	if (!m_started)
		Start(m_time);
	for (unsigned int i = 0; i < m_rates.GetCount(); i++)
	{
		SendRate *rate = m_rates[i];
		rate->m_time = m_time;
		if (!rate->m_ready)
		{
			if (m_time >= rate->m_nextTime)
			{
				if (m_time - rate->m_nextTime > 200)
					rate->m_nextTime = m_time;
				rate->m_nextTime += g_settings.m_frameSendInterval;
				rate->m_ready = true;
			}
			else
				rate->m_ready = false;
		}
	}
}

// FUNCTION: FLATOUT 0x00494bb0
// name: inferred - spreads the packets of all connections over the interval
void SendRateList::Start(int time)
{
	unsigned int step = 0;
	if (m_rates.GetCount() > 0)
		step = 100 / m_rates.GetCount();
	for (unsigned int i = 0; i < m_rates.GetCount(); i++)
		m_rates[i]->m_nextTime = time - g_settings.m_frameSendInterval + i * step;
	m_started = true;
}

bool g_firewallChecked;

// FUNCTION: FLATOUT 0x00494c00
// name: inferred - constructor
NetworkManager::NetworkManager()
	: m_thread(NULL), m_stopEvent(NULL), m_isHost(false), m_joining(false), m_searching(false), m_unkF(false), m_unk10(false),
	m_hostConnection(-1), m_unk18(false), m_ownConnection(-1), m_unk54(false), m_unk55(false), m_frameTime(0), m_unkE0(0), m_joinedTime(0), m_numSearches(0)
{
	if (!g_firewallChecked && g_settings.m_firewallCheck)
	{
		ShowWindow(g_window, SW_MINIMIZE);
		ShowCursor(TRUE);
	}
	m_transport.m_transport = new (g_transportMemory) NetworkTransport;
	m_transport->m_socket = &m_socket;
	m_pingAllEvent.Set(this, &NetworkManager::SendPingToAll);
	m_pingAllEvent.m_interval = g_settings.m_pingInterval;
	m_pingAllEvent.Restart();
	m_pingEvent.Set(this, &NetworkManager::SendPing);
	m_pingEvent.m_interval = g_settings.m_frameSendInterval;
	m_pingEvent.Restart();
	m_keepAliveEvent.Set(this, &NetworkManager::SendKeepAlive);
	m_keepAliveEvent.m_interval = 500;
	m_keepAliveEvent.Restart();
	m_joinEvent.Set(this, &NetworkManager::SendJoin);
	m_joinEvent.m_interval = 500;
	m_joinEvent.m_active = false;
	m_searchEvent.Set(this, &NetworkManager::SearchSessions);
	m_searchEvent.m_interval = 500;
	m_searchEvent.m_active = false;

	m_socket.Open(false);
	bool broadcast = true;
	if (g_commandLine->Find("-host") != -1)
		broadcast = false;
	m_broadcastSocket.Open(broadcast);
	bool bound = m_socket.Bind(GetLocalAddress(htons((unsigned short)g_settings.m_port)));
	bound |= m_broadcastSocket.Bind(GetLocalAddress(htons((unsigned short)g_settings.m_broadcastPort)));
	m_searchId[0] = GetRandom();
	m_searchId[1] = GetRandom();
	if (bound)
	{
		m_stopEvent = CreateEvent(NULL, FALSE, FALSE, NULL);
		m_thread = CreateThread(NULL, 0, Thread, this, 0, &m_threadId);
		SetThreadPriority(m_thread, THREAD_PRIORITY_TIME_CRITICAL);
	}
	memset(&g_unk6B3260, 0, sizeof(g_unk6B3260));
	m_sessionFound = NULL;
	m_sessionFoundObject = NULL;
	m_searchCompleted = NULL;
	m_searchCompletedObject = NULL;
	m_getSessionInfoObject = NULL;
	m_getSessionInfo = NULL;
	if (!g_firewallChecked && g_settings.m_firewallCheck)
	{
		ShowCursor(FALSE);
		ShowWindow(g_window, SW_SHOWNORMAL);
		g_firewallChecked = true;
	}
}

// FUNCTION: FLATOUT 0x00495080
// name: inferred - destructor
NetworkManager::~NetworkManager()
{
	if (m_thread)
	{
		SetEvent(m_stopEvent);
		WaitForSingleObject(m_thread, INFINITE);
		CloseHandle(m_thread);
		CloseHandle(m_stopEvent);
	}
	m_socket.Close();
	m_broadcastSocket.Close();
	for (unsigned int i = 0; i < m_handlers.GetCount(); i++)
		delete m_handlers[i];
	m_transport->~NetworkTransport();
}

// FUNCTION: FLATOUT 0x004951a0
// name: inferred - the host always gets the number 0
int NetworkManager::Connect(const NetId &netId)
{
	m_hostConnection = m_transport->AddConnection(netId, 0, false);
	return m_hostConnection;
}

// FUNCTION: FLATOUT 0x00495220
// name: inferred - a client waits 2 seconds for the other clients that the host has named
bool NetworkManager::IsJoined()
{
	NetworkTransport *transport = m_transport;
	EnterCriticalSection(&transport->m_lock);
	bool joined;
	if (!m_isHost)
		joined = m_unk18 && m_joinedTime > 2000 && m_newConnections.IsEmpty();
	else
		joined = m_unk18;
	LeaveCriticalSection(&transport->m_lock);
	return joined;
}

// FUNCTION: FLATOUT 0x00495290
// name: inferred - called by SystemLinkSessionList::Refresh 0x49ca00 and then by m_searchEvent, five times in all
void NetworkManager::SearchSessions()
{
	if (m_numSearches == 0)
	{
		m_numSearches = 5;
		m_searchEvent.m_active = true;
		m_searching = true;
	}
	else if (--m_numSearches == 0)
	{
		m_searchEvent.m_active = false;
		m_searching = false;
		if (m_searchCompleted && m_searchCompletedObject)
			m_searchCompleted(m_searchCompletedObject);
		return;
	}
	SearchMessage message;
	message.m_version = *(const int *)g_networkVersion;
	message.m_searchId[0] = m_searchId[0];
	message.m_searchId[1] = m_searchId[1];
	m_broadcastSocket.SendTo(&message, sizeof(message), GetBroadcastAddress(htons((unsigned short)g_settings.m_broadcastPort)));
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

// FUNCTION: FLATOUT 0x00495400
// name: inferred - function of m_joinEvent, gives up after 20 times
void NetworkManager::SendJoin()
{
	if (++m_numJoins > 20)
	{
		m_joinEvent.m_active = false;
		m_joining = false;
		Disconnect();
		return;
	}
	NetworkTransport *transport = m_transport;
	EnterCriticalSection(&transport->m_lock);
	transport->Send(m_hostConnection, &m_joinMessage, 0);
	LeaveCriticalSection(&m_transport->m_lock);
}

// FUNCTION: FLATOUT 0x00495460
// name: inferred - the host answers when a machine looks for sessions, the other one hands on the answers
void NetworkManager::ReceiveSearch()
{
	bool readable = true;
	if (!m_broadcastSocket.Select(&readable, NULL, NULL, 0) || !readable)
		return;
	sockaddr_in address;
	char data[256];
	int size = m_broadcastSocket.ReceiveFrom(data, sizeof(data), &address);
	if (size == sizeof(SearchMessage))
	{
		SearchMessage *search = (SearchMessage *)data;
		if (search->m_type == 0x12 && m_isHost && m_unkF && memcmp(&search->m_version, g_networkVersion, sizeof(search->m_version)) == 0)
		{
			SearchAnswerMessage answer;
			if (m_getSessionInfo && m_getSessionInfoObject)
			{
				answer.m_version = *(const int *)g_networkVersion;
				answer.m_info = m_getSessionInfo(m_getSessionInfoObject);
				answer.m_info.m_info.m_netId = GetOwnNetId();
				answer.m_searchId[0] = search->m_searchId[0];
				answer.m_searchId[1] = search->m_searchId[1];
				if (g_commandLine->Find("-host") == -1)
					address = GetBroadcastAddress(htons((unsigned short)g_settings.m_broadcastPort));
				m_broadcastSocket.SendTo(&answer, sizeof(answer), address);
			}
		}
	}
	else if (size == sizeof(SearchAnswerMessage))
	{
		SearchAnswerMessage *answer = (SearchAnswerMessage *)data;
		if (answer->m_type == 0x13 && !m_isHost && m_searching && memcmp(&answer->m_version, g_networkVersion, sizeof(answer->m_version)) == 0
			&& answer->m_searchId[0] == m_searchId[0] && answer->m_searchId[1] == m_searchId[1])
		{
			if (m_sessionFoundObject && m_sessionFound)
				m_sessionFound(m_sessionFoundObject, &answer->m_info);
		}
	}
}

// FUNCTION: FLATOUT 0x00495690
// name: inferred - called by Network::Update
void NetworkManager::Update(int time)
{
	if (time > 50)
		time = 50;
	m_frameTime = time;
	if (m_unk18)
	{
		if (m_joinedTime < 10000)
		{
			m_joinedTime += time;
			EnterCriticalSection(&m_transport->m_lock);
			int *connection = m_newConnections.m_begin;
			while (connection != m_newConnections.m_end)
			{
				if (m_transport->GetUnk38FD(*connection))
					m_newConnections.Remove(connection);
				else
					connection++;
			}
			if (m_joinedTime >= 10000 && !m_newConnections.IsEmpty())
			{
				bool failed = false;
				for (unsigned int i = 0; i < m_newConnections.GetCount(); i++)
				{
					if (!m_transport->IsDisconnected(m_newConnections[i]))
						failed = true;
				}
				m_newConnections.Clear();
				if (failed)
					Disconnect();
			}
			LeaveCriticalSection(&m_transport->m_lock);
		}
		if (!IsJoined() && m_joinedTime > 10000)
			Disconnect();
	}
	ReceiveSearch();
	EnterCriticalSection(&m_transport->m_lock);
	MessageSender sender;
	NetworkMessage *message = GetNextMessage(&sender);
	while (message)
	{
		for (unsigned int i = 0; i < m_handlers.GetCount(); i++)
			m_handlers[i]->Handle(message, sender);
		message = GetNextMessage(&sender);
	}
	if (m_isHost && m_unk54 && !m_unk55)
	{
		bool ready = true;
		for (int i = 0; i < (int)m_transport->m_connections.GetCount(); i++)
		{
			int connection = m_transport->m_connections[i]->m_id;
			if (!m_transport->IsDisconnected(connection))
				ready = false;
		}
		if (ready)
			m_unk55 = true;
	}
	if (!m_isHost && m_unk54 && !m_unk55)
	{
		bool ready = true;
		for (int i = 0; i < (int)m_transport->m_connections.GetCount(); i++)
		{
			int connection = m_transport->m_connections[i]->m_id;
			if (m_unk58.Find(connection) == m_unk58.GetEnd() && !m_transport->IsDisconnected(connection))
				ready = false;
		}
		if (ready)
		{
			m_unk55 = true;
			NetworkMessage answer(7, 0);
			Send(m_hostConnection, &answer, 1);
		}
	}
	LeaveCriticalSection(&m_transport->m_lock);
	m_pingAllEvent.Update(time);
	m_pingEvent.Update(time);
	m_keepAliveEvent.Update(time);
	if (m_joining)
		m_joinEvent.Update(time);
	m_searchEvent.Update(time);
	m_unk10 = false;
}

// FUNCTION: FLATOUT 0x00495b40
// name: inferred - hands the time on to the messages about the race
void NetworkManager::UpdateRace(int time)
{
	NetworkTransport *transport = m_transport;
	EnterCriticalSection(&transport->m_lock);
	transport->m_raceMessages.Update(time);
	LeaveCriticalSection(&transport->m_lock);
}

// FUNCTION: FLATOUT 0x00495b70
// name: inferred - handles the messages between the machines itself, every message also goes to the caller
NetworkMessage *NetworkManager::GetNextMessage(MessageSender *sender)
{
	NetworkTransport *transport = m_transport;
	EnterCriticalSection(&transport->m_lock);
	NetworkMessage *message = transport->GetNextMessage(sender);
	if (message)
	{
		if (!m_isHost)
		{
			switch (message->m_type)
			{
			case 4:
				OnJoined(MessagePointer<ConnectionMessage>(message));
				break;
			case 13:
				OnNetId(MessagePointer<NetIdMessage>(message));
				break;
			case 6:
				OnStartRace(MessagePointer<NetworkMessage>(message), *sender);
				break;
			case 8:
				OnEndRace(MessagePointer<NetworkMessage>(message));
				break;
			case 14:
				OnConnectionLost(MessagePointer<ConnectionMessage>(message));
				break;
			case 5:
				OnDisconnect(MessagePointer<NetworkMessage>(message), *sender);
				break;
			}
		}
		else
		{
			switch (message->m_type)
			{
			case 14:
				OnConnectionLost(MessagePointer<ConnectionMessage>(message));
				break;
			case 7:
				OnRaceReady(MessagePointer<NetworkMessage>(message), *sender);
				break;
			case 5:
				OnDisconnect(MessagePointer<NetworkMessage>(message), *sender);
				break;
			}
		}
	}
	LeaveCriticalSection(&m_transport->m_lock);
	return message;
}

// FUNCTION: FLATOUT 0x00495c70
// name: inferred - function of the first event, the host has its own
void NetworkManager::SendPingToAll()
{
	PingMessage message;
	FixedArray<int, 8> excluded;
	excluded.Add(m_hostConnection);
	SendToAll(&message, 0, excluded);
}

// FUNCTION: FLATOUT 0x00495cd0
// name: inferred - function of the second event, measures the time of the host
void NetworkManager::SendPing()
{
	if (!m_isHost && m_hostConnection != -1 && m_unk18)
	{
		PingMessage message;
		Send(m_hostConnection, &message, 0);
	}
}

// FUNCTION: FLATOUT 0x00495d30
// name: inferred - function of the third event, a message without contents
void NetworkManager::SendKeepAlive()
{
	if (m_unk18)
	{
		NetworkMessage message(11, 0);
		SendToAll(&message, 1, g_noConnections);
	}
}

// FUNCTION: FLATOUT 0x00495d70
// name: inferred - message 13, the host names another client
void NetworkManager::OnNetId(MessagePointer<NetIdMessage> message)
{
	NetworkTransport *transport = m_transport;
	EnterCriticalSection(&transport->m_lock);
	if (m_ownConnection != message->m_connection)
	{
		if (transport->AddConnection(message->m_netId, message->m_connection, false) == -1)
			Disconnect();
		else if (m_joinedTime < 2000)
			m_newConnections.Add(message->m_connection);
	}
	LeaveCriticalSection(&m_transport->m_lock);
}

// FUNCTION: FLATOUT 0x00495df0
// name: inferred - message 4, the answer to JoinMessage
void NetworkManager::OnJoined(MessagePointer<ConnectionMessage> message)
{
	m_ownConnection = message->m_connection;
	m_joining = false;
	m_unk18 = true;
	m_joinedTime = 0;
	DisconnectFrom(message->m_connection);
}

// FUNCTION: FLATOUT 0x00495e30
// name: inferred - message 14, a machine has left
void NetworkManager::OnConnectionLost(MessagePointer<ConnectionMessage> message)
{
	NetworkTransport *transport = m_transport;
	EnterCriticalSection(&transport->m_lock);
	if (message->m_connection == m_ownConnection)
		Disconnect();
	else
		transport->Disconnect(message->m_connection);
	LeaveCriticalSection(&m_transport->m_lock);
}

// FUNCTION: FLATOUT 0x00495e80
// name: inferred - message 5, the machine that sent it leaves
void NetworkManager::OnDisconnect(MessagePointer<NetworkMessage> message, const MessageSender &sender)
{
	NetworkTransport *transport = m_transport;
	EnterCriticalSection(&transport->m_lock);
	transport->Disconnect(sender.m_connection);
	LeaveCriticalSection(&transport->m_lock);
	ConnectionMessage answer(14, sender.m_connection);
	EnterCriticalSection(&transport->m_lock);
	transport->SendToAll(g_noConnections, &answer, 1);
	LeaveCriticalSection(&transport->m_lock);
}

// FUNCTION: FLATOUT 0x00495ee0
// name: inferred - message 6. A client passes on that of the host and tells the host when it has got it from all other machines
void NetworkManager::OnStartRace(MessagePointer<NetworkMessage> message, const MessageSender &sender)
{
	m_unk54 = true;
	m_transport.Lock();
	int connection = sender.m_connection;
	if (connection == m_hostConnection)
	{
		NetworkMessage answer(6, 0);
		SendToAll(&answer, 1, g_noConnections);
	}
	m_transport->m_unkA694 = false;
	bool ready = true;
	for (int i = 0; i < (int)m_transport->m_connections.GetCount(); i++)
	{
		int id = m_transport->m_connections[i]->m_id;
		if (m_unk58.Find(id) == m_unk58.GetEnd() && !m_transport->IsDisconnected(id))
		{
			if (id == connection)
				m_unk58.Add(id);
			else
				ready = false;
		}
	}
	if (ready)
	{
		m_unk55 = true;
		NetworkMessage answer(7, 0);
		Send(m_hostConnection, &answer, 1);
	}
	LeaveCriticalSection(&m_transport->m_lock);
}

// FUNCTION: FLATOUT 0x00496010
// name: inferred - message 7, a client is ready for the race
void NetworkManager::OnRaceReady(MessagePointer<NetworkMessage> message, const MessageSender &sender)
{
	NetworkTransport *transport = m_transport;
	m_unk54 = true;
	EnterCriticalSection(&transport->m_lock);
	bool ready = true;
	for (int i = 0; i < (int)m_transport->m_connections.GetCount(); i++)
	{
		int id = m_transport->m_connections[i]->m_id;
		if (m_unk94.Find(id) == m_unk94.GetEnd() && !m_transport->IsDisconnected(id))
		{
			if (id == sender.m_connection)
				m_unk94.Add(id);
			else
				ready = false;
		}
	}
	if (ready)
		m_unk55 = true;
	LeaveCriticalSection(&m_transport->m_lock);
}

// FUNCTION: FLATOUT 0x004960e0
// name: inferred - message 8, see 0x496630
void NetworkManager::OnEndRace(MessagePointer<NetworkMessage> message)
{
	NetworkTransport *transport = m_transport;
	EnterCriticalSection(&transport->m_lock);
	m_unk54 = false;
	m_unk55 = false;
	m_unk58.Clear();
	m_unk94.Clear();
	transport->m_unkA694 = true;
	LeaveCriticalSection(&m_transport->m_lock);
}

// FUNCTION: FLATOUT 0x00496130
// name: inferred - the host makes a connection to a client and tells everybody. Takes the addresses that the client has given and the one that
// its message came from
int NetworkManager::AddClient(const NetId &netId, const NetId &sender)
{
	NetId clientId = netId;
	NetworkTransport *transport = m_transport;
	EnterCriticalSection(&transport->m_lock);
	int connection = transport->FindNetId(clientId);
	if (connection == -1)
	{
		NetId allAddresses;
		int count = 0;
		allAddresses.m_address = netId.m_address;
		int i;
		for (i = 0; i < 4; i++)
		{
			if (netId.m_addresses[i] && netId.m_ports[i])
			{
				allAddresses.m_addresses[count] = netId.m_addresses[i];
				allAddresses.m_ports[count] = netId.m_ports[i];
				count++;
			}
		}
		for (i = 0; i < 4; i++)
		{
			if (sender.m_addresses[i] && sender.m_ports[i] && !netId.Contains(sender.m_addresses[i], sender.m_ports[i]) && count < 4)
			{
				allAddresses.m_addresses[count] = sender.m_addresses[i];
				allAddresses.m_ports[count] = sender.m_ports[i];
				count++;
			}
		}
		clientId = allAddresses;
		connection = transport->AddConnection(clientId, -1, false);
		if (connection != -1)
		{
			ConnectionMessage answer(4, connection);
			EnterCriticalSection(&transport->m_lock);
			transport->Send(connection, &answer, 1);
			LeaveCriticalSection(&transport->m_lock);
			NetIdMessage message;
			message.m_connection = connection;
			message.m_netId = clientId;
			EnterCriticalSection(&transport->m_lock);
			transport->SendToAll(g_noConnections, &message, 1);
			LeaveCriticalSection(&transport->m_lock);
			for (i = 0; i < (int)transport->m_connections.GetCount(); i++)
			{
				message.m_connection = transport->m_connections[i]->m_id;
				message.m_netId = transport->m_connections[i]->m_netId;
				EnterCriticalSection(&transport->m_lock);
				transport->Send(connection, &message, 1);
				LeaveCriticalSection(&transport->m_lock);
			}
		}
	}
	LeaveCriticalSection(&transport->m_lock);
	return connection;
}

// FUNCTION: FLATOUT 0x004964a0
// name: inferred - to one machine
void NetworkManager::Send(int connection, const NetworkMessage *message, int reliable)
{
	NetworkTransport *transport = m_transport;
	EnterCriticalSection(&transport->m_lock);
	transport->Send(connection, message, reliable);
	LeaveCriticalSection(&transport->m_lock);
}

// FUNCTION: FLATOUT 0x004964d0
// name: inferred - to every machine that is not in the list
void NetworkManager::SendToAll(const NetworkMessage *message, int reliable, const FixedArray<int, 8> &excluded)
{
	m_transport.Lock();
	m_transport->SendToAll(excluded, message, reliable);
	m_transport.Unlock();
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
	m_transport.Lock();
	NetworkMessage *message = m_transport->m_raceMessages.GetNext();
	LeaveCriticalSection(&m_transport->m_lock);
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

// FUNCTION: FLATOUT 0x004966b0
// name: inferred - passed to CreateThread in 0x494c00, sends and receives all packets
DWORD WINAPI NetworkManager::Thread(void *parameter)
{
	NetworkManager *network = (NetworkManager *)parameter;
	g_networkClock.Update();
	HANDLE stopEvent = network->m_stopEvent;
	while (WaitForSingleObject(stopEvent, 0) != WAIT_OBJECT_0)
	{
		NetworkTransport *transport = network->m_transport;
		transport->SendPackets();
		EnterCriticalSection(&transport->m_lock);
		g_networkClock.Update();
		transport->CollectPackets();
		MessageSender sender;
		NetworkMessage *message = transport->GetNextNewMessage(&sender);
		while (message)
		{
			if (message->m_type == 10 && !network->m_isHost && sender.m_connection == network->m_hostConnection)
				g_networkClock.Synchronize((PingAnswerMessage *)message);
			message = transport->GetNextNewMessage(&sender);
		}
		LeaveCriticalSection(&transport->m_lock);
	}
	return 0;
}

// FUNCTION: FLATOUT 0x004967c0
// name: inferred - called by the constructor of Session
void NetworkManager::Create()
{
	if (!g_network && g_numNetworkUsers == 0)
		g_network = new NetworkManager;
	g_numNetworkUsers++;
}
