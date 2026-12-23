// The sky around the track: dome, clouds and horizon.
// File name: string - "Skydome ref overflow" 0x664b4c, "Cloud ref overflow" and "Horizon ref overflow" in the functions that build it.
#ifndef SKYDOME_H
#define SKYDOME_H

#include "LineBatch.h"
#include "Material.h"

class CameraView;

// name: inferred - parts of the sky, 0x4d4ab0
enum
{
	SKY_CLOUDS = 1,
	SKY_HIGH_CLOUDS = 2,
	SKY_DOME = 4,
	SKY_HORIZON = 8,
	HORIZON_VERTICES = 520	// name: inferred - four strips with 65 pairs
};

// name: string - see above; 0x1BB0 bytes, 0x4d38d0, 0x4d3ef0 and 0x4d47d0 fill the three parts
class SkyDome
{
public:
	SkyDome();
	~SkyDome();

	void ScrollClouds(const Vector3 &position, int time);	// 0x004d4750
	void BuildHorizon(const char *texture, float radius, float height, float bottom);	// 0x004d47d0
	void Draw(const CameraView *view, int time, int parts);	// 0x004d4ab0

	int m_unk0[1549];			// +0x0000
	float m_unk1834;			// +0x1834, 0x4d4750 divides them
	float m_unk1838;			// +0x1838
	int m_unk183C;				// +0x183C
	float m_cloudHeight;		// +0x1840, name: inferred - 0x4d4ab0 moves the first cloud layer up by it
	int m_unk1844;				// +0x1844
	int m_parts;				// +0x1848, name: inferred - SKY_ flags of the parts that are built
	DrawCall m_unk184C;			// +0x184C
	Material m_unk1880;			// +0x1880
	DrawCall m_unk1920[2];		// +0x1920
	Material m_unk1990[2];		// +0x1990
	float m_scroll[2];			// +0x1AD0, name: inferred - the same as in g_cloudScroll
	DrawCall m_unk1AD8;			// +0x1AD8
	Material m_unk1B10;			// +0x1B10
};

// name: inferred - owns the sky, constructed between the nodes and the materials of the scene in 0x4b8eb0, destroyed in 0x4b8f40
struct SkyDomeOwner
{
	SkyDomeOwner() : m_sky(new SkyDome) {}
	~SkyDomeOwner()
	{
		delete m_sky;
		m_sky = NULL;
	}

	// name: inferred - with a view volume that reaches 50000 far
	void Draw(CameraView *view, int time, float aspectRatio, int parts);	// 0x004c8a80

	SkyDome *m_sky;			// +0x0
};

extern Vector4 g_cloudScroll;	// 0x006c44c0, name: inferred - constant 32 of the shader of the clouds

#endif
