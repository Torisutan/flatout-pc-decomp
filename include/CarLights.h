// Lights of a car: head, brake and reversing lights.
// File name: inferred (string "Lights" 0x65e178, 0x422e50 reads that section of the file of the car).
#ifndef CAR_LIGHTS_H
#define CAR_LIGHTS_H

#include "Material.h"

// name: inferred - when a lamp shines
enum LampType
{
	LAMP_ALWAYS,
	LAMP_BRAKE,
	LAMP_REVERSE
};

// name: inferred - the visible shine of a lamp
struct Lamp
{
	int m_unk0[16];			// +0x00
	ObjectNode *m_parent;	// +0x40, 0x41d6a0 sets it to the root node of the car
	int m_unk44[18];		// +0x44
	float m_brightness;		// +0x8C
};

// name: inferred - up to four lamps behind one glass, ~Car frees the lamps and the light
struct CarLight
{
	int m_unk0[6];			// +0x00
	Material *m_material;	// +0x18
	Texture *m_texture;		// +0x1C
	Texture *m_brokenTexture;	// +0x20
	int m_isWorking;		// +0x24
	int m_numLamps;			// +0x28
	int m_types[4];			// +0x2C, a LampType
	Lamp *m_lamps[4];		// +0x3C
};

#endif
