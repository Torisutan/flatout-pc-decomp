// Map of the places that belong to the track, one bit for each.
// File name: inferred (0x468360).
#include "FloatToInt.h"
#include "TrackMap.h"
#include "VectorMath.h"

// FUNCTION: FLATOUT 0x00468360
// name: inferred - looks up the bit for the place of the point
int TrackMap::Contains(const Vector3 &point) const
{
	Vector2 size(m_right - m_left, m_back - m_front);
	Vector2 scale(1.0f / size.x, 1.0f / size.y);
	Vector2 place(point.x - m_left, point.z - m_front);
	place.x *= scale.x;
	place.y *= scale.y;
	if (place.x < 0.0f || place.x >= 1.0f || place.y < 0.0f || place.y > 1.0f)
		return 0;
	int index = (FloatToInt(place.y * m_depth) << 9) + FloatToInt(place.x * m_width);
	if (index < 0 || index >= 512 * 512)
		return 0;
	return !(m_outside[index >> 3] & (1 << (index & 7)));
}
