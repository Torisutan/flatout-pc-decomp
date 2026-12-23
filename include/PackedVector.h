// Direction in four bytes.
// File name: inferred (0x417060 unpacks it).
#ifndef PACKEDVECTOR_H
#define PACKEDVECTOR_H

#include "VectorMath.h"

// name: inferred - three signs, 11 bits for x and 10 bits for y; z follows from the sum of the three, which is 2046
struct PackedDirection
{
	void Unpack(Vector3 &direction) const;	// 0x00417060

	unsigned char m_bytes[4];	// +0x0, the first one is the highest
};

#endif
