// Map of the track on the screen, shown when Settings::m_ingameMap is set.
// File name: inferred (0x477e10 to 0x477ef0, the pointer is at +0x26B4 of RaceTrack).
#ifndef INGAMEMAP_H
#define INGAMEMAP_H

#include "Material.h"
#include "VectorMath.h"

class Race;

// name: inferred - from the setting that switches it on. The members come from "data/map.bed" of the track, see 0x4688d0
class IngameMap
{
public:
	IngameMap();				// 0x00477e10
	// name: inferred - 0x469640 calls it, all of it is made by the compiler
	// INSTANCE: FLATOUT 0x00477e80 ??1IngameMap@@QAE@XZ
	void Draw(Race *race);		// 0x00477ef0
	// name: inferred - expanded in 0x4688d0, which reads the second value first
	void SetWorld(const Vector2 &topLeft, const Vector2 &bottomRight)
	{
		m_worldTopLeft = topLeft;
		m_worldBottomRight = bottomRight;
	}
	// name: inferred - expanded in 0x4688d0, which reads the pointer to the map only once for both
	void SetScreen(const Vector2 &position, const Vector2 &size)
	{
		m_screenPos = position;
		m_screenSize = size;
	}

	Material m_map;				// +0x000, name: string - "MapTexture"
	Material m_icons;			// +0x0A0, name: string - "data/global/overlay/MapIcons.tga"
	Vector2 m_worldTopLeft;		// +0x140, name: string - "WorldTopLeft"
	Vector2 m_worldBottomRight;	// +0x148, name: string - "WorldBottomRight"
	Vector2 m_screenPos;		// +0x150, name: string - "ScreenPos"
	Vector2 m_screenSize;		// +0x158, name: string - "ScreenSize"
};

#endif
