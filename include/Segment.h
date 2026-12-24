// A piece of a line.
// File name: inferred (0x501210, 0x5016d0 and 0x501790 lie side by side).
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

// name: inferred - looks at the bits without the sign, 0x38D1B717 is 0.0001. Expanded in 0x501790
inline bool IsAboveEpsilon(const float &value) { return (*(const int *)&value & 0x7FFFFFFF) >= 0x38D1B717; }

// name: inferred - order of two positive floats by their bits, expanded in 0x5016d0
inline bool IsLess(const float &a, const float &b) { return *(const int *)&a < *(const int *)&b; }

float GetSquaredDistance(const Vector3 &point, const Vector3 &corner, const Vector3 &edge0, const Vector3 &edge1, Vector3 *closest);	// 0x00501210
bool SweepSphereAgainstEdge(const Segment &line, const Segment &edge, float radius, Vector3 &position, float *fraction);	// 0x00501790

#endif
