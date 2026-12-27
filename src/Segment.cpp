// File name: inferred, see Segment.h.
#include "Segment.h"

// FUNCTION: FLATOUT 0x00501210
// name: inferred - squared distance of a point from a triangle, given as a corner and two edges, and the nearest point of it.
// The seven regions around the triangle are those of the published method "Distance Between Point and Triangle in 3D" (D. Eberly)
float GetSquaredDistance(const Vector3 &edge0, const Vector3 &edge1, const Vector3 &corner, const Vector3 &point, Vector3 *closest)
{
	Vector3 difference;
	difference.x = corner.x - point.x;
	difference.y = corner.y - point.y;
	difference.z = corner.z - point.z;
	float a00 = edge0.LengthSquared();
	float a01 = edge0.Dot(edge1);
	float a11 = edge1.LengthSquared();
	float b0 = difference.Dot(edge0);
	float b1 = difference.Dot(edge1);
	float c = difference.LengthSquared();
	float det = fabsf(a00 * a11 - a01 * a01);
	float s = a01 * b1 - a11 * b0;
	float t = a01 * b0 - a00 * b1;
	float square;
	if (s + t <= det)
	{
		if (s < 0.0f)
		{
			if (t < 0.0f)
			{
				if (b0 < 0.0f)
				{
					t = 0.0f;
					if (-b0 >= a00)
					{
						s = 1.0f;
						square = a00 + 2.0f * b0 + c;
					}
					else
					{
						s = -b0 / a00;
						square = b0 * s + c;
					}
				}
				else
				{
					s = 0.0f;
					if (b1 >= 0.0f)
					{
						t = 0.0f;
						square = c;
					}
					else if (-b1 >= a11)
					{
						t = 1.0f;
						square = a11 + 2.0f * b1 + c;
					}
					else
					{
						t = -b1 / a11;
						square = b1 * t + c;
					}
				}
			}
			else
			{
				s = 0.0f;
				if (b1 >= 0.0f)
				{
					t = 0.0f;
					square = c;
				}
				else if (-b1 >= a11)
				{
					t = 1.0f;
					square = a11 + 2.0f * b1 + c;
				}
				else
				{
					t = -b1 / a11;
					square = b1 * t + c;
				}
			}
		}
		else if (t < 0.0f)
		{
			t = 0.0f;
			if (b0 >= 0.0f)
			{
				s = 0.0f;
				square = c;
			}
			else if (-b0 >= a00)
			{
				s = 1.0f;
				square = a00 + 2.0f * b0 + c;
			}
			else
			{
				s = -b0 / a00;
				square = b0 * s + c;
			}
		}
		else
		{
			float inverse = 1.0f / det;
			s *= inverse;
			t *= inverse;
			square = s * (a00 * s + a01 * t + 2.0f * b0) + t * (a01 * s + a11 * t + 2.0f * b1) + c;
		}
	}
	else
	{
		if (s < 0.0f)
		{
			float low = a01 + b0;
			float high = a11 + b1;
			if (high > low)
			{
				float numerator = high - low;
				float denominator = a00 - 2.0f * a01 + a11;
				if (numerator >= denominator)
				{
					s = 1.0f;
					t = 0.0f;
					square = a00 + 2.0f * b0 + c;
				}
				else
				{
					s = numerator / denominator;
					t = 1.0f - s;
					square = s * (a00 * s + a01 * t + 2.0f * b0) + t * (a01 * s + a11 * t + 2.0f * b1) + c;
				}
			}
			else
			{
				s = 0.0f;
				if (high <= 0.0f)
				{
					t = 1.0f;
					square = a11 + 2.0f * b1 + c;
				}
				else if (b1 >= 0.0f)
				{
					t = 0.0f;
					square = c;
				}
				else
				{
					t = -b1 / a11;
					square = b1 * t + c;
				}
			}
		}
		else if (t < 0.0f)
		{
			float low = a01 + b1;
			float high = a00 + b0;
			if (high > low)
			{
				float numerator = high - low;
				float denominator = a00 - 2.0f * a01 + a11;
				if (numerator >= denominator)
				{
					t = 1.0f;
					s = 0.0f;
					square = a11 + 2.0f * b1 + c;
				}
				else
				{
					t = numerator / denominator;
					s = 1.0f - t;
					square = s * (a00 * s + a01 * t + 2.0f * b0) + t * (a01 * s + a11 * t + 2.0f * b1) + c;
				}
			}
			else
			{
				t = 0.0f;
				if (high <= 0.0f)
				{
					s = 1.0f;
					square = a00 + 2.0f * b0 + c;
				}
				else if (b0 >= 0.0f)
				{
					s = 0.0f;
					square = c;
				}
				else
				{
					s = -b0 / a00;
					square = b0 * s + c;
				}
			}
		}
		else
		{
			float numerator = a11 + b1 - a01 - b0;
			if (numerator <= 0.0f)
			{
				s = 0.0f;
				t = 1.0f;
				square = a11 + 2.0f * b1 + c;
			}
			else
			{
				float denominator = a00 - 2.0f * a01 + a11;
				if (numerator >= denominator)
				{
					s = 1.0f;
					t = 0.0f;
					square = a00 + 2.0f * b0 + c;
				}
				else
				{
					s = numerator / denominator;
					t = 1.0f - s;
					square = s * (a00 * s + a01 * t + 2.0f * b0) + t * (a01 * s + a11 * t + 2.0f * b1) + c;
				}
			}
		}
	}
	if (closest)
	{
		closest->x = edge0.x * s + edge1.x * t + corner.x;
		closest->y = edge0.y * s + edge1.y * t + corner.y;
		closest->z = edge0.z * s + edge1.z * t + corner.z;
	}
	return fabsf(square);
}

