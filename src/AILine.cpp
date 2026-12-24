// File name: inferred, see AILine.h.
#include <float.h>
#include <math.h>
#include "AILine.h"
#include "Curve.h"
#include "Segment.h"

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
	CubicCurve curveX(a.x, b.x, c.x, d.x);
	CubicCurve curveY(a.y, b.y, c.y, d.y);
	CubicCurve curveZ(a.z, b.z, c.z, d.z);
	return Vector3(curveX.GetValue(t), curveY.GetValue(t), curveZ.GetValue(t));
}

// FUNCTION: FLATOUT 0x0040bd30
// name: inferred - looks for the point of the line that is nearest to a point, only between two positions; the height does not count.
// Each piece between two points is taken as 30 straight ones. Returns the position from 0 to 1.
float AILine::GetClosestPoint(const Vector3 &point, Vector3 &closest, float from, float to) const
{
	const int NUM_STEPS = 30;
	float start = from * m_length;
	float end = to * m_length;
	float bestDistance = FLT_MAX;
	Vector3 bestPoint(0.0f, 0.0f, 0.0f);
	float bestPosition = 0.0f;
	float sum = 0.0f;
	for (int i = 0; i < m_numPoints; i++)
	{
		CubicCurve curveX(GetPoint(i - 1).x, GetPoint(i).x, GetPoint(i + 1).x, GetPoint(i + 2).x);
		CubicCurve curveZ(GetPoint(i - 1).z, GetPoint(i).z, GetPoint(i + 1).z, GetPoint(i + 2).z);
		Vector3 delta = GetPoint(i) - GetPoint(i + 1);
		float length = delta.Length();
		if (sum < end && sum + length > start)
		{
			for (int step = 0; step < NUM_STEPS; step++)
			{
				float x1 = curveX.GetValue(step * (1.0f / NUM_STEPS));
				float x2 = curveX.GetValue((step + 1) * (1.0f / NUM_STEPS));
				float z1 = curveZ.GetValue(step * (1.0f / NUM_STEPS));
				float z2 = curveZ.GetValue((step + 1) * (1.0f / NUM_STEPS));
				Segment segment;
				segment.m_start = Vector3(x1, 0.0f, z1);
				segment.m_direction = Vector3(x2 - x1, 0.0f, z2 - z1);
				Vector3 candidate;
				segment.GetClosestPoint(point, candidate);
				Vector3 difference = candidate - point;
				if (difference.LengthSquared() < bestDistance)
				{
					bestDistance = difference.LengthSquared();
					bestPoint = candidate;
					Vector3 covered = candidate - segment.m_start;
					float part = covered.Length() / segment.m_direction.Length();
					bestPosition = (part + step) * (1.0f / NUM_STEPS) * length + sum;
				}
			}
		}
		sum += length;
	}
	closest = bestPoint;
	return bestPosition / m_length;
}
