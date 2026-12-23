// File name: inferred, see AILine.h.
#include <math.h>
#include "AILine.h"
#include "Curve.h"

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

// FUNCTION: FLATOUT 0x0040b9f0
// name: inferred - position from 0 to 1, finds the pair of points by adding up distances and interpolates between them
Vector3 AILine::GetPointAt(float position) const
{
	float distance = position * m_length;
	float sum = 0.0f;
	Vector3 delta;
	int index = 0;
	while (distance > sum)
	{
		delta = GetPoint(index) - GetPoint(index + 1);
		sum += delta.Length();
		index++;
	}
	index--;
	float t;
	if (distance > 0.0f)
		t = 1.0f - (sum - distance) * (1.0f / delta.Length());
	else
		t = 0.0f;
	ClampBits(t, 0.0f, 1.0f);
	const Vector3 &a = GetPoint(index - 1);
	const Vector3 &b = GetPoint(index);
	const Vector3 &c = GetPoint(index + 1);
	const Vector3 &d = GetPoint(index + 2);
	return Vector3(InterpolateCubic(a.x, b.x, c.x, d.x, t), InterpolateCubic(a.y, b.y, c.y, d.y, t), InterpolateCubic(a.z, b.z, c.z, d.z, t));
}
