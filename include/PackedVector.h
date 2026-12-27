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

// name: inferred - SetBits as a macro, for the functions that expand it more often than the compiler expands an inline function (0x428ee0, 0x433fd0).
// Position and count are variables: 0x416ee0 writes the unchanged bytes in both branches, with constants the compiler joins them
#define SET_BITS(bytes, position, count, value) \
	{ \
		int first = (position); \
		int length = (count); \
		unsigned int bits = (value); \
		int shift = 32 - length - (first & 7); \
		unsigned int mask = ~(((1 << length) - 1) << shift); \
		unsigned char *p = (bytes) + (first >> 3); \
		bits <<= shift; \
		p[0] = (unsigned char)((p[0] & (mask >> 24)) | (bits >> 24)); \
		p[1] = (unsigned char)((p[1] & (mask >> 16)) | (bits >> 16)); \
		p[2] = (unsigned char)((p[2] & (mask >> 8)) | (bits >> 8)); \
		p[3] = (unsigned char)((p[3] & mask) | bits); \
	}

// name: inferred - the opposite of SetBits, expanded in 0x415580
template <int position, int count> inline unsigned int GetBits(const unsigned char *bytes)
{
	const unsigned char *p = bytes + (position >> 3);
	unsigned int value = (((((p[0] << 8) | p[1]) << 8) | p[2]) << 8) | p[3];
	return (value >> (32 - count - (position & 7))) & ((1 << count) - 1);
}

// name: inferred - reads such a value as 0 to 1, the counterpart of SET_BITS, for 0x415580, 0x429d90 and 0x433fd0.
// evidence: the four bytes stand in locals of their own, only so the value of 12 bits gets the instructions of the exe (0x415684 to 0x4156b7)
#define GET_BITS(result, bytes, position, count) \
	{ \
		int first = (position); \
		int length = (count); \
		int shift = 32 - length - (first & 7); \
		const unsigned char *p = (bytes) + (first >> 3); \
		unsigned int b0 = p[0]; \
		unsigned int b1 = p[1]; \
		unsigned int b2 = p[2]; \
		unsigned int b3 = p[3]; \
		unsigned int bits = (((((b0 << 8) | b1) << 8) | b2) << 8) | b3; \
		bits = (bits >> shift) & ((1 << length) - 1); \
		result = bits * (1.0f / ((1 << length) - 1)); \
	}

// name: inferred - three signs, 11 bits for x and 10 bits for y; z follows from the sum of the three, which is 2046
struct PackedDirection
{
	void Pack(const Vector3 &direction);		// 0x00416ee0
	void Unpack(Vector3 &direction) const;	// 0x00417060

	unsigned char m_bytes[4];	// +0x0, the first one is the highest
};

// name: inferred - the limit where a value does not fit into its bits. A macro: 0x428ee0 and 0x433fd0 expand it 47 times, far more often than the
// compiler expands an inline function there
#define LIMIT_TO_BITS(value, largest) ((unsigned int)((value) < 0.0f ? 0.0f : (value) > (largest) ? (largest) : (value)))

// name: inferred - bits as 0 to 1, expanded in 0x415580, 0x429d90 and 0x433fd0
template <int count> inline float BitsToUnit(unsigned int value)
{
	return value * (1.0f / ((1 << count) - 1));
}

// name: inferred - from a range to 0 to 1 and back, expanded in the same functions
#define RANGE_TO_UNIT(value, low, high) (((value) - (low)) * (1.0f / ((high) - (low))))
inline float UnitToRange(float value, float low, float high)
{
	return value * (high - low) + low;
}

// name: inferred - both steps at once, 0x429d90 does it three times with the same value
template <int position, int count> inline float UnpackRange(const unsigned char *bytes, float low, float high)
{
	float unit = BitsToUnit<count>(GetBits<position, count>(bytes));
	return UnitToRange(unit, low, high);
}

#endif
