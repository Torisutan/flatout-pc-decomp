// The sun and its flares.
// File name: string - "data/global/flares/" 0x664318, "FlareMap" and "Flares" in the function 0x4c6a00 that reads the script.
#ifndef FLARES_H
#define FLARES_H

#include "DynamicObject.h"
#include "Material.h"

// name: inferred - one flare of the script: "UVTopLeft", "UVBottomRight", "Size", "Sharpness", "Location" and "AngleScale" in 0x4c6a00
struct Flare;

// name: string - see above
class Flares
{
public:
	~Flares();

	Material m_unk0;		// +0x000
	int m_unkA0[4];			// +0x0A0
	Material m_unkB0;		// +0x0B0
	Flare *m_flares;		// +0x150, from malloc
	int m_unk154[20];		// +0x154
	RefCounted *m_unk1A4;	// +0x1A4
	int m_unk1A8[6];		// +0x1A8
	Dummy m_unk1C0;			// +0x1C0
	int m_unk2B0[144];		// +0x2B0
	Material m_unk4F0;		// +0x4F0
	RefCounted *m_unk590;	// +0x590
};

#endif
