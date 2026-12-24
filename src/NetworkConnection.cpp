// Packets and the connection to one other machine.
// File name: inferred (functions 0x4a23e0..0x4a3cb0 work on the class with the vtable 0x663f20).
#ifndef WIN32
#define WIN32		// as the projects of Visual C++ do. Without it WSAEVENT of winsock2.h is a DWORD
#endif
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <windows.h>
#include <winsock2.h>
#include "Network.h"
#include "NetworkPlayer.h"
#include <algorithm>

MemoryPool g_connectionPool;
MemoryPool g_packetPool;
CRITICAL_SECTION g_packetLock;
const int g_sendIntervals[4] = { 100, 70, 50, 30 };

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
		packet->m_header.m_reliable = reliable;
		packet->m_header.m_sequence = id;
		packet->m_size = 0;
		packet->m_writePosition = 0;
		packet->m_position = 0;
		packet->m_voiceSize = 0;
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
		if (packet->Write(message))
			return;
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
	NetId own;
	own = GetOwnNetId();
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
			m_address.m_address = m_netId.m_addresses[m_addressIndex];
			m_address.m_port = m_netId.m_ports[m_addressIndex];
			m_addressIndex++;
			if (m_addressIndex >= 4)
				m_addressIndex = 0;
		}
		while (!m_address.m_address && !m_address.m_port);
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
			m_address.m_address = connection->m_address.m_address;
			m_address.m_port = (unsigned short)connection->m_address.m_port;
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

// INSTANCE: FLATOUT 0x004a26c0 ??_GNetworkConnection@@UAEPAXI@Z

// FUNCTION: FLATOUT 0x004a24d0
// name: inferred - constructor, sets the vtable 0x663f20
NetworkConnection::NetworkConnection(const NetId &netId, int id, NetworkTransport *transport, bool disconnect)
	: m_id(id), m_netId(netId), m_transport(transport), m_nextUnreliableId(0), m_nextReliableId(0), m_receivedReliableId(0), m_nextNumber(0),
	m_receivedNumber(0), m_disconnect(disconnect), m_unk38FD(false), m_unk38FE(false), m_unk3904(0), m_unk3908(0), m_otherConnection(0),
	m_sendRate(&transport->m_sendRates, id != -1), m_raceNode(&transport->m_raceMessages, this), m_unk4194(false), m_unk4198(0)
{
	if (id != -1)
		SortAddresses();
}

// FUNCTION: FLATOUT 0x004a26e0
// name: inferred - destructor, sets the vtable 0x663f20
NetworkConnection::~NetworkConnection()
{
	unsigned int i;
	for (i = 0; i < m_received.m_count; i++)
		m_received[i]->Release();
	for (i = 0; i < m_unreliable.m_count; i++)
		m_unreliable[i]->Release();
	for (i = 0; i < m_reliable.m_count; i++)
		m_reliable[i]->Release();
	for (i = 0; i < m_sent.GetCount(); i++)
		m_sent[i].m_packet->Release();
}

// FUNCTION: FLATOUT 0x004a2af0
// name: inferred - lists a packet and all that are inside it
void NetworkConnection::ReadPacket(NetworkPacket *packet, FixedArray<NetworkPacket *, 512> *packets)
{
	packets->Add(packet);
	packet->Rewind();
	for (NetworkMessage *message = packet->GetNextMessage(); message; message = packet->GetNextMessage())
	{
		if (message->m_type == 2)
		{
			const PacketMessage *inside = (const PacketMessage *)message;
			EnterCriticalSection(&g_packetLock);
			NetworkPacket *inner = (NetworkPacket *)g_packetPool.Alloc();
			if (inner)
			{
				const PacketHeader *header = (const PacketHeader *)inside->m_data;
				inner->m_numReferences = 1;
				inner->m_header.m_reliable = header->m_reliable;
				inner->m_header.m_sequence = header->m_sequence;
				int size = inside->m_size;
				inner->m_size = size - sizeof(PacketHeader);
				inner->m_writePosition = 0;
				inner->m_position = 0;
				inner->m_voiceSize = 0;
				memcpy(&inner->m_header, header, size);
				inner->m_id = 0;
			}
			LeaveCriticalSection(&g_packetLock);
			if (!inner)
			{
				m_disconnect = true;
				break;
			}
			ReadPacket(inner, packets);
		}
	}
	packet->Rewind();
}

