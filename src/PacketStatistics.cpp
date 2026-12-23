// Averages over the packets that arrive on a network connection.
// File name: inferred (0x48b490 and 0x48b500, called for the connection by 0x4a24d0 and 0x4a2c20).
#include "PacketStatistics.h"

// FUNCTION: FLATOUT 0x0048b490
// name: inferred - constructor
PacketStatistics::PacketStatistics() : m_time(0)
{
}

// FUNCTION: FLATOUT 0x0048b500
// name: inferred - adds one packet, the first one only sets the time
void PacketStatistics::Add(unsigned short value, unsigned int time, unsigned short size)
{
	if (m_time)
	{
		unsigned int difference = time - m_time;
		m_average5.Add(value, difference);
		m_average10.Add(value, difference);
		m_average20.Add(value, difference);
		m_average40.Add(value, difference);
	}
	m_time = time;
	m_size.Add(size);
}
