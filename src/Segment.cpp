// File name: inferred, see Segment.h.
#include "Segment.h"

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
