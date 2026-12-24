// Lights of a car: head, brake and reversing lights.
// File name: inferred (string "Lights" 0x65e178, 0x422e50 reads that section of the file of the car).
#ifndef CAR_LIGHTS_H
#define CAR_LIGHTS_H

#include "Array.h"
#include "DynamicObject.h"
#include "LineBatch.h"
#include "Material.h"
#include "RenderDevice.h"

// name: inferred - when a lamp shines
enum LampType
{
	LAMP_ALWAYS,
	LAMP_BRAKE,
	LAMP_REVERSE
};

extern Material g_lampMaterial;		// 0x00694f30
extern DrawCall g_lampDrawCall;		// 0x00694fd0
extern int g_lampsReady;			// 0x006c0054, set when the first lamp is made

// name: inferred - the visible shine of a lamp, members are named after the fields of "Flares" that 0x422e50 reads
struct Lamp
{
	// name: inferred - expanded in 0x422e50, the first one prepares what all lamps are drawn with
	Lamp()
	{
		m_sharpness = 1.0f;
		m_size.x = 1.0f;
		m_size.y = 1.0f;
		m_radius = 1.0f;
		m_maxAlpha = 1.0f;
		m_brightness = 1.0f;
		m_parent = NULL;
		m_minAlpha = 0.0f;
		m_mapping.x = 0.0f;
		m_mapping.y = 0.0f;
		m_mapping.z = 1.0f;
		m_mapping.w = 1.0f;
		PrepareDrawing();
	}
	// name: inferred - expanded in 0x422e50, does its work only once
	static void PrepareDrawing()
	{
		if (g_lampsReady)
			return;
		g_lampsReady = 1;
		g_lampDrawCall.m_memory = 0;
		g_lampDrawCall.m_indices = 0;
		g_lampDrawCall.m_vertexSize = 24;
		g_lampDrawCall.m_format = D3DFVF_XYZ | D3DFVF_DIFFUSE | D3DFVF_TEX1;
		g_lampDrawCall.m_primitiveType = D3DPT_TRIANGLELIST;
		g_lampMaterial.m_shader = g_renderDevice->GetShader(15);
		g_lampMaterial.m_unk14 = 2;
		g_lampMaterial.m_flags = 2;
	}

	~Lamp() {}	// evidence: 0x41cf90 tests the pointer before it frees a lamp, so there is a destructor

	Matrix m_matrix;		// +0x00
	ObjectNode *m_parent;	// +0x40, 0x41d6a0 sets it to the root node of the car
	Vector3 m_corners[4];	// +0x44
	float m_sharpness;		// +0x74
	float m_radius;			// +0x78
	Vector2 m_size;			// +0x7C
	float m_minAlpha;		// +0x84
	float m_maxAlpha;		// +0x88
	float m_brightness;		// +0x8C
	Vector4 m_mapping;		// +0x90
};

void DrawLamps(const CameraView *view);	// 0x004c2c80
extern PointerList<Lamp *> g_lamps;	// 0x006c3fac, those of the cars in the world

// name: inferred - expanded in 0x42db60
inline void RemoveLamp(Lamp *lamp)
{
	Lamp **other = g_lamps.Begin();
	while (other != g_lamps.End() && *other != lamp)
		other++;
	g_lamps.Erase(other);
}

// name: inferred - up to four lamps behind one glass, ~Car frees the lamps and the light
struct CarLight
{
	// name: inferred - expanded in 0x422e50
	CarLight()
	{
		m_isWorking = 1;
		m_numLamps = 0;
		m_point = NULL;
	}
	// name: inferred - expanded in 0x41cf90
	~CarLight()
	{
		for (int i = 0; i < m_numLamps; i++)
			delete m_lamps[i];
	}

	const PartPoint *m_point;	// +0x00, the point of the body next to the light
	Vector3 m_position;		// +0x04
	Vector2 m_damageSpeed;	// +0x10
	Material *m_material;	// +0x18
	Texture *m_texture;		// +0x1C
	Texture *m_brokenTexture;	// +0x20
	int m_isWorking;		// +0x24
	int m_numLamps;			// +0x28
	int m_types[4];			// +0x2C, a LampType
	Lamp *m_lamps[4];		// +0x3C
};

Dummy *FindRequiredDummy(const PointerList<Dummy *> &dummies, const char *name);
Material *FindRequiredMaterial(const Array<Material *> &materials, const char *name);

#endif
