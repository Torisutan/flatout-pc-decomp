// Map of the places that belong to the track, one bit for each.
// File name: inferred (0x468360, the pointer is at +0x26B8 of RaceTrack).
#ifndef TRACKMAP_H
#define TRACKMAP_H

#include <string.h>
#include "VectorMath.h"

// name: inferred - a place in parts of the size of the map, expanded in 0x468360. The two conversions behind it are expanded there too, so its four
// limits are one condition for the compiler
inline bool IsOutside(const Vector2 &place)
{
	return place.x < 0.0f || place.x >= 1.0f || place.y < 0.0f || place.y > 1.0f;
}

// name: inferred - 512 times 512 bits, 0x448c90 tells a driver outside of it the way back
struct TrackMap
{
	// name: inferred - expanded in 0x4688d0
	TrackMap()
	{
		m_width = 512.0f;
		m_depth = 512.0f;
		memset(m_outside, 0, sizeof(m_outside));
		m_topLeft = Vector2(-1000.0f, 1000.0f);
		m_bottomRight = Vector2(1000.0f, -1000.0f);
	}
	~TrackMap() {}	// 0x469640 compares the pointer with NULL before it frees the map
	void Load(const char *path);				// 0x004684d0
	int Contains(const Vector3 &point) const;	// 0x00468360

	Vector2 m_topLeft;		// +0x00, name: string - "ResetMapTopLeft" and "ResetMapBottomRight" in the file
	Vector2 m_bottomRight;	// +0x08
	float m_width;			// +0x10, number of places in both directions
	float m_depth;			// +0x14
	unsigned char m_outside[512 * 512 / 8];	// +0x18, a bit is set where the place does not belong to the track
};

#endif
