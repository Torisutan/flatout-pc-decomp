// File name: inferred, see DeviceTexture.h.
#include "DeviceTexture.h"
#include "File.h"
#include "Image.h"
#include "Protection.h"
#include "RenderDevice.h"

BlockList<DeviceTexture *> g_deviceTextures;
int g_textureMemory;
int g_screenFormat;
unsigned char g_formatUses[NUM_FORMATS];
D3DFORMAT g_deviceFormats[NUM_FORMATS] =
{
	D3DFMT_UNKNOWN,
	D3DFMT_UNKNOWN,
	D3DFMT_P8,
	D3DFMT_X1R5G5B5,
	D3DFMT_R5G6B5,
	D3DFMT_R8G8B8,
	D3DFMT_X8R8G8B8,
	D3DFMT_V8U8,
	D3DFMT_L6V5U5,
	D3DFMT_X8L8V8U8,
	D3DFMT_Q8W8V8U8,
	D3DFMT_DXT1,
	D3DFMT_DXT2,
	D3DFMT_DXT3,
	D3DFMT_DXT4,
	D3DFMT_DXT5,
	D3DFMT_A1R5G5B5,
	D3DFMT_A4R4G4B4,
	D3DFMT_A8R8G8B8,
	D3DFMT_A8
};

// FUNCTION: FLATOUT 0x00509830
// name: inferred - index in g_deviceFormats, 0 for others
int FindFormat(D3DFORMAT format)
{
	int result = 0;
	switch (format)
	{
	case D3DFMT_P8:
		result = FORMAT_P8;
		break;
	case D3DFMT_X1R5G5B5:
		result = FORMAT_X1R5G5B5;
		break;
	case D3DFMT_R5G6B5:
		result = FORMAT_R5G6B5;
		break;
	case D3DFMT_R8G8B8:
		result = FORMAT_R8G8B8;
		break;
	case D3DFMT_X8R8G8B8:
		result = FORMAT_X8R8G8B8;
		break;
	case D3DFMT_V8U8:
		result = FORMAT_V8U8;
		break;
	case D3DFMT_L6V5U5:
		result = FORMAT_L6V5U5;
		break;
	case D3DFMT_X8L8V8U8:
		result = FORMAT_X8L8V8U8;
		break;
	case D3DFMT_Q8W8V8U8:
		result = FORMAT_Q8W8V8U8;
		break;
	case D3DFMT_DXT1:
		result = FORMAT_DXT1;
		break;
	case D3DFMT_DXT2:
		result = FORMAT_DXT2;
		break;
	case D3DFMT_DXT3:
		result = FORMAT_DXT3;
		break;
	case D3DFMT_DXT4:
		result = FORMAT_DXT4;
		break;
	case D3DFMT_DXT5:
		result = FORMAT_DXT5;
		break;
	case D3DFMT_A1R5G5B5:
		result = FORMAT_A1R5G5B5;
		break;
	case D3DFMT_A4R4G4B4:
		result = FORMAT_A4R4G4B4;
		break;
	case D3DFMT_A8R8G8B8:
		result = FORMAT_A8R8G8B8;
		break;
	case D3DFMT_A8:
		result = FORMAT_A8;
		break;
	}
	return result;
}

// FUNCTION: FLATOUT 0x00509930
// name: inferred - without Direct3D object
DeviceTexture::DeviceTexture(const char *name, int flags)
{
	Clear();
	m_loadFlags = flags;
	m_name = name;
}

// FUNCTION: FLATOUT 0x005099a0
// name: inferred - frees the Direct3D object and leaves the list
DeviceTexture::~DeviceTexture()
{
	Free();
	g_deviceTextures.RemoveItem(this);
}

// FUNCTION: FLATOUT 0x00509a60
// name: inferred - start values
void DeviceTexture::Clear()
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
	m_size = 0;
	m_texture = NULL;
	m_deviceFormat = D3DFMT_UNKNOWN;
}

// FUNCTION: FLATOUT 0x00509a90
// name: inferred - a flat texture with its levels
HRESULT DeviceTexture::Create(int format, unsigned int width, unsigned int height, int numLevels, DWORD usage, D3DPOOL pool)
{
	m_width = width;
	m_height = height;
	m_numLevels = numLevels;
	m_usage = usage;
	m_pool = pool;
	m_format = format;
	m_deviceFormat = g_deviceFormats[format];
	m_unk8 = TEXTURE_2D;
	if (pool == D3DPOOL_DEFAULT)
		g_direct3DDevice->EvictManagedResources();
	HRESULT result = g_direct3DDevice->CreateTexture(width, height, numLevels, usage, m_deviceFormat, pool, (IDirect3DTexture9 **)&m_texture, NULL);
	if (SUCCEEDED(result))
	{
		m_numLevels = m_texture->GetLevelCount();
		int size = 0;
		int pixelSize;
		switch (m_format)
		{
		case FORMAT_X8R8G8B8:
		case FORMAT_A8R8G8B8:
			pixelSize = 4;
			break;
		case FORMAT_DXT1:
			pixelSize = 8;
			break;
		case FORMAT_DXT2:
		case FORMAT_DXT3:
		case FORMAT_DXT4:
		case FORMAT_DXT5:
			pixelSize = 16;
			break;
		case FORMAT_A8:
			pixelSize = 1;
			break;
		default:
			pixelSize = 2;
			break;
		}
		for (unsigned int i = 0; i < m_numLevels; i++)
		{
			int levelSize;
			switch (pixelSize)
			{
			case 1:
			case 2:
			case 4:
				levelSize = ((pixelSize * width + 3) & ~3) * height;
				break;
			case 8:
			case 16:
				levelSize = max(1, width / 4) * max(1, height / 4) * pixelSize;
				break;
			}
			size += levelSize;
			if (width > 1)
				width >>= 1;
			if (height > 1)
				height >>= 1;
		}
		g_textureMemory += size;
		m_size = size;
	}
	m_flags = TEXTURE_LOADED;
	return result;
}

// FUNCTION: FLATOUT 0x00509c20
// name: inferred - six faces with all their levels
HRESULT DeviceTexture::CreateCube(int format, unsigned int edge, int numLevels, DWORD usage, D3DPOOL pool)
{
	m_width = edge;
	m_height = edge;
	m_numLevels = numLevels;
	m_usage = usage;
	m_pool = pool;
	m_format = format;
	m_deviceFormat = g_deviceFormats[format];
	m_unk8 = TEXTURE_CUBE;
	HRESULT result = g_direct3DDevice->CreateCubeTexture(edge, numLevels, usage, m_deviceFormat, pool, (IDirect3DCubeTexture9 **)&m_texture, NULL);
	if (SUCCEEDED(result))
	{
		m_numLevels = m_texture->GetLevelCount();
		int size = 0;
		unsigned int width = edge;
		unsigned int height = edge;
		int pixelSize;
		switch (m_format)
		{
		case FORMAT_X8R8G8B8:
		case FORMAT_A8R8G8B8:
			pixelSize = 4;
			break;
		case FORMAT_DXT1:
			pixelSize = 8;
			break;
		case FORMAT_DXT2:
		case FORMAT_DXT3:
		case FORMAT_DXT4:
		case FORMAT_DXT5:
			pixelSize = 16;
			break;
		case FORMAT_A8:
			pixelSize = 1;
			break;
		default:
			pixelSize = 2;
			break;
		}
		for (unsigned int i = 0; i < m_numLevels; i++)
		{
			int levelSize;
			switch (pixelSize)
			{
			case 1:
			case 2:
			case 4:
				levelSize = ((pixelSize * width + 3) & ~3) * height;
				break;
			case 8:
			case 16:
				levelSize = max(1, width / 4) * max(1, height / 4) * pixelSize;
				break;
			}
			levelSize *= 6;
			size += levelSize;
			if (width > 1)
				width >>= 1;
			if (height > 1)
				height >>= 1;
		}
		g_textureMemory += size;
		m_size = size;
	}
	m_flags = TEXTURE_LOADED;
	return result;
}

