// The overlapped operations of PacketSocket and their pools. Needs winsock2.h, which has to come before windows.h.
// File name: inferred (kept apart so that only one file needs winsock2.h).
#ifndef PACKETOPERATION_H
#define PACKETOPERATION_H

#ifndef WIN32
#define WIN32		// as the projects of Visual C++ do. Without it WSAEVENT of winsock2.h is a DWORD
#endif
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <windows.h>
#include <winsock2.h>
#include "Memory.h"
#include "PacketSocket.h"

class NetworkPacket;

// name: inferred - a packet that is being sent, from its own pool
struct SendOperation
{
	WSABUF m_buffer;				// +0x00
	NetworkPacket *m_packet;		// +0x08
	DWORD m_size;					// +0x0C, bytes that were sent
	WSAEVENT m_event;				// +0x10
	WSAOVERLAPPED m_overlapped;		// +0x14
};

// name: inferred - a packet that waits for data, from its own pool
struct ReceiveOperation
{
	WSABUF m_buffer;				// +0x00
	DWORD m_size;					// +0x08, bytes that were received
	NetworkPacket *m_packet;		// +0x0C
	sockaddr_in m_address;			// +0x10
	int m_addressSize;				// +0x20
	WSAEVENT m_event;				// +0x24
	WSAOVERLAPPED m_overlapped;		// +0x28
};

extern MemoryPool g_sendPool;		// 0x00694db8, name: inferred - of SendOperation
extern MemoryPool g_receivePool;	// 0x00694dd0, name: inferred - of ReceiveOperation

// name: inferred - expanded in 0x4a5630 and 0x4a57a0
inline HANDLE PacketSocket::TakeEvent()
{
	if (m_freeEvents.GetCount() == 0)
		return WSACreateEvent();
	HANDLE event = m_freeEvents.m_end[-1];
	m_freeEvents.RemoveLast();
	return event;
}

// name: inferred - expanded in 0x4a5440, 0x4a5630, 0x4a57a0 and 0x4a5970
inline void PacketSocket::PutEvent(HANDLE event)
{
	WSAResetEvent(event);
	m_freeEvents.Add(event);
}

#endif