// FUNCTION: FLATOUT 0x004a2c20
// name: inferred - handles a packet that has arrived
void NetworkConnection::Receive(NetworkPacket *packet, const sockaddr_in *address)
{
	if (m_disconnect)
	{
		packet->Release();
		return;
	}
	bool relayed = packet->m_header.m_relayed;
	if (!m_unk38FD && !relayed)
	{
		m_address.m_address = address->sin_addr.s_addr;
		m_address.m_port = address->sin_port;
	}
	m_unk38FD = true;
	if (!relayed)
		m_unk38FE = true;
	if (IsNewer(m_receivedNumber, packet->m_header.m_number))
	{
		unsigned int number = m_receivedNumber;
		UnwrapSequence(&m_receivedNumber, packet->m_header.m_number);
		unsigned short time = (unsigned short)(m_receivedNumber - number) * (unsigned short)g_sendIntervals[packet->m_header.m_rate];
		m_statistics.Add(time, g_networkClock.GetTime(), packet->m_size + (int)sizeof(PacketHeader));
		m_sendRate.m_unk1C = packet->m_header.m_unk10;
		if (m_sendRate.m_list)
			m_sendRate.m_list->m_unk4C |= packet->m_header.m_unk11;
	}
	FixedArray<NetworkPacket *, 512> packets;
	ReadPacket(packet, &packets);
	for (unsigned int i = 0; i < packets.GetCount(); i++)
	{
		NetworkPacket *received = packets[i];
		if (received->m_header.m_reliable && m_id != -1)
		{
			UnwrapSequence(&m_receivedReliableId, received->m_header.m_sequence);
			received->m_id = m_receivedReliableId;
			received->m_header.m_sequence = m_receivedReliableId;
			int result = m_receivedReliable.Add(received->m_id, received);
			if (result != PacketWindow::ADD_TOO_EARLY)
			{
				PacketReceivedMessage message(received->m_id);
				Send(&message, 0);
			}
			if (result != PacketWindow::ADD_DONE)
				received->Release();
		}
		else if (received->m_header.m_reliable)
			received->Release();
		else
		{
			m_received.Push(received);
			received->Rewind();
			for (NetworkMessage *message = received->GetNextMessage(); message; message = received->GetNextMessage())
			{
				switch (message->m_type)
				{
				case 1:
					Confirm((PacketReceivedMessage *)message);
					break;
				case 9:
				{
					PingAnswerMessage answer(((PingMessage *)message)->m_time, g_networkClock.GetTime());
					Send(&answer, 0);
					break;
				}
				case 10:
					m_unk3908 = g_networkClock.GetTime() - ((PingAnswerMessage *)message)->m_delay - ((PingAnswerMessage *)message)->m_time;
					if (m_unk3908 < 0)
						m_unk3908 = 0;
					break;
				}
			}
			received->Rewind();
		}
	}
}