// FUNCTION: FLATOUT 0x00509da0
// name: inferred - a surface with the first depth format that the adapter has
HRESULT DeviceTexture::CreateDepthSurface(int format, unsigned int width, unsigned int height)
{
	m_width = width;
	m_height = height;
	m_numLevels = 1;
	m_usage = 0;
	m_pool = D3DPOOL_DEFAULT;
	m_format = format;
	m_deviceFormat = D3DFMT_UNKNOWN;
	m_unk8 = TEXTURE_SURFACE;
	g_direct3DDevice->EvictManagedResources();
	int bytes;
	if (format == FORMAT_X8R8G8B8 || format == FORMAT_A8R8G8B8)
		bytes = 4;
	else
		bytes = 2;
	D3DFORMAT display = g_presentParameters.BackBufferFormat;
	if (bytes == 2)
	{
		if (SUCCEEDED(g_direct3D->CheckDeviceFormat(g_adapter, D3DDEVTYPE_HAL, display, D3DUSAGE_DEPTHSTENCIL, D3DRTYPE_SURFACE, D3DFMT_D16)))
			m_deviceFormat = D3DFMT_D16;
		else if (SUCCEEDED(g_direct3D->CheckDeviceFormat(g_adapter, D3DDEVTYPE_HAL, display, D3DUSAGE_DEPTHSTENCIL, D3DRTYPE_SURFACE, D3DFMT_D15S1)))
			m_deviceFormat = D3DFMT_D15S1;
	}
	if (m_deviceFormat == D3DFMT_UNKNOWN)
	{
		if (SUCCEEDED(g_direct3D->CheckDeviceFormat(g_adapter, D3DDEVTYPE_HAL, display, D3DUSAGE_DEPTHSTENCIL, D3DRTYPE_SURFACE, D3DFMT_D32)))
			m_deviceFormat = D3DFMT_D32;
		else if (SUCCEEDED(g_direct3D->CheckDeviceFormat(g_adapter, D3DDEVTYPE_HAL, display, D3DUSAGE_DEPTHSTENCIL, D3DRTYPE_SURFACE, D3DFMT_D24X8)))
			m_deviceFormat = D3DFMT_D24X8;
		else if (SUCCEEDED(g_direct3D->CheckDeviceFormat(g_adapter, D3DDEVTYPE_HAL, display, D3DUSAGE_DEPTHSTENCIL, D3DRTYPE_SURFACE, D3DFMT_D24S8)))
			m_deviceFormat = D3DFMT_D24S8;
		else if (SUCCEEDED(g_direct3D->CheckDeviceFormat(g_adapter, D3DDEVTYPE_HAL, display, D3DUSAGE_DEPTHSTENCIL, D3DRTYPE_SURFACE, D3DFMT_D24X4S4)))
			m_deviceFormat = D3DFMT_D24X4S4;
	}
	HRESULT result = g_direct3DDevice->CreateDepthStencilSurface(width, height, m_deviceFormat, D3DMULTISAMPLE_NONE, 0, FALSE,
		(IDirect3DSurface9 **)&m_texture, NULL);
	if (SUCCEEDED(result))
		m_size = 0;
	m_flags = TEXTURE_LOADED;
	return result;
}

// FUNCTION: FLATOUT 0x00509f10
// name: inferred - D3DXLoadSurfaceFromMemory for one level
bool DeviceTexture::Load(int face, int level, const RECT *rect, const void *pixels, int format, int pitch, const RECT *sourceRect)
{
	if (!m_texture)
		return false;
	IDirect3DSurface9 *surface = NULL;
	int release = 1;
	switch (m_unk8)
	{
	case TEXTURE_SURFACE:
		surface = (IDirect3DSurface9 *)m_texture;
		release = 0;
		break;
	case TEXTURE_2D:
		if (FAILED(((IDirect3DTexture9 *)m_texture)->GetSurfaceLevel(level, &surface)))
			return false;
		break;
	case TEXTURE_CUBE:
		if (FAILED(((IDirect3DCubeTexture9 *)m_texture)->GetCubeMapSurface((D3DCUBEMAP_FACES)face, level, &surface)))
			return false;
		break;
	default:
		return false;
	}
	bool result = true;
	if (FAILED(D3DXLoadSurfaceFromMemory(surface, NULL, rect, pixels, g_deviceFormats[format], pitch, NULL, sourceRect, D3DX_FILTER_BOX, 0)))
		result = false;
	else
		m_flags = TEXTURE_LOADED | TEXTURE_FILLED;
	if (release)
		surface->Release();
	return result;
}

