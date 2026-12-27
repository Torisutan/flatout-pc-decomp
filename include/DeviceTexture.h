// Textures made with Direct3D.
// File name: inferred (vtable 0x667b80, 0x50adc0 releases all of them).
#ifndef DEVICETEXTURE_H
#define DEVICETEXTURE_H

#include <windows.h>
#include <d3d9.h>
#include <ddraw.h>
#include "BlockList.h"
#include "Material.h"

class File;

// name: inferred - values of Texture::m_unk8, from the Direct3D functions 0x509f10 and 0x50ab60 call
enum
{
	TEXTURE_SURFACE = 1,	// a surface alone, 0x509da0 makes it for the depth buffer
	TEXTURE_2D = 2,
	TEXTURE_VOLUME = 3,		// no function makes one, 0x50adc0 releases it
	TEXTURE_CUBE = 4
};

enum
{
	TEXTURE_LOADED = 1,		// name: inferred - bits of Texture::m_flags
	TEXTURE_LOST = 2,		// 0x50ae70 sets it before the reset, 0x50aee0 takes it away
	TEXTURE_CREATED = 4,	// 0x50ba50 and 0x50bc60
	TEXTURE_FILLED = 4		// 0x509f10 has put pixels into it
};

extern int g_textureMemory;	// 0x006c0120

// name: inferred - index in g_deviceFormats, the names follow the Direct3D formats there
enum
{
	FORMAT_SCREEN = 1,		// the one of the back buffer
	FORMAT_P8,
	FORMAT_X1R5G5B5,
	FORMAT_R5G6B5,
	FORMAT_R8G8B8,
	FORMAT_X8R8G8B8,
	FORMAT_V8U8,
	FORMAT_L6V5U5,
	FORMAT_X8L8V8U8,
	FORMAT_Q8W8V8U8,
	FORMAT_DXT1,
	FORMAT_DXT2,
	FORMAT_DXT3,
	FORMAT_DXT4,
	FORMAT_DXT5,
	FORMAT_A1R5G5B5,
	FORMAT_A4R4G4B4,
	FORMAT_A8R8G8B8,
	FORMAT_A8,
	NUM_FORMATS
};

// name: inferred - bits of g_formatUses, 0x50ac50
enum
{
	FORMAT_IS_TEXTURE = 2,
	FORMAT_IS_VOLUME = 4,
	FORMAT_IS_CUBE = 8,
	FORMAT_IS_TARGET = 0x10,
	FORMAT_IS_TARGET_TEXTURE = 0x20,
	FORMAT_IS_TARGET_CUBE = 0x80,
};

// name: inferred - bits of the flags of FindTextureFormat 0x50be50, the lower two choose in 0x50c460 how much smaller the texture gets
enum
{
	TEXTURE_ONE_LEVEL = 0x04,		// 0x50b660 asks for one level with it and for all without
	TEXTURE_TRUE_COLOR = 0x08,		// 24 or 32 bits before 16 bits, not compressed
	TEXTURE_NOT_COMPRESSED = 0x10,
	TEXTURE_COMPRESSED = 0x20
};

// VTABLE: FLATOUT 0x00667b80
// INSTANCE: FLATOUT 0x0050ca90 ??_GDeviceTexture@@UAEPAXI@Z
// name: inferred - a texture with its Direct3D object
class DeviceTexture : public Texture
{
public:
	DeviceTexture(const char *name, int flags);
	~DeviceTexture();
	virtual bool Load(int face, int level, const RECT *rect, const void *pixels, int format, int pitch, const RECT *sourceRect);
	virtual bool Lock(int face, int level, LockedTexture *locked, const RECT *rect, int flags);
	virtual void Unlock(int face, int level);
	virtual void Update(Texture *source);
	virtual void Clear();

	HRESULT CreateDepthSurface(int format, unsigned int width, unsigned int height);
	HRESULT Create(int format, unsigned int width, unsigned int height, int numLevels, DWORD usage, D3DPOOL pool);
	HRESULT CreateCube(int format, unsigned int edge, int numLevels, DWORD usage, D3DPOOL pool);
	bool LoadLevels(const DDSURFACEDESC2 &desc, File *file);	// 0x00509fe0
	bool LoadLevels(const DDSURFACEDESC2 &desc, const unsigned char *data);	// 0x0050a5c0