// FUNCTION: FLATOUT 0x004a3200
// name: inferred - puts everything that must be sent now in one packet, the rest stays in the queue
NetworkPacket *NetworkConnection::GetPacketToSend(int time)
{
	if (m_disconnect || !m_sendRate.TakeReady())
		return NULL;
	UseNextAddress();
	if (!m_unk38FE && m_unk3904 > 3000 && g_settings.m_trafficRelaying)
	{
		UseOtherConnection();
		if (m_disconnect)
			return NULL;
	}
	unsigned int i;
	for (i = 0; i < m_carMessages.GetCount(); i++)
	{
		const NetworkMessage *message = m_carMessages[i]->Lock();
		if (m_carMessages[i]->m_isNew)
			Send(message, 0);
		LeaveCriticalSection(&m_carMessages[i]->m_lock);
	}
	FixedArray<NetworkPacket *, 512> packets;
	for (SentPacket *sent = m_sent.m_begin; sent != m_sent.m_end; sent++)
	{
		if (sent->m_numTries > 5)
		{
			m_disconnect = true;
			return NULL;
		}
		if (sent->m_time <= 0)
		{
			NetworkPacket *packet = sent->m_packet;
			packet->AddReference();
			sent->m_numTries++;
			sent->m_time = 500;
			packets.Add(packet);
		}
	}
	while (m_reliable.m_count > 0 && m_unk38FD)
	{
		NetworkPacket *packet = *m_reliable.m_first;
		packet->AddReference();
		m_sent.Add(SentPacket(500, 1, *m_reliable.m_first));
		m_reliable.Pop();
		packets.Add(packet);
	}
	while (m_unreliable.m_count > 0)
	{
		NetworkPacket *packet = *m_unreliable.m_first;
		m_unreliable.Pop();
		packets.Add(packet);
	}

	NetworkPacket *result = NULL;
	for (i = 0; i < packets.GetCount(); i++)
	{
		if (packets[i]->m_size + (int)sizeof(PacketHeader) > 0xEE)
		{
			result = packets[i];
			result->SetTime(time);
			packets[i] = NULL;
			break;
		}
	}
	if (packets.GetCount() > 1)
	{
		if (!result)
		{
			result = NetworkPacket::Create(m_nextNumber, false);
			if (!result)
				m_disconnect = true;
			else
			{
				for (i = 0; i < packets.GetCount(); i++)
				{
					PacketMessage message;
					int size = packets[i]->m_size + (int)sizeof(PacketHeader);
					if (size <= 0xEE)
					{
						message.m_size = size;
						message.m_subType = size + 2;
						if (message.GetSize() <= PACKET_DATA_SIZE - result->m_writePosition)
						{
							packets[i]->SetTime(time);
							memcpy(message.m_data, &packets[i]->m_header, message.m_size);
							result->Write(&message);
							packets[i]->Release();
							packets[i] = NULL;
						}
					}
				}
			}
		}
	}
	else if (!result)
	{
		if (packets.m_end != packets.m_begin)
		{
			result = packets[0];
			result->SetTime(time);
			packets[0] = NULL;
		}
		else
		{
			result = NetworkPacket::Create(m_nextNumber, false);
			if (!result)
				m_disconnect = true;
		}
	}
	for (i = 0; i < packets.GetCount(); i++)
	{
		if (packets[i])
			m_unreliable.Push(packets[i]);
	}
	if (result)
	{
		result->m_header.m_rate = m_sendRate.m_rate;
		result->m_header.m_unk10 = m_sendRate.m_list ? m_sendRate.m_list->m_unk48 : 0;
		result->m_header.m_unk11 = m_sendRate.m_unk20;
		result->m_header.m_number = m_nextNumber;
		if (!m_unk38FE && m_unk3904 > 3000)
		{
			result->m_header.m_relayed = false;
			result->m_header.m_relay = true;
			result->m_header.m_connection = m_id;
		}
		else
		{
			result->m_header.m_relayed = false;
			result->m_header.m_relay = false;
		}
		m_nextNumber++;
	}
	return result;
}

// FUNCTION: FLATOUT 0x004a3d00
// name: inferred - destructor, gives the packets back
PacketWindow::~PacketWindow()
{
	for (unsigned int i = 0; i < m_packets.GetCount(); i++)
	{
		if (m_packets[i])
			m_packets[i]->Release();
	}
}

// FUNCTION: FLATOUT 0x004a3d60
// name: inferred - puts a packet at the place of its number
int PacketWindow::Add(unsigned int id, NetworkPacket *packet)
{
	if (id < m_nextId)
		return ADD_OLD;
	int index = id - m_nextId;
	if (index >= NUM_QUEUED_PACKETS)
		return ADD_TOO_EARLY;
	int position = m_first + index;
	if (position >= NUM_QUEUED_PACKETS)
		position -= NUM_QUEUED_PACKETS;
	if (m_packets[position])
		return ADD_TWICE;
	m_packets[position] = packet;
	return ADD_DONE;
}
