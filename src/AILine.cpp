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
	int index;
	for (index = 0; distance > sum; index++)
	{
		delta.SetDifference(GetPoint(index), GetPoint(index + 1));
		sum += delta.Length();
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
	Vector3 point;
	point.x = CubicCurve(a.x, b.x, c.x, d.x).GetValue(t);
	point.y = CubicCurve(a.y, b.y, c.y, d.y).GetValue(t);
	point.z = CubicCurve(a.z, b.z, c.z, d.z).GetValue(t);
	return point;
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
				Vector3 lineStart, lineEnd;
				lineStart.y = 0.0f;
				lineEnd.y = 0.0f;
				lineStart.x = curveX.GetValue(step * (1.0f / NUM_STEPS));
				lineEnd.x = curveX.GetValue((step + 1) * (1.0f / NUM_STEPS));
				lineStart.z = curveZ.GetValue(step * (1.0f / NUM_STEPS));
				lineEnd.z = curveZ.GetValue((step + 1) * (1.0f / NUM_STEPS));
				Segment segment;
				segment.m_start = lineStart;
				segment.m_direction = lineEnd - lineStart;
				Vector3 candidate;
				segment.GetClosestPoint(point, candidate);
				if ((candidate - point).LengthSquared() < bestDistance)
				{
					bestDistance = (candidate - point).LengthSquared();
					bestPoint = candidate;
					float part = (candidate - lineStart).Length() / (lineEnd - lineStart).Length();
					float t = (part + step) * (1.0f / NUM_STEPS);
					bestPosition = t * length + sum;
				}
			}
		}
		sum += length;
	}
	closest = bestPoint;
	return bestPosition / m_length;
}
