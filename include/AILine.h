// Lines along the track that computer drivers use.
// File name: inferred (0x402320 creates the objects for the script tables AIBorderLineRight and AIBorderLineLeft).
#ifndef AILINE_H
#define AILINE_H

#include "VectorMath.h"

// name: inferred - closed line, its last point is followed by the first
class AILine
{
public:
	void UpdateLength();

	// name: inferred - inlined in 0x40b950
	const Vector3 &GetPoint(int index) const
	{
		if (index < 0)
			index += m_numPoints + 1;
		return m_points[index % m_numPoints];
	}

	Vector3 *m_points;	// +0x0
	int m_numPoints;	// +0x4
	float m_length;		// +0x8
};

#endif
