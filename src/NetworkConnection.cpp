// Packets and the connection to one other machine.
// File name: inferred (functions 0x4a23e0..0x4a3cb0 work on the class with the vtable 0x663f20).
#include <winsock2.h>
#include "Network.h"
#include <algorithm>

MemoryPool g_connectionPool;
MemoryPool g_packetPool;
CRITICAL_SECTION g_packetLock;

// FUNCTION: FLATOUT 0x004a10e0
// name: inferred - the last user deletes the packet
void NetworkPacket::Release()
{
	EnterCriticalSection(&g_packetLock);
	if (--m_numReferences <= 0)
		Destroy(this);
	LeaveCriticalSection(&g_packetLock);
}

// FUNCTION: FLATOUT 0x004a1120
// name: inferred - gives the memory back to the pool
void NetworkPacket::Destroy(NetworkPacket *packet)
{
	memset(packet, 0xDD, sizeof(NetworkPacket));
	g_packetPool.Free(packet);
}

// FUNCTION: FLATOUT 0x004a23e0
// name: inferred - replaces the lowest byte of a number and corrects the rest when the byte went past its end
void UnwrapSequence(unsigned int *sequence, unsigned char low)
{
	if (low < 0x40 && (*sequence & 0xFF) >= 0x80)
		*sequence += 0xFF;
	else if (low >= 0x80 && (*sequence & 0xFF) < 0x40)
		*sequence -= 0xFF;
	*sequence &= ~0xFF;
	*sequence |= low;
}

// FUNCTION: FLATOUT 0x004a2430
// name: inferred - an empty packet with one reference
NetworkPacket *NetworkPacket::Create(int id, bool reliable)
{
	EnterCriticalSection(&g_packetLock);
	NetworkPacket *packet = (NetworkPacket *)g_packetPool.Alloc();
	if (packet)
	{
		packet->m_numReferences = 1;
		packet->m_reliable = reliable;
		packet->m_sequence = id;
		packet->m_size = 0;
		packet->m_writePosition = 0;
		packet->m_position = 0;
		packet->m_unk6 = 0;
		packet->m_id = id;
	}
	LeaveCriticalSection(&g_packetLock);
	return packet;
}

// FUNCTION: FLATOUT 0x004a2f50
// name: inferred - packets that need an order come first. Messages about the race go to m_raceNode
NetworkPacket *NetworkConnection::GetNextPacket()
{
	NetworkPacket *packet = m_receivedReliable.GetFirst();
	if (packet)
	{
		m_receivedReliable.RemoveFirst();
		packet->Rewind();
		for (NetworkMessage *message = packet->GetNextMessage(); message; message = packet->GetNextMessage())
		{
			if (message->m_type > 0x71)
				m_raceNode.Receive(message, m_id, 0);
		}
		packet->Rewind();
		return packet;
	}
	if (!m_received.IsEmpty())
	{
		packet = *m_received.m_first;
		m_received.Pop();
		return packet;
	}
	return NULL;
}

// FUNCTION: FLATOUT 0x004a3040
// name: inferred - puts the message in a packet with enough room, packets that need an order are only filled at the end of the queue
void NetworkConnection::Send(const NetworkMessage *message, int reliable)
{
	if (m_disconnect)
		return;
	if (!m_unk38FD && (message->m_type == 9 || message->m_type == 11))
		return;
	RingBuffer<NetworkPacket *, NUM_QUEUED_PACKETS> *queue;
	int *nextId;
	RingBufferIterator<NetworkPacket *, NUM_QUEUED_PACKETS> position;
	if (reliable)
	{
		queue = &m_reliable;
		nextId = &m_nextReliableId;
		position = queue->m_last;
		if (!queue->IsEmpty())
			--position;
	}
	else
	{
		queue = &m_unreliable;
		nextId = &m_nextUnreliableId;
		position = queue->m_first;
	}
	for (;;)
	{
		if (position == queue->m_last)
		{
			NetworkPacket *packet = NetworkPacket::Create(*nextId, reliable != 0);
			if (!packet)
				break;
			(*nextId)++;
			queue->Push(packet);
			position = queue->m_last;
			--position;
		}
		NetworkPacket *packet = *position;
		if (message->m_subType + 2 <= PACKET_DATA_SIZE - packet->m_writePosition)
		{
			memcpy(&packet->m_data[packet->m_writePosition], message, message->m_subType + 2);
			packet->m_writePosition += message->m_subType + 2;
			packet->m_size = packet->m_writePosition;
			return;
		}
		++position;
	}
	m_disconnect = true;
}

// FUNCTION: FLATOUT 0x004a31c0
// name: inferred - see NetworkManager::RemoveCarMessage
void NetworkConnection::RemoveCarMessage(CarMessageBuffer *message)
{
	m_carMessages.Remove(std::find(m_carMessages.m_begin, m_carMessages.m_end, message));
}

