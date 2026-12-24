// The UDP socket, the addresses of this machine and of the one on the command line.
// File name: inferred (functions 0x4a0980..0x4a0ee0 in address order, the first ones belong to class Socket).
#ifndef WIN32
#define WIN32		// as the projects of Visual C++ do. Without it WSAEVENT of winsock2.h is a DWORD
#endif
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <windows.h>
#include <winsock2.h>
#include <string.h>
#include "CommandLine.h"
#include "Memory.h"
#include "Network.h"
#include "Random.h"
#include "Settings.h"

int Socket::s_numSockets;
int g_machineId;

// FUNCTION: FLATOUT 0x004a0980
// name: inferred - the first socket starts Winsock and chooses the number of this machine. Not the constructor itself:
// 0x494c00 passes no object, and the function returns none
void Socket::Startup()
{
	if (s_numSockets == 0)
	{
		WSADATA data;
		WSAStartup(MAKEWORD(2, 0), &data);
		if (g_commandLine)
		{
			if (g_commandLine->Find("-host") != -1)
			{
				int option = g_commandLine->Find("-password");
				if (option != -1)
					g_machineId = Crc32(g_commandLine->m_values[option]);
				else
					g_machineId = Crc32("DEFAULT");
			}
			else
				g_machineId = GetRandom();
		}
		else
			g_machineId = GetRandom();
	}
	s_numSockets++;
}

// FUNCTION: FLATOUT 0x004a0b70
// name: inferred - sends one packet
bool Socket::SendTo(const void *data, int size, const sockaddr_in &address)
{
	return sendto(m_socket, (const char *)data, size, 0, (const sockaddr *)&address, sizeof(address)) != SOCKET_ERROR;
}

// FUNCTION: FLATOUT 0x004a0ba0
// name: inferred - waits until the socket is ready, only for the results that are asked for. The time is in milliseconds,
// but the seconds come from the rest of the division: the exe divides by 1000 and uses the remainder
bool Socket::Select(bool *readable, bool *writable, bool *failed, unsigned int time)
{
	timeval timeout;
	timeout.tv_sec = time % 1000;
	timeout.tv_usec = (time - timeout.tv_sec * 1000) * 1000;
	if (readable)
	{
		fd_set sockets = { 0 };
		FD_SET(m_socket, &sockets);
		if (select(0, &sockets, NULL, NULL, &timeout) == SOCKET_ERROR)
			return false;
		*readable = sockets.fd_count == 1;
	}
	if (writable)
	{
		fd_set sockets = { 0 };
		FD_SET(m_socket, &sockets);
		*writable = select(0, NULL, &sockets, NULL, &timeout) == 1;
	}
	if (failed)
	{
		fd_set sockets = { 0 };
		FD_SET(m_socket, &sockets);
		*failed = select(0, NULL, NULL, &sockets, &timeout) == 1;
	}
	return true;
}

// FUNCTION: FLATOUT 0x004a0d20
// name: inferred - address of all machines in the local network
sockaddr_in GetBroadcastAddress(unsigned short port)
{
	sockaddr_in address;
	address.sin_family = AF_INET;
	address.sin_port = port;
	address.sin_addr.s_addr = INADDR_BROADCAST;
	memset(address.sin_zero, 0, sizeof(address.sin_zero));
	return address;
}

// FUNCTION: FLATOUT 0x004a0d50
// name: inferred - the addresses of this machine and the one after "-public_addr"
NetId GetOwnNetId()
{
	NetId netId;
	int port = htons(g_settings.m_port);
	netId.m_address = g_machineId;
	int count = 0;
	char name[256];
	if (gethostname(name, sizeof(name)) != SOCKET_ERROR)
	{
		hostent *host = gethostbyname(name);
		if (host)
		{
			for (char **entry = host->h_addr_list; *entry; entry++)
			{
				unsigned long address = *(unsigned long *)*entry;
				if (address != inet_addr("127.0.0.1"))
				{
					netId.m_addresses[count] = address;
					netId.m_ports[count] = port;
					count++;
				}
			}
		}
	}
	if (count < 4)
	{
		int option = g_commandLine->Find("-public_addr");
		if (option != -1)
		{
			sockaddr_in address;
			address.sin_family = AF_INET;
			address.sin_addr.s_addr = 0;
			address.sin_port = 0;
			int size = sizeof(address);
			WSAStringToAddress(g_commandLine->m_values[option], AF_INET, NULL, (sockaddr *)&address, &size);
			if (address.sin_port == 0)
				address.sin_port = htons(g_settings.m_port);
			netId.m_addresses[count] = address.sin_addr.s_addr;
			netId.m_ports[count] = address.sin_port;
			count++;
		}
	}
	for (int i = count; i < 4; i++)
	{
		netId.m_addresses[i] = 0;
		netId.m_ports[i] = 0;
	}
	return netId;
}

// FUNCTION: FLATOUT 0x004a0ee0
// name: inferred - the machine after "-join" on the command line, its number comes from "-password"
NetId GetCommandLineNetId()
{
	NetId netId;
	int option = g_commandLine->Find("-password");
	if (option != -1)
	{
		const char *password = g_commandLine->m_values[option];
		netId.m_address = Crc32(password);
	}
	else
		netId.m_address = Crc32("DEFAULT");
	option = g_commandLine->Find("-join");
	sockaddr_in address;
	address.sin_family = AF_INET;
	address.sin_addr.s_addr = 0;
	address.sin_port = 0;
	int size = sizeof(address);
	WSAStringToAddress(g_commandLine->m_values[option], AF_INET, NULL, (sockaddr *)&address, &size);
	if (address.sin_port == 0)
		address.sin_port = htons(g_settings.m_port);
	netId.m_addresses[0] = address.sin_addr.s_addr;
	netId.m_ports[0] = address.sin_port;
	for (int i = 1; i < 4; i++)
	{
		netId.m_addresses[i] = 0;
		netId.m_ports[i] = 0;
	}
	return netId;
}
