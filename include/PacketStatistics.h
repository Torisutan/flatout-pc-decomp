// Averages over the packets that arrive on a network connection.
// File name: inferred (0x48b490 and 0x48b500, called for the connection by 0x4a24d0 and 0x4a2c20).
#ifndef PACKETSTATISTICS_H
#define PACKETSTATISTICS_H

#include "RingBuffer.h"

// name: inferred - averages over the last N packets, 0x48b500 addresses both through this pair
template <int N> class PacketAverage
{
public:
	void Add(unsigned short value, unsigned short time)
	{
		m_unk0.Add(value);
		m_time.Add(time);
	}

	RunningAverage<N> m_unk0;	// +0x00
	RunningAverage<N> m_time;	// time between two packets
};

// name: inferred - 0x4a2c20 adds every packet with the time and with its size and 14 bytes more
class PacketStatistics
{
public:
	PacketStatistics();

	void Add(unsigned short value, unsigned int time, unsigned short size);

	unsigned int m_time;			// +0x00, of the last packet
	PacketAverage<5> m_average5;	// +0x04
	PacketAverage<10> m_average10;	// +0x74
	PacketAverage<20> m_average20;	// +0xFC
	PacketAverage<40> m_average40;	// +0x1AC
	RunningAverage<40> m_size;		// +0x2AC
};

#endif