// FUNCTION: FLATOUT 0x004a3850
// name: inferred - the other machine has got a packet, it need not be sent again
void NetworkConnection::Confirm(const PacketReceivedMessage *message)
{
	int id = message->m_packetId;
	for (SentPacket *sent = m_sent.m_begin; sent != m_sent.m_end; sent++)
	{
		NetworkPacket *packet = sent->m_packet;
		if (packet->m_id == id)
		{
			packet->Release();
			m_sent.Remove(sent);
			return;
		}
	}
}

// FUNCTION: FLATOUT 0x004a38e0
// name: inferred - fills in the time in the messages that measure the delay
void NetworkPacket::SetTime(int time)
{
	Rewind();
	for (NetworkMessage *message = GetNextMessage(); message; message = GetNextMessage())
	{
		if (message->m_type == 9)
			((PingMessage *)message)->m_time = time;
		else if (message->m_type == 10)
			((PingAnswerMessage *)message)->m_delay = time - ((PingAnswerMessage *)message)->m_delay;
	}
	Rewind();
}

// FUNCTION: FLATOUT 0x004a3940
// name: inferred - moves the addresses of one network to the other list
void TakeAddresses(int *count, NetId *source, NetId *destination, unsigned long network, unsigned long mask)
{
	network = htonl(network);
	mask = htonl(mask);
	for (int i = 0; i < 4; i++)
	{
		if ((source->m_addresses[i] & mask) == network)
		{
			destination->m_addresses[*count] = source->m_addresses[i];
			destination->m_ports[*count] = source->m_ports[i];
			source->m_addresses[i] = 0;
			source->m_ports[i] = 0;
			(*count)++;
		}
	}
}

// FUNCTION: FLATOUT 0x004a39c0
// name: inferred - addresses of a private network come first if this machine is in the same kind of network
void NetworkConnection::SortAddresses()
{
	m_addressIndex = 0;
	NetId own = GetOwnNetId();
	NetId rest = m_netId;
	bool isClassC = HasAddress(own, 0xC0A80000, 0xFFFF0000);
	bool isClassA = HasAddress(own, 0x0A000000, 0xFF000000);
	bool isClassB = HasAddress(own, 0xAC100000, 0xFFF00000);
	int count = 0;
	if (isClassC)
		TakeAddresses(&count, &rest, &m_netId, 0xC0A80000, 0xFFFF0000);
	if (isClassA)
		TakeAddresses(&count, &rest, &m_netId, 0x0A000000, 0xFF000000);
	if (isClassB)
		TakeAddresses(&count, &rest, &m_netId, 0xAC100000, 0xFFF00000);
	for (int i = 0; i < 4; i++)
	{
		if (rest.m_addresses[i])
		{
			m_netId.m_addresses[count] = rest.m_addresses[i];
			m_netId.m_ports[count] = rest.m_ports[i];
			count++;
		}
	}
	for (; count < 4; count++)
	{
		m_netId.m_addresses[count] = 0;
		m_netId.m_ports[count] = 0;
	}
}

// FUNCTION: FLATOUT 0x004a3bc0
// name: inferred - takes the next address of the machine that is not empty
void NetworkConnection::UseNextAddress()
{
	if (!m_unk38FD)
	{
		do
		{
			m_address = m_netId.m_addresses[m_addressIndex];
			m_port = m_netId.m_ports[m_addressIndex];
			m_addressIndex++;
			if (m_addressIndex >= 4)
				m_addressIndex = 0;
		}
		while (!m_address && !m_port);
	}
}

// FUNCTION: FLATOUT 0x004a3c10
// name: inferred - takes the address of the next connection that works, without one the connection is lost
void NetworkConnection::UseOtherConnection()
{
	int index = m_transport->FindConnection(m_otherConnection);
	if (index == -1)
		index = 0;
	int start = index;
	do
	{
		index++;
		if (index >= (int)m_transport->m_connections.GetCount())
			index = 0;
		NetworkConnection *connection = m_transport->m_connections[index];
		if (connection != this && connection->m_unk38FE && !connection->m_disconnect)
		{
			m_otherConnection = connection->m_id;
			m_address = connection->m_address;
			m_port = (unsigned short)connection->m_port;
			return;
		}
	}
	while (index != start);
	m_disconnect = true;
}

// FUNCTION: FLATOUT 0x004a3cb0
// name: inferred - constructor, no packet has arrived
PacketWindow::PacketWindow()
{
	m_packets.m_end = m_packets.m_begin + NUM_QUEUED_PACKETS;
	m_first = 0;
	m_nextId = 0;
	for (int i = 0; i < NUM_QUEUED_PACKETS; i++)
		m_packets[i] = NULL;
}
