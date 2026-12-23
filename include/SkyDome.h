// The sky around the track: dome, clouds and horizon.
// File name: string - "Skydome ref overflow" 0x664b4c, "Cloud ref overflow" and "Horizon ref overflow" in the functions that build it.
#ifndef SKYDOME_H
#define SKYDOME_H

#include "LineBatch.h"
#include "Material.h"

// name: string - see above; 0x1BB0 bytes, 0x4d38d0, 0x4d3ef0 and 0x4d47d0 fill the three parts
class SkyDome
{
public:
	SkyDome();
	~SkyDome();

	int m_unk0[1554];			// +0x0000
	int m_unk1848;				// +0x1848
	DrawCall m_unk184C;			// +0x184C
	Material m_unk1880;			// +0x1880
	DrawCall m_unk1920[2];		// +0x1920
	Material m_unk1990[2];		// +0x1990
	int m_unk1AD0[2];			// +0x1AD0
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

	SkyDome *m_sky;			// +0x0
};

#endif
