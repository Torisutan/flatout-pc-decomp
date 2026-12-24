// Bushes and grass of the track.
// File name: inferred (0x47e6d0 and 0x47e7d0 draw them, no string names them).
#ifndef PLANT_H
#define PLANT_H

#include "Material.h"
#include "SectorTree.h"
#include "VectorMath.h"

// name: inferred - one of them in 12 bytes, 0x47e7d0 makes a quad from each
struct Plant
{
	~Plant() {}	// evidence: the array of 0x4bc860 has its size in front of it, so there is a destructor

	union
	{
		int m_place;				// +0x00, 12 bits for x and 12 for z, 0 to 4095 are the ends of the range in PlantSettings
		struct
		{
			unsigned char m_unk0[3];	// +0x00, the same as m_place
			unsigned char m_bits;	// +0x03, two bits for the column of the picture, two for the row and the kind, four for the time of the sway
		};
	};
	unsigned short m_y;				// +0x04
	unsigned char m_angle;			// +0x06, 256 are a whole turn
	unsigned char m_size;			// +0x07, between the smallest and the largest of the kind
	DWORD m_color;					// +0x08, 0x47e7d0 puts the alpha in the highest byte
};

enum
{
	NUM_PLANT_KINDS = 4,		// name: inferred - loop in 0x47e6d0
	NUM_PLANT_SIZES = 256		// name: inferred - loop in 0x47e6d0
};

// name: inferred - range of a coordinate
struct PlantRange
{
	float m_min;	// +0x0
	float m_max;	// +0x4
};

// name: inferred - what all of them have in common
struct PlantSettings
{
	Material m_material;						// +0x00
	Vector2 m_minSizes[NUM_PLANT_KINDS];		// +0xA0, width and height
	Vector2 m_maxSizes[NUM_PLANT_KINDS];		// +0xC0
	PlantRange m_x;								// +0xE0
	PlantRange m_y;								// +0xE8
	PlantRange m_z;								// +0xF0
	Sector *m_sectors;							// +0xF8. Part of this type because the material aligns its size to 16
	Plant *m_plants;							// +0xFC, of all sectors
};

#endif