// FUNCTION: FLATOUT 0x00509fe0
// name: inferred - all faces and levels from a DDS file, behind its header. The levels that are larger than the texture are left out.
// Without compression the second half takes "& 3" where the first has "& ~3", so the exe gets a wrong pitch there
bool DeviceTexture::LoadLevels(const DDSURFACEDESC2 &desc, File *file)
{
	bool loaded = true;
	int format = FindFileFormat(desc.ddpfPixelFormat);
	unsigned int height = desc.dwHeight;
	unsigned int width = desc.dwWidth;
	unsigned int pixelSize;
	switch (format)
	{
	case FORMAT_X8R8G8B8:
	case FORMAT_A8R8G8B8:
		pixelSize = 4;
		break;
	case FORMAT_DXT1:
		pixelSize = 8;
		break;
	case FORMAT_DXT2:
	case FORMAT_DXT3:
	case FORMAT_DXT4:
	case FORMAT_DXT5:
		pixelSize = 16;
		break;
	default:
		pixelSize = 2;
		break;
	}
	unsigned int numLevels = desc.dwMipMapCount;
	int pitch;
	int size;
	BOOL sameFormat = format == m_format;
	void *pixels = NULL;
	int offset = 0;
	if (numLevels > 1 && width > m_width && height > m_height)
	{
		unsigned int skipX = 0;
		for (unsigned int x = m_width * 2; width >= x; x *= 2)
			skipX++;
		unsigned int skipY = 0;
		for (unsigned int y = m_height * 2; height >= y; y *= 2)
			skipY++;
		unsigned int skip = min(min(skipX, skipY), numLevels - 1);
		for (unsigned int i = 0; i < skip; i++)
		{
			switch (pixelSize)
			{
			case 2:
			case 4:
				pitch = (pixelSize * width + 3) & ~3;
				size = pitch * height;
				break;
			case 8:
			case 16:
				pitch = max(1, width / 4) * pixelSize;
				size = max(1, width / 4) * max(1, height / 4) * pixelSize;
				break;
			}
			offset += size;
			if (width > 1)
				width >>= 1;
			if (height > 1)
				height >>= 1;
		}
	}

	unsigned int firstWidth = width;
	unsigned int firstHeight = height;
	unsigned int numFaces = 1;
	if (m_unk8 == TEXTURE_CUBE)
		numFaces = 6;
	for (unsigned int face = 0; face < numFaces; face++)
	{
		width = firstWidth;
		height = firstHeight;
		for (unsigned int level = 0; level < m_numLevels; level++)
		{
			if (offset)
				file->Skip(offset);
			offset = 0;
			RECT rect;
			rect.left = rect.top = 0;
			rect.bottom = height;
			rect.right = width;
			switch (pixelSize)
			{
			case 2:
			case 4:
				pitch = (pixelSize * width + 3) & 3;
				size = pitch * height;
				break;
			case 8:
			case 16:
				pitch = max(1, width / 4) * pixelSize;
				size = max(1, width / 4) * max(1, height / 4) * pixelSize;
				break;
			}
			if (sameFormat)
			{
				HRESULT result = E_FAIL;
				D3DSURFACE_DESC levelDesc;
				switch (m_unk8)
				{
				case TEXTURE_2D:
					result = ((IDirect3DTexture9 *)m_texture)->GetLevelDesc(level, &levelDesc);
					break;
				case TEXTURE_CUBE:
					result = ((IDirect3DCubeTexture9 *)m_texture)->GetLevelDesc(level, &levelDesc);
					break;
				}
				if (SUCCEEDED(result) && width == levelDesc.Width && height == levelDesc.Height)
				{
					result = E_FAIL;
					D3DLOCKED_RECT locked;
					switch (m_unk8)
					{
					case TEXTURE_2D:
						result = ((IDirect3DTexture9 *)m_texture)->LockRect(level, &locked, NULL, 0);
						break;
					case TEXTURE_CUBE:
						result = ((IDirect3DCubeTexture9 *)m_texture)->LockRect((D3DCUBEMAP_FACES)face, level, &locked, NULL, 0);
						break;
					}
					if (SUCCEEDED(result))
					{
						unsigned int numRows = height;
						if (pixelSize >= 8)
							numRows = max(1, numRows / 4);
						unsigned char *row = (unsigned char *)locked.pBits;
						for (unsigned int i = 0; i < numRows; i++)
						{
							file->Read(row, pitch);
							row += locked.Pitch;
						}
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
					else
						sameFormat = FALSE;
				}
				else
					sameFormat = FALSE;
			}
			if (!sameFormat)
			{
				if (!pixels)
					pixels = malloc(size);
				file->Read(pixels, size);
				HRESULT result = E_FAIL;
				IDirect3DSurface9 *surface = NULL;
				switch (m_unk8)
				{
				case TEXTURE_2D:
					result = ((IDirect3DTexture9 *)m_texture)->GetSurfaceLevel(level, &surface);
					break;
				case TEXTURE_CUBE:
					result = ((IDirect3DCubeTexture9 *)m_texture)->GetCubeMapSurface((D3DCUBEMAP_FACES)face, level, &surface);
					break;
				}
				if (FAILED(result))
				{
					loaded = false;
					break;
				}
				if (FAILED(D3DXLoadSurfaceFromMemory(surface, NULL, NULL, pixels, g_deviceFormats[format], pitch, NULL, &rect, D3DX_FILTER_TRIANGLE | D3DX_FILTER_DITHER, 0)))
					loaded = false;
				surface->Release();
			}
			if (width > 1)
				width >>= 1;
			if (height > 1)
				height >>= 1;
		}
	}
	if (pixels)
		free(pixels);
	if (loaded)
		m_flags = TEXTURE_LOADED | TEXTURE_FILLED;
	return loaded;
}

// FUNCTION: FLATOUT 0x0050a5c0
// name: inferred - the same as 0x509fe0 for a DDS file in memory. The levels that are larger than the texture are left out.
// Without compression the second half takes "& 3" where the first has "& ~3", so the exe gets a wrong pitch there
bool DeviceTexture::LoadLevels(const DDSURFACEDESC2 &desc, const unsigned char *data)
{
	bool loaded = true;
	int format = FindFileFormat(desc.ddpfPixelFormat);
	unsigned int height = desc.dwHeight;
	unsigned int width = desc.dwWidth;
	unsigned int pixelSize;
	switch (format)
	{
	case FORMAT_X8R8G8B8:
	case FORMAT_A8R8G8B8:
		pixelSize = 4;
		break;
	case FORMAT_DXT1:
		pixelSize = 8;
		break;
	case FORMAT_DXT2:
	case FORMAT_DXT3:
	case FORMAT_DXT4:
	case FORMAT_DXT5:
		pixelSize = 16;
		break;
	default:
		pixelSize = 2;
		break;
	}
	unsigned int numLevels = desc.dwMipMapCount;
	int pitch;
	int size;
	BOOL sameFormat = format == m_format;
	int offset = 0;
	if (numLevels > 1 && width > m_width && height > m_height)
	{
		unsigned int skipX = 0;
		for (unsigned int x = m_width * 2; width >= x; x *= 2)
			skipX++;
		unsigned int skipY = 0;
		for (unsigned int y = m_height * 2; height >= y; y *= 2)
			skipY++;
		unsigned int skip = min(min(skipX, skipY), numLevels - 1);
		for (unsigned int i = 0; i < skip; i++)
		{
			switch (pixelSize)
			{
			case 2:
			case 4:
				pitch = (pixelSize * width + 3) & ~3;
				size = pitch * height;
				break;
			case 8:
			case 16:
				pitch = max(1, width / 4) * pixelSize;
				size = max(1, width / 4) * max(1, height / 4) * pixelSize;
				break;
			}
			offset += size;
			if (width > 1)
				width >>= 1;
			if (height > 1)
				height >>= 1;
		}
	}

	unsigned int firstWidth = width;
	unsigned int firstHeight = height;
	unsigned int numFaces = 1;
	if (m_unk8 == TEXTURE_CUBE)
		numFaces = 6;
	for (unsigned int face = 0; face < numFaces; face++)
	{
		width = firstWidth;
		height = firstHeight;
		for (unsigned int level = 0; level < m_numLevels; level++)
		{
			if (offset)
				data += offset;
			offset = 0;
			RECT rect;
			rect.left = rect.top = 0;
			rect.bottom = height;
			rect.right = width;
			switch (pixelSize)
			{
			case 2:
			case 4:
				pitch = (pixelSize * width + 3) & 3;
				size = pitch * height;
				break;
			case 8:
			case 16:
				pitch = max(1, width / 4) * pixelSize;
				size = max(1, width / 4) * max(1, height / 4) * pixelSize;
				break;
			}
			if (sameFormat)
			{
				HRESULT result = E_FAIL;
				D3DSURFACE_DESC levelDesc;
				switch (m_unk8)
				{
				case TEXTURE_2D:
					result = ((IDirect3DTexture9 *)m_texture)->GetLevelDesc(level, &levelDesc);
					break;
				case TEXTURE_CUBE:
					result = ((IDirect3DCubeTexture9 *)m_texture)->GetLevelDesc(level, &levelDesc);
					break;
				}
				if (SUCCEEDED(result) && width == levelDesc.Width && height == levelDesc.Height)
				{
					result = E_FAIL;
					D3DLOCKED_RECT locked;
					switch (m_unk8)
					{
					case TEXTURE_2D:
						result = ((IDirect3DTexture9 *)m_texture)->LockRect(level, &locked, NULL, 0);
						break;
					case TEXTURE_CUBE:
						result = ((IDirect3DCubeTexture9 *)m_texture)->LockRect((D3DCUBEMAP_FACES)face, level, &locked, NULL, 0);
						break;
					}
					if (SUCCEEDED(result))
					{
						unsigned int numRows = height;
						if (pixelSize >= 8)
							numRows = max(1, numRows / 4);
						unsigned char *row = (unsigned char *)locked.pBits;
						for (unsigned int i = 0; i < numRows; i++)
						{
							memcpy(row, data, pitch);
							data += pitch;
							row += locked.Pitch;
						}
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
					else
						sameFormat = FALSE;
				}
				else
					sameFormat = FALSE;
			}
			if (!sameFormat)
			{
				const unsigned char *pixels = data;
				data += size;
				HRESULT result = E_FAIL;
				IDirect3DSurface9 *surface = NULL;
				switch (m_unk8)
				{
				case TEXTURE_2D:
					result = ((IDirect3DTexture9 *)m_texture)->GetSurfaceLevel(level, &surface);
					break;
				case TEXTURE_CUBE:
					result = ((IDirect3DCubeTexture9 *)m_texture)->GetCubeMapSurface((D3DCUBEMAP_FACES)face, level, &surface);
					break;
				}
				if (FAILED(result))
				{
					loaded = false;
					break;
				}
				if (FAILED(D3DXLoadSurfaceFromMemory(surface, NULL, NULL, pixels, g_deviceFormats[format], pitch, NULL, &rect, D3DX_FILTER_TRIANGLE | D3DX_FILTER_DITHER, 0)))
					loaded = false;
				surface->Release();
			}
			if (width > 1)
				width >>= 1;
			if (height > 1)
				height >>= 1;
		}
	}
	if (loaded)
		m_flags = TEXTURE_LOADED | TEXTURE_FILLED;
	return loaded;
}

// FUNCTION: FLATOUT 0x0050ab60
// name: inferred - LockRect of the Direct3D object
bool DeviceTexture::Lock(int face, int level, LockedTexture *locked, const RECT *rect, int flags)
{
	D3DLOCKED_RECT lockedRect;
	switch (m_unk8)
	{
	case TEXTURE_SURFACE:
		((IDirect3DSurface9 *)m_texture)->LockRect(&lockedRect, rect, flags);
		break;
	case TEXTURE_2D:
		((IDirect3DTexture9 *)m_texture)->LockRect(level, &lockedRect, rect, flags);
		break;
	case TEXTURE_CUBE:
		((IDirect3DCubeTexture9 *)m_texture)->LockRect((D3DCUBEMAP_FACES)face, level, &lockedRect, rect, flags);
		break;
	}
	locked->m_pitch = lockedRect.Pitch;
	locked->m_bits = (unsigned char *)lockedRect.pBits;
	return true;
}

// FUNCTION: FLATOUT 0x0050abf0
// name: inferred - UnlockRect of the Direct3D object
void DeviceTexture::Unlock(int face, int level)
{
	switch (m_unk8)
	{
	case TEXTURE_SURFACE:
		((IDirect3DSurface9 *)m_texture)->UnlockRect();
		break;
	case TEXTURE_2D:
		((IDirect3DTexture9 *)m_texture)->UnlockRect(level);
		break;
	case TEXTURE_CUBE:
		((IDirect3DCubeTexture9 *)m_texture)->UnlockRect((D3DCUBEMAP_FACES)face, level);
		break;
	}
}

// FUNCTION: FLATOUT 0x0050ac30
// name: inferred - IDirect3DDevice9::UpdateTexture
void DeviceTexture::Update(Texture *source)
{
	g_direct3DDevice->UpdateTexture(((DeviceTexture *)source)->m_texture, m_texture);
}

// FUNCTION: FLATOUT 0x0050ac50
// name: inferred - asks for each format what the adapter can do with it
void RenderDevice::CheckTextureFormats()
{
	memset(g_formatUses, 0, sizeof(g_formatUses));
	g_deviceFormats[FORMAT_SCREEN] = g_presentParameters.BackBufferFormat;
	g_screenFormat = FindFormat(g_presentParameters.BackBufferFormat);
	for (unsigned int i = FORMAT_SCREEN; i < NUM_FORMATS; i++)
	{
		if (SUCCEEDED(g_direct3D->CheckDeviceFormat(m_adapter, D3DDEVTYPE_HAL, g_presentParameters.BackBufferFormat, 0, D3DRTYPE_TEXTURE, g_deviceFormats[i])))
			g_formatUses[i] |= FORMAT_IS_TEXTURE;
		if (SUCCEEDED(g_direct3D->CheckDeviceFormat(m_adapter, D3DDEVTYPE_HAL, g_presentParameters.BackBufferFormat, 0, D3DRTYPE_VOLUMETEXTURE, g_deviceFormats[i])))
			g_formatUses[i] |= FORMAT_IS_VOLUME;
		if (SUCCEEDED(g_direct3D->CheckDeviceFormat(m_adapter, D3DDEVTYPE_HAL, g_presentParameters.BackBufferFormat, 0, D3DRTYPE_CUBETEXTURE, g_deviceFormats[i])))
			g_formatUses[i] |= FORMAT_IS_CUBE;
		if (SUCCEEDED(g_direct3D->CheckDeviceFormat(m_adapter, D3DDEVTYPE_HAL, g_presentParameters.BackBufferFormat, D3DUSAGE_RENDERTARGET, D3DRTYPE_SURFACE, g_deviceFormats[i])))
			g_formatUses[i] |= FORMAT_IS_TARGET;
		if (SUCCEEDED(g_direct3D->CheckDeviceFormat(m_adapter, D3DDEVTYPE_HAL, g_presentParameters.BackBufferFormat, D3DUSAGE_RENDERTARGET, D3DRTYPE_TEXTURE, g_deviceFormats[i])))
			g_formatUses[i] |= FORMAT_IS_TARGET_TEXTURE;
		if (SUCCEEDED(g_direct3D->CheckDeviceFormat(m_adapter, D3DDEVTYPE_HAL, g_presentParameters.BackBufferFormat, D3DUSAGE_RENDERTARGET, D3DRTYPE_CUBETEXTURE, g_deviceFormats[i])))
			g_formatUses[i] |= FORMAT_IS_TARGET_CUBE;
	}
}

// FUNCTION: FLATOUT 0x0050adc0
// name: inferred - releases the Direct3D objects of all textures and empties the list
void ReleaseTextures()
{
	if (g_deviceTextures.m_count)
	{
		for (ListNode<DeviceTexture *> *node = g_deviceTextures.m_next; node != &g_deviceTextures; node = node->m_next)
		{
			node->m_item->Free();
		}
		g_deviceTextures.Clear();
	}
}

// FUNCTION: FLATOUT 0x0050ae70
// name: inferred - before IDirect3DDevice9::Reset, which wants nothing to be left in D3DPOOL_DEFAULT
void FreeLostTextures()
{
	for (ListNode<DeviceTexture *> *node = g_deviceTextures.m_next; node != &g_deviceTextures; node = node->m_next)
	{
		DeviceTexture *texture = node->m_item;
		if (texture->m_pool == D3DPOOL_DEFAULT && texture->m_texture)
		{
			texture->m_flags = (texture->m_flags & ~TEXTURE_FILLED) | TEXTURE_LOST;
			texture->Free();
		}
	}
}

// FUNCTION: FLATOUT 0x0050aee0
// name: inferred - makes what 0x50ae70 has freed, without the pixels. The exe only tests TEXTURE_LOADED: & binds tighter than |
void RestoreTextures()
{
	HRESULT result;
	for (ListNode<DeviceTexture *> *node = g_deviceTextures.m_next; node != &g_deviceTextures; node = node->m_next)
	{
		DeviceTexture *texture = node->m_item;
		if (texture->m_pool == D3DPOOL_DEFAULT && (texture->m_flags & TEXTURE_LOADED | TEXTURE_LOST) == (TEXTURE_LOADED | TEXTURE_LOST))
		{
			switch (texture->m_unk8)
			{
			case TEXTURE_SURFACE:
				result = texture->CreateDepthSurface(texture->m_format, texture->m_width, texture->m_height);
				break;
			case TEXTURE_2D:
				result = texture->Create(texture->m_format, texture->m_width, texture->m_height, texture->m_numLevels, texture->m_usage, D3DPOOL_DEFAULT);
				break;
			}
			if (SUCCEEDED(result))
				texture->m_flags &= ~TEXTURE_LOST;
		}
	}
}

// FUNCTION: FLATOUT 0x0050af60
// name: inferred - slot 0xF0, a new texture from a file
Texture *RenderDevice::LoadTexture(const char *name, int flags)
{
	DeviceTexture *texture = new DeviceTexture(name, flags);
	g_deviceTextures.Add(texture);
	int number = 1;
	for (ListNode<DeviceTexture *> *node = g_deviceTextures.m_next; node != &g_deviceTextures; node = node->m_next)
	{
		node->m_item->m_unk18 = number;
		number++;
	}
	return texture;
}

// FUNCTION: FLATOUT 0x0050b060
// name: inferred - slot 0xF4, the pixels from the .dds file beside the name, or else from the .tga file itself. The copy protection holds the
// first four letters of a DDS file
Texture *RenderDevice::ReloadTexture(Texture *texture, const char *name, int flags)
{
	DeviceTexture *deviceTexture = (DeviceTexture *)texture;
	if (!deviceTexture)
	{
		deviceTexture = new DeviceTexture(name, flags);
		g_deviceTextures.Add(deviceTexture);
	}
	Texture *result = NULL;
	char fileName[MAX_PATH];
	int length = strlen(name);
	strcpy(fileName, name);
	fileName[length - 3] = 'd';
	fileName[length - 2] = 'd';
	fileName[length - 1] = 's';
	if (FileExists(fileName, 0))
	{
		File file;
		file.Open(fileName, STREAM_READ | FILE_UNK8);
		DWORD magic;
		file.Read(&magic, sizeof(magic));
		if (magic != (DWORD)Unk50C690(0x69F597B4, 0x69F597B4))
		{
			file.Close();
			return NULL;
		}
		DDSURFACEDESC2 desc;
		file.Read(&desc, sizeof(desc));
		int format = FindFileFormat(desc.ddpfPixelFormat);
		unsigned int width = desc.dwWidth;
		unsigned int height = desc.dwHeight;
		unsigned int numLevels = desc.dwMipMapCount;
		FitTextureSize(&width, &height, (flags & TEXTURE_ONE_LEVEL) || numLevels == 1 ? 0 : 2, flags);
		int type = TEXTURE_2D;
		if (desc.ddsCaps.dwCaps2 & DDSCAPS2_CUBEMAP)
			type = TEXTURE_CUBE;
		format = FindTextureFormat(format, type, 0, flags);
		HRESULT created;
		if (type == TEXTURE_CUBE)
			created = deviceTexture->CreateCube(format, width, (flags & TEXTURE_ONE_LEVEL) || numLevels == 1 ? 1 : 0, 0, D3DPOOL_MANAGED);
		else
			created = deviceTexture->Create(format, width, height, (flags & TEXTURE_ONE_LEVEL) || numLevels == 1 ? 1 : 0, 0, D3DPOOL_MANAGED);
		if (SUCCEEDED(created))
		{
			created = !deviceTexture->LoadLevels(desc, &file);
			if (created == S_OK)
				result = deviceTexture;
		}
	}
	else
	{
		Image *image = new Image(deviceTexture->m_name.c_str());
		result = LoadTextureFromImage(deviceTexture, image, flags);
		delete image;
	}
	int number = 1;
	for (ListNode<DeviceTexture *> *node = g_deviceTextures.m_next; node != &g_deviceTextures; node = node->m_next)
	{
		node->m_item->m_unk18 = number;
		number++;
	}
	return result;
}

// FUNCTION: FLATOUT 0x0050b410
// name: inferred - slot 0xF8, a texture from a DDS file in memory; "mem" is the name of a new one. The copy protection holds the
// first four letters of a DDS file
Texture *RenderDevice::LoadTextureFromMemory(Texture *texture, const void *data, unsigned int size, int flags)
{
	DeviceTexture *deviceTexture = (DeviceTexture *)texture;
	if (!deviceTexture)
	{
		deviceTexture = new DeviceTexture("mem", flags);
		g_deviceTextures.Add(deviceTexture);
	}
	Texture *result = NULL;
	const DWORD *words = (const DWORD *)data;
	DWORD magic = *words++;
	if (magic != (DWORD)Unk50C700(0xA3922F58, 0xA3922F58))
	{
		FatalError("Cannot create texture from memory!!");
		return NULL;
	}
	const DDSURFACEDESC2 *header = (const DDSURFACEDESC2 *)words;
	DDSURFACEDESC2 desc = *header++;
	int format = FindFileFormat(desc.ddpfPixelFormat);
	unsigned int width = desc.dwWidth;
	unsigned int height = desc.dwHeight;
	FitTextureSize(&width, &height, (flags & TEXTURE_ONE_LEVEL) ? 0 : 2, flags);
	int type = TEXTURE_2D;
	if (desc.ddsCaps.dwCaps2 & DDSCAPS2_CUBEMAP)
		type = TEXTURE_CUBE;
	format = FindTextureFormat(format, type, 0, flags);
	HRESULT created;
	if (type == TEXTURE_CUBE)
		created = deviceTexture->CreateCube(format, width, (flags & TEXTURE_ONE_LEVEL) || desc.dwMipMapCount == 1 ? 1 : 0, 0, D3DPOOL_MANAGED);
	else
		created = deviceTexture->Create(format, width, height, (flags & TEXTURE_ONE_LEVEL) || desc.dwMipMapCount == 1 ? 1 : 0, 0, D3DPOOL_MANAGED);
	if (SUCCEEDED(created))
	{
		created = !deviceTexture->LoadLevels(desc, (const unsigned char *)header);
		if (created == S_OK)
			result = deviceTexture;
	}
	int number = 1;
	for (ListNode<DeviceTexture *> *node = g_deviceTextures.m_next; node != &g_deviceTextures; node = node->m_next)
	{
		node->m_item->m_unk18 = number;
		number++;
	}
	return result;
}

// FUNCTION: FLATOUT 0x0050b660
// name: inferred - slot 0xFC, the pixels of a picture in all levels of a texture; "BDX9 bmp" is the name of a new one
Texture *RenderDevice::LoadTextureFromImage(Texture *texture, const Image *image, int flags)
{
	DeviceTexture *deviceTexture = (DeviceTexture *)texture;
	if (!deviceTexture)
	{
		deviceTexture = new DeviceTexture("BDX9 bmp", flags);
		g_deviceTextures.Add(deviceTexture);
	}
	int imageFormat = image->m_format;
	int format = FindTextureFormat(imageFormat, 2, 0, flags);
	unsigned int width = image->m_width;
	unsigned int height = image->m_height;
	FitTextureSize(&width, &height, (flags & TEXTURE_ONE_LEVEL) ? 0 : 2, flags);
	if (SUCCEEDED(deviceTexture->Create(format, width, height, (flags & TEXTURE_ONE_LEVEL) ? 1 : 0, 0, D3DPOOL_MANAGED)))
	{
		RECT rect;
		rect.bottom = image->m_height;
		rect.right = image->m_width;
		rect.left = rect.top = 0;
		bool loaded = true;
		unsigned int numLevels = deviceTexture->m_numLevels;
		const unsigned char *pixels = image->m_pixels;
		unsigned int pitch = image->m_pitch;
		for (unsigned int i = 0; i < numLevels; i++)
		{
			if (!deviceTexture->Load(0, i, NULL, pixels, imageFormat, pitch, &rect))
			{
				loaded = false;
				break;
			}
		}
		if (loaded)
		{
			int number = 1;
			for (ListNode<DeviceTexture *> *node = g_deviceTextures.m_next; node != &g_deviceTextures; node = node->m_next)
			{
				node->m_item->m_unk18 = number;
				number++;
			}
			return deviceTexture;
		}
	}
	g_deviceTextures.Remove(g_deviceTextures.Find(deviceTexture));
	deviceTexture->Release();
	return NULL;
}

// FUNCTION: FLATOUT 0x0050b8b0
// name: inferred - slot 0x100, the last parameter and the fourth are not used
Texture *RenderDevice::CreateCubeTexture(Texture *texture, unsigned int edge, int numLevels, int usage, int format, int pool)
{
	if (format == FORMAT_SCREEN)
		format = g_screenFormat;
	DeviceTexture *deviceTexture = (DeviceTexture *)texture;
	if (!deviceTexture)
	{
		deviceTexture = new DeviceTexture("BDX9 custom", 0);
		g_deviceTextures.Add(deviceTexture);
	}
	if (format)
	{
		unsigned int width = edge;
		unsigned int height = edge;
		FitTextureSize(&width, &height, numLevels ? 0 : 2, 2);
		deviceTexture->CreateCube(format, width, numLevels, 0, D3DPOOL_MANAGED);
	}
	int number = 1;
	for (ListNode<DeviceTexture *> *node = g_deviceTextures.m_next; node != &g_deviceTextures; node = node->m_next)
	{
		node->m_item->m_unk18 = number;
		number++;
	}
	return deviceTexture;
}

// FUNCTION: FLATOUT 0x0050ba20
// name: inferred - numbers all textures from 1, the parameters are not used; returns NULL where its neighbours return a new texture
Texture *RenderDevice::Unk104(int a, int b, int c, int d)
{
	int number = 1;
	for (ListNode<DeviceTexture *> *node = g_deviceTextures.m_next; node != &g_deviceTextures; node = node->m_next)
	{
		node->m_item->m_unk18 = number;
		number++;
	}
	return NULL;
}

// FUNCTION: FLATOUT 0x0050ba50
// name: inferred - slot 0x108, makes a texture without pixels, an old one is used again
Texture *RenderDevice::CreateTexture(Texture *texture, unsigned int width, unsigned int height, int numLevels, int usage, int format, int pool, int flags)
{
	if (format == FORMAT_SCREEN)
		format = g_screenFormat;
	if ((usage & D3DUSAGE_DYNAMIC) && !(g_deviceCaps.Caps2 & D3DCAPS2_DYNAMICTEXTURES))
		usage &= ~D3DUSAGE_DYNAMIC;
	DeviceTexture *deviceTexture = (DeviceTexture *)texture;
	if (!deviceTexture)
	{
		deviceTexture = new DeviceTexture("BDX9 custom", flags);
		g_deviceTextures.Add(deviceTexture);
	}
	int textureFormat = FindTextureFormat(format, 2, usage, flags);
	unsigned int textureWidth = width;
	unsigned int textureHeight = height;
	FitTextureSize(&textureWidth, &textureHeight, (flags & TEXTURE_ONE_LEVEL) ? 0 : 2, flags);
	if (FAILED(deviceTexture->Create(textureFormat, textureWidth, textureHeight, numLevels, usage, (D3DPOOL)pool)))
	{
		g_deviceTextures.Remove(g_deviceTextures.Find(deviceTexture));
		deviceTexture->Release();
		return NULL;
	}
	if (deviceTexture)
		deviceTexture->m_flags |= TEXTURE_CREATED;
	int number = 1;
	for (ListNode<DeviceTexture *> *node = g_deviceTextures.m_next; node != &g_deviceTextures; node = node->m_next)
	{
		node->m_item->m_unk18 = number;
		number++;
	}
	return deviceTexture;
}

// FUNCTION: FLATOUT 0x0050bc60
// name: inferred - slot 0x10C, "BDX9 depth" is the name of the new texture
Texture *RenderDevice::CreateDepthTexture(Texture *texture, unsigned int width, unsigned int height, int format)
{
	DeviceTexture *deviceTexture = (DeviceTexture *)texture;
	if (!deviceTexture)
	{
		deviceTexture = new DeviceTexture("BDX9 depth", 4);
		g_deviceTextures.Add(deviceTexture);
	}
	if (format == FORMAT_SCREEN)
		format = g_screenFormat;
	if (FAILED(deviceTexture->CreateDepthSurface(format, width, height)))
	{
		g_deviceTextures.Remove(g_deviceTextures.Find(deviceTexture));
		deviceTexture->Release();
		return NULL;
	}
	if (deviceTexture)
		deviceTexture->m_flags |= TEXTURE_CREATED;
	int number = 1;
	for (ListNode<DeviceTexture *> *node = g_deviceTextures.m_next; node != &g_deviceTextures; node = node->m_next)
	{
		node->m_item->m_unk18 = number;
		number++;
	}
	return deviceTexture;
}

// FUNCTION: FLATOUT 0x0050bdf0
// name: inferred - CreateTexture with D3DUSAGE_RENDERTARGET
Texture *RenderDevice::CreateTargetTexture(Texture *texture, unsigned int width, unsigned int height, int numLevels, int format)
{
	return CreateTexture(texture, width, height, numLevels, D3DUSAGE_RENDERTARGET, format, D3DPOOL_DEFAULT, 10);
}

// FUNCTION: FLATOUT 0x0050be20
// name: inferred - numbers all textures from 1, the parameters are not used
Texture *RenderDevice::Unk114(int a, int b, int c, int d, int e, int f)
{
	int number = 1;
	for (ListNode<DeviceTexture *> *node = g_deviceTextures.m_next; node != &g_deviceTextures; node = node->m_next)
	{
		node->m_item->m_unk18 = number;
		number++;
	}
	return NULL;
}

// name: inferred - the same test for each format in 0x50be50
#define USE_FORMAT(format) if (g_formatUses[format] & use) return format

// FUNCTION: FLATOUT 0x0050be50
// name: inferred - slot 0x11C, looks for the format or else for the next best one that the device has for this type
int RenderDevice::FindTextureFormat(int format, int type, int usage, int flags)
{
	int bit = type - 1;
	if (usage & D3DUSAGE_RENDERTARGET)
		bit |= 4;
	unsigned char use = 1 << bit;
	bool trueColor = false;
	bool compressed = false;
	if (flags & TEXTURE_TRUE_COLOR)
		trueColor = true;
	if (!(flags & TEXTURE_TRUE_COLOR) && !(flags & TEXTURE_NOT_COMPRESSED))
		compressed = true;
	if (flags & TEXTURE_COMPRESSED)
		compressed = true;
	switch (format)
	{
	case FORMAT_P8:
		if (compressed)
		{
			USE_FORMAT(FORMAT_DXT1);
			USE_FORMAT(FORMAT_DXT3);
			USE_FORMAT(FORMAT_DXT5);
		}
		USE_FORMAT(FORMAT_R5G6B5);
		USE_FORMAT(FORMAT_X1R5G5B5);
		USE_FORMAT(FORMAT_A1R5G5B5);
		USE_FORMAT(FORMAT_A4R4G4B4);
		USE_FORMAT(FORMAT_X8R8G8B8);
		USE_FORMAT(FORMAT_R8G8B8);
		USE_FORMAT(FORMAT_A8R8G8B8);
		break;
	case FORMAT_X1R5G5B5:
		if (compressed)
		{
			USE_FORMAT(FORMAT_DXT1);
			USE_FORMAT(FORMAT_DXT3);
			USE_FORMAT(FORMAT_DXT5);
		}
		USE_FORMAT(FORMAT_X1R5G5B5);
		USE_FORMAT(FORMAT_A1R5G5B5);
		USE_FORMAT(FORMAT_R5G6B5);
		USE_FORMAT(FORMAT_A4R4G4B4);
		USE_FORMAT(FORMAT_X8R8G8B8);
		USE_FORMAT(FORMAT_R8G8B8);
		USE_FORMAT(FORMAT_A8R8G8B8);
		break;
	case FORMAT_R5G6B5:
		if (compressed)
		{
			USE_FORMAT(FORMAT_DXT1);
			USE_FORMAT(FORMAT_DXT3);
			USE_FORMAT(FORMAT_DXT5);
		}
		USE_FORMAT(FORMAT_R5G6B5);
		USE_FORMAT(FORMAT_X1R5G5B5);
		USE_FORMAT(FORMAT_A1R5G5B5);
		USE_FORMAT(FORMAT_A4R4G4B4);
		USE_FORMAT(FORMAT_X8R8G8B8);
		USE_FORMAT(FORMAT_R8G8B8);
		USE_FORMAT(FORMAT_A8R8G8B8);
		break;
	case FORMAT_R8G8B8:
		if (compressed)
		{
			USE_FORMAT(FORMAT_DXT1);
			USE_FORMAT(FORMAT_DXT3);
			USE_FORMAT(FORMAT_DXT5);
		}
		if (trueColor)
		{
			USE_FORMAT(FORMAT_X8R8G8B8);
			USE_FORMAT(FORMAT_R8G8B8);
			USE_FORMAT(FORMAT_A8R8G8B8);
		}
		USE_FORMAT(FORMAT_R5G6B5);
		USE_FORMAT(FORMAT_X1R5G5B5);
		USE_FORMAT(FORMAT_A1R5G5B5);
		USE_FORMAT(FORMAT_A4R4G4B4);
		break;
	case FORMAT_X8R8G8B8:
		if (compressed)
		{
			USE_FORMAT(FORMAT_DXT1);
			USE_FORMAT(FORMAT_DXT3);
			USE_FORMAT(FORMAT_DXT5);
		}
		if (trueColor)
		{
			USE_FORMAT(FORMAT_X8R8G8B8);
			USE_FORMAT(FORMAT_R8G8B8);
			USE_FORMAT(FORMAT_A8R8G8B8);
		}
		USE_FORMAT(FORMAT_R5G6B5);
		USE_FORMAT(FORMAT_X1R5G5B5);
		USE_FORMAT(FORMAT_A1R5G5B5);
		USE_FORMAT(FORMAT_A4R4G4B4);
		break;
	case FORMAT_A1R5G5B5:
		if (compressed)
		{
			USE_FORMAT(FORMAT_DXT1);
			USE_FORMAT(FORMAT_DXT3);
			USE_FORMAT(FORMAT_DXT5);
		}
		USE_FORMAT(FORMAT_A1R5G5B5);
		USE_FORMAT(FORMAT_A4R4G4B4);
		USE_FORMAT(FORMAT_A8R8G8B8);
		USE_FORMAT(FORMAT_X1R5G5B5);
		USE_FORMAT(FORMAT_R5G6B5);
		if (trueColor)
		{
			USE_FORMAT(FORMAT_X8R8G8B8);
			USE_FORMAT(FORMAT_R8G8B8);
		}
		break;
	case FORMAT_A4R4G4B4:
		if (compressed)
		{
			USE_FORMAT(FORMAT_DXT3);
			USE_FORMAT(FORMAT_DXT5);
		}
		USE_FORMAT(FORMAT_A4R4G4B4);
		USE_FORMAT(FORMAT_A8R8G8B8);
		USE_FORMAT(FORMAT_A1R5G5B5);
		USE_FORMAT(FORMAT_X1R5G5B5);
		USE_FORMAT(FORMAT_R5G6B5);
		USE_FORMAT(FORMAT_X8R8G8B8);
		USE_FORMAT(FORMAT_R8G8B8);
		break;
	case FORMAT_A8R8G8B8:
		if (compressed)
		{
			USE_FORMAT(FORMAT_DXT3);
			USE_FORMAT(FORMAT_DXT5);
		}
		if (trueColor)
		{
			USE_FORMAT(FORMAT_A8R8G8B8);
		}
		USE_FORMAT(FORMAT_A4R4G4B4);
		USE_FORMAT(FORMAT_A1R5G5B5);
		if (trueColor)
		{
			USE_FORMAT(FORMAT_X8R8G8B8);
			USE_FORMAT(FORMAT_R8G8B8);
		}
		USE_FORMAT(FORMAT_X1R5G5B5);
		USE_FORMAT(FORMAT_R5G6B5);
		break;
	case FORMAT_DXT1:
		USE_FORMAT(FORMAT_DXT1);
		USE_FORMAT(FORMAT_DXT3);
		USE_FORMAT(FORMAT_DXT5);
		USE_FORMAT(FORMAT_R5G6B5);
		USE_FORMAT(FORMAT_X1R5G5B5);
		USE_FORMAT(FORMAT_A1R5G5B5);
		USE_FORMAT(FORMAT_A4R4G4B4);
		USE_FORMAT(FORMAT_X8R8G8B8);
		USE_FORMAT(FORMAT_R8G8B8);
		USE_FORMAT(FORMAT_A8R8G8B8);
		break;
	case FORMAT_DXT3:
		USE_FORMAT(FORMAT_DXT3);
		USE_FORMAT(FORMAT_DXT5);
		USE_FORMAT(FORMAT_A4R4G4B4);
		USE_FORMAT(FORMAT_A8R8G8B8);
		USE_FORMAT(FORMAT_A1R5G5B5);
		USE_FORMAT(FORMAT_R5G6B5);
		USE_FORMAT(FORMAT_X1R5G5B5);
		USE_FORMAT(FORMAT_X8R8G8B8);
		USE_FORMAT(FORMAT_R8G8B8);
		break;
	case FORMAT_DXT5:
		USE_FORMAT(FORMAT_DXT5);
		USE_FORMAT(FORMAT_DXT3);
		USE_FORMAT(FORMAT_A4R4G4B4);
		USE_FORMAT(FORMAT_A8R8G8B8);
		USE_FORMAT(FORMAT_A1R5G5B5);
		USE_FORMAT(FORMAT_R5G6B5);
		USE_FORMAT(FORMAT_X1R5G5B5);
		USE_FORMAT(FORMAT_X8R8G8B8);
		USE_FORMAT(FORMAT_R8G8B8);
		break;
	case FORMAT_A8:
		USE_FORMAT(FORMAT_A8);
		if (compressed)
		{
			USE_FORMAT(FORMAT_DXT3);
			USE_FORMAT(FORMAT_DXT5);
		}
		if (trueColor)
		{
			USE_FORMAT(FORMAT_A8R8G8B8);
		}
		USE_FORMAT(FORMAT_A4R4G4B4);
		USE_FORMAT(FORMAT_A1R5G5B5);
		break;
	}
	return 0;
}

// FUNCTION: FLATOUT 0x0050c460
// name: inferred - slot 0x118, power of two and square where the device wants it, smaller with a low texture quality
void RenderDevice::FitTextureSize(unsigned int *width, unsigned int *height, int rounding, int flags)
{
	unsigned int newWidth = *width;
	unsigned int newHeight = *height;
	if ((g_deviceCaps.TextureCaps & D3DPTEXTURECAPS_POW2) || (rounding & 2))
	{
		if (rounding & 1)
		{
			newWidth = 1;
			while (*width >= newWidth * 2)
				newWidth *= 2;
			newHeight = 1;
			while (*height >= newHeight * 2)
				newHeight *= 2;
		}
		else
		{
			newWidth = 1;
			while (*width > newWidth)
				newWidth <<= 1;
			newHeight = 1;
			while (*height > newHeight)
				newHeight <<= 1;
		}
	}
	if (g_deviceCaps.TextureCaps & D3DPTEXTURECAPS_SQUAREONLY)
	{
		if (newWidth > newHeight)
			newHeight = newWidth;
		else
			newWidth = newHeight;
	}
	int reduction = flags & 3;
	if (reduction != 2)
	{
		switch (g_textureQuality)
		{
		case 3:
			if (reduction == 1)
			{
				newWidth >>= 1;
				newHeight >>= 1;
			}
			break;
		case 1:
		case 2:
			if (reduction == 1)
			{
				newWidth >>= 1;
				newHeight >>= 1;
			}
			else if (reduction == 0)
			{
				if (newWidth >= 1024)
					newWidth >>= 1;
				if (newHeight >= 1024)
					newHeight >>= 1;
			}
			break;
		case 0:
			if (reduction == 1)
			{
				newWidth >>= 2;
				newHeight >>= 2;
			}
			else if (reduction == 0)
			{
				newWidth >>= 1;
				newHeight >>= 1;
			}
			break;
		}
	}
	if (newWidth > g_maxTextureWidth)
		newWidth = g_maxTextureWidth;
	if (newHeight > g_maxTextureHeight)
		newHeight = g_maxTextureHeight;
	unsigned int maxRatio = g_deviceCaps.MaxTextureAspectRatio;
	if (maxRatio > 0)
	{
		unsigned int longSide = newWidth;
		unsigned int shortSide = newHeight;
		if (newWidth < newHeight)
		{
			longSide = newHeight;
			shortSide = newWidth;
		}
		if (longSide / shortSide > maxRatio)
		{
			if (newWidth > newHeight)
				newWidth = maxRatio * newHeight;
			else
				newHeight = maxRatio * newWidth;
		}
	}
	*width = newWidth;
	*height = newHeight;
}

// FUNCTION: FLATOUT 0x0050c5e0
// name: inferred - index in g_deviceFormats for the pixel format in the head of a DDS file, 0 when there is none
int FindFileFormat(const DDPIXELFORMAT &format)
{
	int result = 0;
	if (format.dwFlags & DDPF_FOURCC)
	{
		switch (format.dwFourCC)
		{
		case D3DFMT_DXT1:
			result = FORMAT_DXT1;
			break;
		case D3DFMT_DXT2:
			result = FORMAT_DXT2;
			break;
		case D3DFMT_DXT3:
			result = FORMAT_DXT3;
			break;
		case D3DFMT_DXT4:
			result = FORMAT_DXT4;
			break;
		case D3DFMT_DXT5:
			result = FORMAT_DXT5;
			break;
		}
	}
	else
	{
		switch (format.dwRGBBitCount)
		{
		case 16:
			if (format.dwFlags & DDPF_ALPHAPIXELS)
				result = format.dwRGBAlphaBitMask == 0xF000 ? FORMAT_A4R4G4B4 : FORMAT_A1R5G5B5;
			else
				result = format.dwRBitMask == 0xF800 ? FORMAT_R5G6B5 : FORMAT_X1R5G5B5;
			break;
		case 24:
			result = FORMAT_R8G8B8;
			break;
		case 32:
			result = format.dwFlags & DDPF_ALPHAPIXELS ? FORMAT_A8R8G8B8 : FORMAT_X8R8G8B8;
			break;
		}
	}
	return result;
}

// FUNCTION: FLATOUT 0x0050c690
// name: inferred - calls the function that the copy protection registered, otherwise the plain one
int Unk50C690(int a, int b)
{
	if (g_unk68D6A8.m_object.IsRegistered())
	{
		ProtectedFunction function = g_unk68D6A8.m_object.m_function;
		__int64 context = g_unk68D6A8.m_object.m_context;
		Arguments50C690 arguments(&a, &b);
		return function(context, (__int64)&arguments);
	}
	return Unk50C820(a, b);
}

// FUNCTION: FLATOUT 0x0050c700
// name: inferred - calls the function that the copy protection registered, otherwise the plain one
int Unk50C700(int a, int b)
{
	if (g_unk691650.m_object.IsRegistered())
	{
		ProtectedFunction function = g_unk691650.m_object.m_function;
		__int64 context = g_unk691650.m_object.m_context;
		Arguments50C700 arguments(&a, &b);
		return function(context, (__int64)&arguments);
	}
	return Unk50C9A0(a, b);
}

static const unsigned int g_unk695ECC[4] = { 0x4618453A, 0x619DCB7A, 0xE89FB6BA, 0x446B44BA };	// 0x00695ecc
static const unsigned int g_unk695EDC[4] = { 0x5E1055BA, 0x613983FA, 0xF4BBFC3A, 0x18EB4E3A };	// 0x00695edc
// FUNCTION: FLATOUT 0x0050c910
// name: inferred - packs both arguments for the protection; the original reads ebp with inline assembly, see PackArguments
Arguments50C700::Arguments50C700(int *a, int *b)
{
	PackArguments(m_unk0, g_unk695ECC, g_unk695EDC, 0x188450C1, 0x58AC4886, 0x1424408D, a, b);
}
