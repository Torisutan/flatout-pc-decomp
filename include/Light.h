// Lights and the buffers for the shadows that they make.
// File name: inferred (functions 0x4f3320..0x4f3800).
#ifndef LIGHT_H
#define LIGHT_H

#include <stdlib.h>
#include "DynamicObject.h"
#include "Memory.h"
#include "VectorMath.h"

// name: inferred - the members from +0xF0 follow D3DLIGHT9 and 0x4f3320 gives them the values of a white light
class Light : public Dummy
{
public:
	Light()		// expanded in 0x47bf60
	{
		m_unk4 = 2;
		SetDefaults();
	}

	void SetDefaults();			// 0x004f3320

	int m_type;					// +0x0F0
	int m_unkF4[3];				// +0x0F4
	Vector4 m_diffuse;			// +0x100
	Vector4 m_specular;			// +0x110
	Vector4 m_ambient;			// +0x120
	float m_range;				// +0x130
	float m_falloff;			// +0x134
	float m_attenuation0;		// +0x138
	float m_attenuation1;		// +0x13C
	float m_attenuation2;		// +0x140
	float m_theta;				// +0x144
	float m_phi;				// +0x148
	float m_unk14C;				// +0x14C
};

// name: inferred - memory that is filled from the start to the end
struct ShadowBuffer
{
	ShadowBuffer() : m_begin(NULL), m_current(NULL), m_end(NULL) {}
	~ShadowBuffer() { free(m_begin); }		// 0x004f37e0

	void Allocate(unsigned int size)
	{
		m_begin = (char *)malloc(size);
		m_current = m_begin;
		m_end = m_begin + size;
	}

	char *m_begin;				// +0x0
	char *m_current;			// +0x4
	char *m_end;				// +0x8
	int m_unkC;					// +0xC
};

// name: inferred - what the shadows of one viewport need
class ShadowBuffers
{
public:
	ShadowBuffers();			// 0x004f37f0

	static void SetDetail(int detail);	// 0x004f3460

	ShadowBuffer m_buffers[20];	// +0x000
	PointerArray m_unk140;		// +0x140
	int m_unk14C[3];			// +0x14C

	// name: inferred - the alpha of a shadow goes from 255 to 0 between start and end, the scale is 255 / (end - start)
	static float s_unk694660[2];	// 0x00694660
	static float s_fadeEnd[2];		// 0x00694668
	static float s_fadeStart[2];	// 0x00694670
	static float s_fadeScale[2];	// 0x00694678
};

#endif
