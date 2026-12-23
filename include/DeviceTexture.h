// Textures made with Direct3D.
// File name: inferred (vtable 0x667b80, 0x50adc0 releases all of them).
#ifndef DEVICETEXTURE_H
#define DEVICETEXTURE_H

#include <windows.h>
#include <d3d9.h>
#include "BlockList.h"
#include "Material.h"

enum
{
	TEXTURE_FLAT = 1,		// name: inferred - values of Texture::m_unk8, 0x50adc0 treats 1 apart from 2 to 4
	TEXTURE_UNK2 = 2,
	TEXTURE_UNK3 = 3,
	TEXTURE_CUBE = 4		// 0x506b10 takes one of the faces
};

// name: inferred - a texture with its Direct3D object
class DeviceTexture : public Texture
{
public:
	int m_unk40[3];			// +0x40
	int m_size;				// +0x4C, bytes, 0x50adc0 takes it off g_textureMemory
	IDirect3DBaseTexture9 *m_texture;	// +0x50
};

void ReleaseTextures();

extern BlockList<DeviceTexture *> g_deviceTextures;	// 0x00695170
extern int g_textureMemory;							// 0x006c0120

#endif
