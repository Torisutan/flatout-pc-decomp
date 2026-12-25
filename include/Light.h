// Lights and the memory for what is drawn in a viewport.
// File name: inferred (functions 0x4f3320..0x4f3800).
#ifndef LIGHT_H
#define LIGHT_H

#include <stdlib.h>
#include "DynamicObject.h"
#include "LineBatch.h"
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

enum
{
	NUM_DRAW_LAYERS = 20,		// name: inferred - number of lists in 0x4f37f0 and 0x4f38a0
	MAX_SORTED_MATERIALS = 1024	// name: inferred - materials with a number of their own in 0x4f38c0, 10 bits of the key
};

// name: inferred - what is drawn in one viewport, a list for each m_layer of the parts
class DrawLists
{
public:
	DrawLists();			// 0x004f37f0

	void Clear();				// 0x004f38a0
	void DrawLayer(int layer);	// 0x004f38c0
	void DrawLayer2(int layer);	// 0x004f3c30
	void DrawTransparent(int layer);	// 0x004f3fa0
	void DrawFarToNear(int layer);	// 0x004f4290
	void DrawLeaves(int layer, Material *material);	// 0x004f44c0
	void DrawFarTrees(int layer, Material *material);	// 0x004f4bc0
	void DrawFarTreeShapes(int layer, Material *material);	// 0x004f61c0
	void DrawWithMaterial(int layer, Material *material);	// 0x004f5680
	void DrawTransparentWithMaterial(Material *material, int layer);	// 0x004f5780
	void DrawSkins(int layer);	// 0x004f59e0
	void DrawWithMaterials(int layer, Material *materials);	// 0x004f5d50
	void DrawWithTextures(int layer, Material *materials);	// 0x004f5f80
	void DrawEntries(Material *material);		// 0x004f6c10
	void DrawSkinEntries(Material *material);	// 0x004f6cf0
	void DrawEntries2(Material *material);		// 0x004f6da0
	void DrawTransparentEntries(Material *material);	// 0x004f6ed0

	DrawList m_lists[NUM_DRAW_LAYERS];	// +0x000
	PointerList<DrawEntry *> m_entries;	// +0x140, entries that are drawn with the same material
	const void *m_place;		// +0x14C, of the last entry; the address of the object itself: none yet
	int m_unk150[2];			// +0x150
};

#endif