	// name: inferred - gives the Direct3D object back, expanded in 0x5099a0, 0x50adc0 and 0x50ae70
	void Free()
	{
		if (m_texture)
		{
			switch (m_unk8)
			{
			case TEXTURE_SURFACE:
				((IDirect3DSurface9 *)m_texture)->Release();
				break;
			case TEXTURE_2D:
			case TEXTURE_VOLUME:
			case TEXTURE_CUBE:
				m_texture->Release();
				break;
			}
			m_texture = NULL;
			g_textureMemory -= m_size;
		}
	}

	// name: inferred - size and format of a level, whichever of the two kinds the texture is, expanded in 0x509fe0 and 0x50a5c0, which read m_texture again in each case
	HRESULT GetLevelDesc(unsigned int level, D3DSURFACE_DESC *desc)
	{
		switch (m_unk8)
		{
		case TEXTURE_2D:
			return ((IDirect3DTexture9 *)m_texture)->GetLevelDesc(level, desc);
		case TEXTURE_CUBE:
			return ((IDirect3DCubeTexture9 *)m_texture)->GetLevelDesc(level, desc);
		}
		return E_FAIL;
	}
	// name: inferred - locks a level for writing, expanded in 0x509fe0 and 0x50a5c0, which read m_texture again in each case
	HRESULT LockLevel(unsigned int face, unsigned int level, D3DLOCKED_RECT *locked)
	{
		switch (m_unk8)
		{
		case TEXTURE_2D:
			return ((IDirect3DTexture9 *)m_texture)->LockRect(level, locked, NULL, 0);
		case TEXTURE_CUBE:
			return ((IDirect3DCubeTexture9 *)m_texture)->LockRect((D3DCUBEMAP_FACES)face, level, locked, NULL, 0);
		}
		return E_FAIL;
	}
	// name: inferred - the counterpart of LockLevel, expanded in 0x509fe0 and 0x50a5c0, which read m_texture again in each case
	void UnlockLevel(unsigned int face, unsigned int level)
	{
		switch (m_unk8)
		{
		case TEXTURE_2D:
			((IDirect3DTexture9 *)m_texture)->UnlockRect(level);
			break;
		case TEXTURE_CUBE:
			((IDirect3DCubeTexture9 *)m_texture)->UnlockRect((D3DCUBEMAP_FACES)face, level);
			break;
		}
	}
	// name: inferred - the surface of a level, expanded in 0x509fe0 and 0x50a5c0, which read m_texture again in each case
	HRESULT GetLevelSurface(unsigned int face, unsigned int level, IDirect3DSurface9 **surface)
	{
		switch (m_unk8)
		{
		case TEXTURE_2D:
			return ((IDirect3DTexture9 *)m_texture)->GetSurfaceLevel(level, surface);
		case TEXTURE_CUBE:
			return ((IDirect3DCubeTexture9 *)m_texture)->GetCubeMapSurface((D3DCUBEMAP_FACES)face, level, surface);
		}
		return E_FAIL;
	}

	int m_size;				// +0x4C, bytes of all levels
	IDirect3DBaseTexture9 *m_texture;	// +0x50, for TEXTURE_SURFACE an IDirect3DSurface9
	D3DFORMAT m_deviceFormat;	// +0x54
	D3DPOOL m_pool;			// +0x58
	DWORD m_usage;			// +0x5C
};

int FindFormat(D3DFORMAT format);
int FindFileFormat(const DDPIXELFORMAT &format);	// 0x0050c5e0
void ReleaseTextures();
void FreeLostTextures();
void RestoreTextures();

extern BlockList<DeviceTexture *> g_deviceTextures;	// 0x00695170
extern D3DFORMAT g_deviceFormats[NUM_FORMATS];			// 0x00694a70, by Texture::m_format
extern int g_screenFormat;								// 0x006c0124, index of the back buffer's format
extern unsigned char g_formatUses[NUM_FORMATS];			// 0x006bff34

#endif
