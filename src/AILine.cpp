// File name: inferred, see AILine.h.
#include <math.h>
#include "AILine.h"

// FUNCTION: FLATOUT 0x0040b950
// name: inferred - adds up the distances between neighbouring points, 0x402320 calls it when all points are set
void AILine::UpdateLength()
{
	float length = 0.0f;
	int count = m_numPoints;
	for (int i = 0; i < count; i++)
	{
		Vector3 d = GetPoint(i) - GetPoint(i + 1);
		length += sqrtf(d.Dot(d));
	}
	m_length = length;
}
