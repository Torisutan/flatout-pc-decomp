// Overlapped sending and receiving of packets.
// File name: inferred (functions 0x4a5340..0x4a5970 work on the member +0x58F4 of the network transport and on two pools of their own).
#ifndef PACKETSOCKET_H
#define PACKETSOCKET_H

#include <windows.h>
#include "FixedArray.h"

class NetworkPacket;

struct SendOperation;
struct ReceiveOperation;

// name: inferred - the operations that are not finished yet and their events
class PacketSocket
{
public:
	enum { MAX_OPERATIONS = 16 };

	PacketSocket();		// 0x004a5340
	~PacketSocket();	// 0x004a5440

	bool Send(NetworkPacket *packet, const sockaddr_in *address);	// 0x004a5630
	bool Receive(NetworkPacket *packet, sockaddr_in *address, DWORD *size);	// 0x004a57a0
	void Wait(DWORD timeout, HANDLE event);	// 0x004a5970

	SOCKET *m_socket;		// +0x000, the one of NetworkManager
	FixedArray<HANDLE, 32> m_freeEvents;	// +0x004
	FixedArray<SendOperation *, MAX_OPERATIONS> m_sends;	// +0x090
	FixedArray<ReceiveOperation *, MAX_OPERATIONS> m_receives;	// +0x0DC
	FixedArray<HANDLE, 32> m_events;		// +0x128, the ones to wait for
	NetworkPacket *m_sentPacket;		// +0x1B4, result of Wait
	NetworkPacket *m_receivedPacket;	// +0x1B8, result of Wait
	sockaddr_in m_address;				// +0x1BC, where the received packet came from
	DWORD m_receivedSize;				// +0x1CC

	// name: inferred - the packet that Wait has received or NULL, expanded in 0x4a1e20
	NetworkPacket *GetReceivedPacket(sockaddr_in *address, DWORD *size) const
	{
		*address = m_address;
		*size = m_receivedSize;
		return m_receivedPacket;
	}
	// name: inferred - these two are expanded in 0x4a1e20
	bool CanSend() const { return (int)m_sends.GetCount() < 1; }
	bool CanReceive() const { return (int)m_receives.GetCount() < 5; }

private:
	HANDLE TakeEvent();
	void PutEvent(HANDLE event);
};

#endif
