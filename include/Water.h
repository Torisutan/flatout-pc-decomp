// The water of the track.
// File name: inferred (0x4c6970, the pointer is at +0xD08 of the scene).
#ifndef WATER_H
#define WATER_H

#include "BlockList.h"

class Material;

// name: inferred - 0x4686f0 gives it the materials with the name "water"
class Water
{
public:
	~Water();
	void AddMaterial(Material *material);

	int m_unk0;			// +0x00
	int m_unk4;			// +0x04
	void *m_unk8;		// +0x08
	int m_unkC[2];		// +0x0C
	BlockList<Material *> m_materials;	// +0x14
};

#endif
