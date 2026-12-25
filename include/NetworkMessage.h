// Messages between machines: what all of them start with, and those that a car reads itself.
// File name: inferred, see Network.h.
#ifndef NETWORKMESSAGE_H
#define NETWORKMESSAGE_H

// Without gaps in the send buffer: 0x49d490 writes an id at +2, 0x49caf0 steps by 93 bytes
#pragma pack(push, 1)

// name: inferred - the first two bytes of every message
struct NetworkMessage
{
	NetworkMessage() {}
	NetworkMessage(unsigned char type, unsigned char subType)
	{
		m_subType = subType;
		m_type = type;
	}
	int GetSize() const { return m_subType + 2; }	// name: inferred - all messages follow this, 0x4a5160 copies that many bytes

	unsigned char m_type;		// +0x00
	unsigned char m_subType;	// +0x01
};

// name: inferred - the driver of another machine leaves the car, 0x415580 unpacks it. 0x490a10 gets it with the number 0x70
struct RagdollMessage : public NetworkMessage
{
	RagdollMessage() : NetworkMessage(0x70, 0x17) {}

	unsigned char m_player;			// +0x02
	int m_time;						// +0x03
	unsigned char m_rotation[5];	// +0x07, a PackedDirection and 16 bits for w
	unsigned char m_position[8];	// +0x0C, 24, 16 and 24 bits
	unsigned char m_speed[5];		// +0x14, 14, 12 and 14 bits
};

#pragma pack(pop)

#endif
