// Helpers of the test of two boxes against each other.
// File name: inferred (functions 0x4ae4b0..0x4b0ff4).
// Contains code from the Open Dynamics Engine, Copyright (c) 2001-2004 Russell L. Smith, see docs/licenses/ODE-BSD.txt
#ifndef BOXBOX_H
#define BOXBOX_H

#include "VectorMath.h"

// name: inferred - corner of the common polygon, 0x4aea90 keeps eight of them. evidence: it calls a constructor and a destructor for every
// element, 16 bytes apart, which Vector4 alone does not have
struct PolygonPoint : public Vector4
{
	PolygonPoint() {}
	~PolygonPoint() {}
};

// name: sdk - macro TST of dBoxBox in ODE 0.5, axes along the faces
#define TEST_FACE(expr, sum, row, number) \
	overlap = fabsf(expr) - (sum); \
	if (overlap > 0.0f) \
		return 0; \
	if (overlap > best) \
	{ \
		best = overlap; \
		faceNormal = (row); \
		isInverted = (expr) < 0.0f; \
		code = (number); \
	}

// name: sdk - the second macro TST there, axes at right angles to two edges
#define TEST_EDGE(expr, sum, squares, n1, n2, n3, number) \
	distance = (expr); \
	overlap = fabsf(distance) - (sum); \
	if (overlap > 0.0f) \
		return 0; \
	{ \
		float length = sqrtf(squares); \
		if (length > 1e-19f && bound * length < overlap) \
		{ \
			bound = overlap / length; \
			best = bound; \
			faceNormal = NULL; \
			edgeNormal.x = (n1); \
			edgeNormal.y = (n2); \
			edgeNormal.z = (n3); \
			edgeLength = length; \
			isInverted = distance < 0.0f; \
			code = (number); \
		} \
	}

// name: inferred - changes the sign bit, expanded three times in 0x4aea90
inline void FlipSign(float &value)
{
	*(unsigned int *)&value ^= 0x80000000;
}

// name: inferred - all take a row of a matrix, macro dDOT of ODE 0.5
inline float Dot(const Vector4 &v, const float *row)
{
	return v.x * row[0] + v.y * row[1] + v.z * row[2];
}

inline float Dot(const Vector3 &v, const float *row)
{
	return v.x * row[0] + v.y * row[1] + v.z * row[2];
}
inline float Dot(const float *a, const float *b)
{
	return a[0] * b[0] + a[1] * b[1] + a[2] * b[2];
}

int IntersectRectQuad(float h[2], float p[8], float ret[16]);	// 0x004ae4b0

#endif
