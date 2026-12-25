// Overlapped sending and receiving of packets.
// File name: inferred (functions 0x4a5340..0x4a5970 work on the member +0x58F4 of the network transport and on two pools of their own).
#include "PacketOperation.h"
#include "Network.h"

MemoryPool g_sendPool(sizeof(SendOperation), 16, POOL_FATAL);
MemoryPool g_receivePool(sizeof(ReceiveOperation), 16, POOL_FATAL);

// FUNCTION: FLATOUT 0x004a5340
// name: inferred - constructor, makes both pools get their first block
PacketSocket::PacketSocket()
{
	m_sentPacket = NULL;
	m_receivedPacket = NULL;
	m_receivedSize = 0;
	g_sendPool.Put(g_sendPool.Take());
	g_receivePool.Put(g_receivePool.Take());
}

// FUNCTION: FLATOUT 0x004a5440
// name: inferred - destructor, gives all packets, events and pools back
PacketSocket::~PacketSocket()
{
	unsigned int i;
	for (i = 0; i < m_sends.GetCount(); i++)
	{
		PutEvent(m_sends[i]->m_event);
		m_sends[i]->m_packet->Release();
	}
	for (i = 0; i < m_receives.GetCount(); i++)
	{
		PutEvent(m_receives[i]->m_event);
		m_receives[i]->m_packet->Release();
	}
	for (i = 0; i < m_freeEvents.GetCount(); i++)
		WSACloseEvent(m_freeEvents[i]);
	g_sendPool.Reset();
	g_receivePool.Reset();
}

// FUNCTION: FLATOUT 0x004a5630
// name: inferred - starts to send a packet, false if it was sent at once or could not be sent
bool PacketSocket::Send(NetworkPacket *packet, const sockaddr_in *address)
{
	packet->m_header.m_version = *(int *)g_networkVersion;
	packet->m_header.m_machine = g_machineId;
	SendOperation *operation = (SendOperation *)g_sendPool.Alloc();
	operation->m_buffer.len = packet->m_size + packet->m_voiceSize + (int)sizeof(PacketHeader);
	operation->m_packet = packet;
	operation->m_buffer.buf = (char *)&packet->m_header;
	operation->m_event = TakeEvent();
	operation->m_size = 0;
	memset(&operation->m_overlapped, 0, sizeof(WSAOVERLAPPED));
	operation->m_overlapped.hEvent = operation->m_event;
	if (WSASendTo(*m_socket, &operation->m_buffer, 1, &operation->m_size, 0, (const sockaddr *)address, sizeof(sockaddr_in), &operation->m_overlapped, NULL) == SOCKET_ERROR
		&& WSAGetLastError() == WSA_IO_PENDING)
	{
		m_sends.Add(operation);
		return true;
	}
	PutEvent(operation->m_event);
	g_sendPool.Free(operation);
	packet->Release();
	return false;
}

// FUNCTION: FLATOUT 0x004a57a0
// name: inferred - starts to receive a packet, true if there was one already
bool PacketSocket::Receive(NetworkPacket *packet, sockaddr_in *address, DWORD *size)
{
	ReceiveOperation *operation = (ReceiveOperation *)g_receivePool.Alloc();
	operation->m_packet = packet;
	operation->m_buffer.buf = (char *)&packet->m_header;
	operation->m_buffer.len = (int)sizeof(PacketHeader) + PACKET_DATA_SIZE;
	operation->m_event = TakeEvent();
	operation->m_addressSize = sizeof(sockaddr_in);
	memset(&operation->m_address, 0, sizeof(sockaddr_in));
	memset(&operation->m_overlapped, 0, sizeof(WSAOVERLAPPED));
	operation->m_overlapped.hEvent = operation->m_event;
	DWORD flags = 0;
	operation->m_size = 0;
	if (WSARecvFrom(*m_socket, &operation->m_buffer, 1, &operation->m_size, &flags, (sockaddr *)&operation->m_address, &operation->m_addressSize, &operation->m_overlapped, NULL) == SOCKET_ERROR
		&& WSAGetLastError() == WSA_IO_PENDING)
	{
		m_receives.Add(operation);
		return false;
	}
	PutEvent(operation->m_event);
	*size = operation->m_size;
	*address = operation->m_address;
	g_receivePool.Free(operation);
	if (operation->m_size > 0)
		return true;
	packet->Release();
	return false;
}

// FUNCTION: FLATOUT 0x004a5970
// name: inferred - waits until an operation is finished or the event is set
void PacketSocket::Wait(DWORD timeout, HANDLE event)
{
	m_sentPacket = NULL;
	m_receivedPacket = NULL;
	unsigned int count = m_sends.GetCount() + m_receives.GetCount() + 1;
	m_events.Clear();
	m_events.Resize(count);
	WSAEVENT *events = m_events.m_begin;
	unsigned int i;
	for (i = 0; i < m_sends.GetCount(); i++)
		*events++ = m_sends[i]->m_event;
	for (i = 0; i < m_receives.GetCount(); i++)
		*events++ = m_receives[i]->m_event;
	m_events[count - 1] = event;
	unsigned int index = WSAWaitForMultipleEvents(count, m_events.m_begin, FALSE, timeout, FALSE);
	if (index < m_sends.GetCount())
	{
		m_sentPacket = m_sends[index]->m_packet;
		PutEvent(m_sends[index]->m_event);
		g_sendPool.Free(m_sends[index]);
		m_sends.Remove(&m_sends[index]);
	}
	else if (index < count - 1)
	{
		index -= m_sends.GetCount();
		if (index < m_receives.GetCount())
		{
			DWORD flags;
			if (WSAGetOverlappedResult(*m_socket, &m_receives[index]->m_overlapped, &m_receivedSize, FALSE, &flags))
			{
				m_receivedPacket = m_receives[index]->m_packet;
				m_address = m_receives[index]->m_address;
			}
			else
				m_receives[index]->m_packet->Release();
			PutEvent(m_receives[index]->m_event);
			g_receivePool.Free(m_receives[index]);
			m_receives.Remove(&m_receives[index]);
		}
	}
}
