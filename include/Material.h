// Drawing state with a texture and colours.
// File name: inferred (0x4efbf0 sets the same start values that a Direct3D material has: white diffuse and specular, black ambient and emissive).
#ifndef MATERIAL_H
#define MATERIAL_H

#include <windows.h>
#include "GameString.h"
#include "RefCounted.h"
#include "VectorMath.h"

// name: inferred - pixels of a locked texture, 0x50ab60 fills it
struct LockedTexture
{
	int m_pitch;			// +0x00
	unsigned char *m_bits;	// +0x04
};

// INSTANCE: FLATOUT 0x00667b98 ??_7Texture@@6B@
// INSTANCE: FLATOUT 0x0050cab0 ??_GTexture@@UAEPAXI@Z
// name: inferred - counted object, Material holds references to it
class Texture : public RefCounted
{
public:
	virtual ~Texture() {}
	virtual bool Load(int face, int level, const RECT *rect, const void *pixels, int format, int pitch, const RECT *sourceRect) = 0;
	virtual bool Lock(int face, int level, LockedTexture *locked, const RECT *rect, int flags) = 0;
	virtual void Unlock(int face, int level) = 0;
	virtual void Update(Texture *source) = 0;	// copies the changed parts of a texture in system memory
	virtual void Clear();

	int m_unk8;			// +0x08
	int m_format;		// +0x0C, a value of FindTextureFormat
	int m_flags;		// +0x10, 1: loaded
	int m_loadFlags;	// +0x14
	int m_unk18;		// +0x18
	String m_name;		// +0x1C
	unsigned int m_width;	// +0x38
	unsigned int m_height;	// +0x3C
	unsigned int m_numLevels;	// +0x40
	float m_unk44;			// +0x44, 0x4d47d0 adds 1 to both
	float m_unk48;			// +0x48
};

// FUNCTION: FLATOUT 0x0050dec0
// name: inferred - start values, last entry of the table 0x667b98
inline void Texture::Clear()
{
	m_unk8 = 0;
	m_flags = 0;
	m_loadFlags = 0;
	m_unk18 = 0;
	m_width = 0;
	m_height = 0;
	m_numLevels = 0;
	m_unk44 = 0.0f;
	m_unk48 = 0.0f;
}

class Shader;

// name: inferred - 0xA0 bytes, allocated in 0x4f06e0
class Material
{
public:
	Material() { Reset(); }
	explicit Material(const char *name);	// 0x004efab0
	Material(const Material &material);	// 0x004efaf0
	void Reset();	// 0x004efbf0

	Texture *m_texture;		// +0x00
	int m_unk4;				// +0x04
	Texture *m_unk8;		// +0x08, second texture: the lights of a car store here what 0x4efe40 has loaded
	Texture *m_unkC;		// +0x0C, 0x41ed30 uses it when m_unk8 is taken
	Shader *m_shader;		// +0x10, see 0x5073b0
	int m_unk14;			// +0x14
	int m_unk18;			// +0x18
	Vector4 m_unk20;		// +0x20, aligned to 16 bytes: 0x4efbf0 and 0x4efaf0 leave out the four bytes in front of it
	Vector4 m_unk30;		// +0x30
	Vector4 m_unk40;		// +0x40
	Vector4 m_unk50;		// +0x50
	float m_unk60;			// +0x60
	int m_unk64;			// +0x64
	int m_flags;			// +0x68
	String m_name;			// +0x6C
	int m_unk88;			// +0x88
	int m_unk8C;			// +0x8C
	int m_unk90;			// +0x90
	unsigned int m_sortKey;	// +0x94, name: inferred - 0x4f38c0 fills it while it sorts and clears it afterwards
	int m_unk98;			// +0x98
	int m_unk9C;			// +0x9C
};

// INSTANCE: FLATOUT 0x004efa90 ??0Material@@QAE@XZ
// INSTANCE: FLATOUT 0x0041d650 ??_GMaterial@@QAEPAXI@Z

#endif