// FUNCTION: FLATOUT 0x005016d0
// name: inferred - the point of the segment that is nearest to another point
void Segment::GetClosestPoint(const Vector3 &point, Vector3 &closest) const
{
	float t = (point - m_start).Dot(m_direction);
	if (*(int *)&t <= 0)
	{
		closest = m_start;
		return;
	}
	float lengthSquared = m_direction.LengthSquared();
	if (!IsLess(t, lengthSquared))
	{
		closest.x = m_start.x + m_direction.x;
		closest.y = m_start.y + m_direction.y;
		closest.z = m_start.z + m_direction.z;
		return;
	}
	t /= lengthSquared;
	closest.x = m_start.x + m_direction.x * t;
	closest.y = m_start.y + m_direction.y * t;
	closest.z = m_start.z + m_direction.z * t;
}

// FUNCTION: FLATOUT 0x00501790
// name: inferred - moves a sphere along a line until it touches the edge or its start. The fraction of the way only gets smaller
bool SweepSphereAgainstEdge(const Segment &line, const Segment &edge, float radius, Vector3 &position, float *fraction)
{
	Vector3 difference = line.m_start - edge.m_start;
	float differenceDotLine = difference.Dot(line.m_direction);
	float distanceSquared = difference.LengthSquared();
	float lineDotEdge = edge.m_direction.Dot(line.m_direction);
	float edgeSquared = edge.m_direction.LengthSquared();
	float lineSquared = line.m_direction.LengthSquared();

	float b;
	float a = lineDotEdge * lineDotEdge - lineSquared * edgeSquared;
	if (IsAboveEpsilon(a))
	{
		float differenceDotEdge = difference.Dot(edge.m_direction);
		b = 2.0f * (lineDotEdge * differenceDotEdge - edgeSquared * differenceDotLine);
		float c = edgeSquared * radius * radius + differenceDotEdge * differenceDotEdge - edgeSquared * distanceSquared;
		float root = b * b - 4.0f * a * c;
		if (!(root > 0.0f))
			return false;
		root = sqrtf(root);
		float scale = 0.5f / a;
		float t = (root - b) * scale;
		float t2 = (-b - root) * scale;
		t = t < t2 ? t : t2;
		if (t < 0.0f || t >= *fraction)
			return false;
		Vector3 point(line.m_direction.x * t + line.m_start.x, line.m_direction.y * t + line.m_start.y, line.m_direction.z * t + line.m_start.z);
		point -= edge.m_start;
		float share = point.Dot(edge.m_direction);
		if (share >= 0.0f && share <= edgeSquared)
		{
			share /= edgeSquared;
			*fraction = t;
			position.x = edge.m_direction.x * share + edge.m_start.x;
			position.y = edge.m_direction.y * share + edge.m_start.y;
			position.z = edge.m_direction.z * share + edge.m_start.z;
			return true;
		}
	}

	b = 2.0f * differenceDotLine;
	float root = b * b - 4.0f * lineSquared * (distanceSquared - radius * radius);
	if (!(root > 0.0f))
		return false;
	root = sqrtf(root);
	float scale = 0.5f / lineSquared;
	float t = (root - b) * scale;
	float t2 = (-b - root) * scale;
	t = t < t2 ? t : t2;
	if (t < 0.0f || t >= *fraction)
		return false;
	*fraction = t;
	position = edge.m_start;
	return true;
}
