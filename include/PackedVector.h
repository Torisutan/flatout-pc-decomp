// Direction in four bytes.
// File name: inferred (0x417060 unpacks it).
#ifndef PACKEDVECTOR_H
#define PACKEDVECTOR_H

#include "VectorMath.h"

// name: inferred - stores the lowest bits of a value in a message, the first bit is the highest one of the first byte.
// The same steps stand in 0x416ee0 and again and again in the recorder 0x433fd0; up to 25 bits.
template <int position, int count> inline void SetBits(unsigned char *bytes, unsigned int value)
{
	const int shift = 32 - count - (position & 7);
	const unsigned int mask = ~(((1 << count) - 1) << shift);
	unsigned char *p = bytes + (position >> 3);
	value <<= shift;
	p[0] = (unsigned char)((p[0] & (mask >> 24)) | (value >> 24));
	p[1] = (unsigned char)((p[1] & (mask >> 16)) | (value >> 16));
	p[2] = (unsigned char)((p[2] & (mask >> 8)) | (value >> 8));
	p[3] = (unsigned char)((p[3] & mask) | value);
}

// name: inferred - the opposite of SetBits, expanded in 0x415580
template <int position, int count> inline unsigned int GetBits(const unsigned char *bytes)
{
	const unsigned char *p = bytes + (position >> 3);
	unsigned int value = (((((p[0] << 8) | p[1]) << 8) | p[2]) << 8) | p[3];
	return (value >> (32 - count - (position & 7))) & ((1 << count) - 1);
}

// name: inferred - three signs, 11 bits for x and 10 bits for y; z follows from the sum of the three, which is 2046
struct PackedDirection
{
	void Pack(const Vector3 &direction);		// 0x00416ee0
	void Unpack(Vector3 &direction) const;	// 0x00417060

	unsigned char m_bytes[4];	// +0x0, the first one is the highest
};

// name: inferred - the limit where a value does not fit into its bits, expanded in 0x428ee0 and 0x433fd0
inline unsigned int LimitToBits(float value, float largest)
{
	if (value < 0.0f)
		value = 0.0f;
	else if (value > largest)
		value = largest;
	return (unsigned int)value;
}

// name: inferred - bits as 0 to 1, expanded in 0x415580, 0x429d90 and 0x433fd0
template <int count> inline float BitsToUnit(unsigned int value)
{
	return value * (1.0f / ((1 << count) - 1));
}

// name: inferred - from a range to 0 to 1 and back, expanded in the same functions
inline float RangeToUnit(float value, float low, float high)
{
	return (value - low) * (1.0f / (high - low));
}
inline float UnitToRange(float value, float low, float high)
{
	return value * (high - low) + low;
}

#endif
