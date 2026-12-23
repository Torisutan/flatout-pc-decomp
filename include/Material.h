// Drawing state with a texture and colours.
// File name: inferred (0x4efbf0 sets the same start values that a Direct3D material has: white diffuse and specular, black ambient and emissive).
#ifndef MATERIAL_H
#define MATERIAL_H

#include "GameString.h"

// name: inferred - counted object, Material holds references to it
class Texture
{
public:
	virtual ~Texture();

	void Release()
	{
		if (--m_references <= 0)
			delete this;
	}

	int m_references;	// +0x04
	int m_unk8;			// +0x08
	int m_unkC;			// +0x0C
	int m_flags;		// +0x10, 1: loaded
	int m_loadFlags;	// +0x14
	int m_unk18;		// +0x18
	String m_name;		// +0x1C
	unsigned int m_width;	// +0x38
	unsigned int m_height;	// +0x3C
};

class Shader;

// name: inferred - 0xA0 bytes, allocated in 0x4f06e0
class Material
{
public:
	Material() { Reset(); }
	void Reset();	// 0x004efbf0

	Texture *m_texture;		// +0x00
	int m_unk4;				// +0x04
	int m_unk8;				// +0x08
	int m_unkC;				// +0x0C
	Shader *m_shader;		// +0x10, see 0x5073b0
	int m_unk14;			// +0x14
	int m_unk18;			// +0x18
	int m_unk1C;			// +0x1C
	float m_unk20[4];		// +0x20
	float m_unk30[4];		// +0x30
	float m_unk40[4];		// +0x40
	float m_unk50[4];		// +0x50
	float m_unk60;			// +0x60
	int m_unk64;			// +0x64
	int m_flags;			// +0x68
	String m_name;			// +0x6C
	int m_unk88;			// +0x88
	int m_unk8C;			// +0x8C
	int m_unk90;			// +0x90
	int m_unk94;			// +0x94
	int m_unk98;			// +0x98
	int m_unk9C;			// +0x9C
};

#endif
