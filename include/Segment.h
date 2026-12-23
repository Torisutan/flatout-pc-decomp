// A piece of a line.
// File name: inferred (only 0x5016d0 works on it).
#ifndef SEGMENT_H
#define SEGMENT_H

#include "VectorMath.h"

// name: inferred - start and direction, the end is start + direction
struct Segment
{
	void GetClosestPoint(const Vector3 &point, Vector3 &closest) const;

	Vector3 m_start;		// +0x00
	Vector3 m_direction;	// +0x0C
};

// name: inferred - order of two positive floats by their bits, expanded in 0x5016d0
inline bool IsLess(const float &a, const float &b) { return *(const int *)&a < *(const int *)&b; }

#endif
