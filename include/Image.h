// Picture in main memory: TGA files, conversion between the pixel formats, change of the size.
// File name: inferred (0x4f70f0..0x4f88c0 are neighbours and share this class).
#ifndef IMAGE_H
#define IMAGE_H

#include <stdlib.h>
#include <string.h>
#include "DeviceTexture.h"

enum
{
	FORMAT_ALPHA_BITS = 0x20,	// name: inferred - 0x4f71c0 keeps the highest bit of the alpha of eight pixels in a byte, not a format of the device
	PALETTE_SIZE = 0x300		// 256 colors of three bytes, blue first
};

// name: inferred - the order in which 0x4f7620 and 0x4f8450 put the four parts together
inline unsigned int PackColor(unsigned int alpha, unsigned int red, unsigned int green, unsigned int blue)
{
	return (((((alpha << 8) | red) << 8) | green) << 8) | blue;
}

// name: inferred - expanded four times in 0x4f8450
inline int ClampColor(int value)
{
	if (value < 0)
		return 0;
	if (value > 255)
		return 255;
	return value;
}

// name: inferred - 0x24 bytes allocated in 0x4f1b00
class Image
{
public:
	// name: inferred - expanded in 0x4f2160
	Image()
	{
		m_unk20 = 0;
		m_format = -1;
		m_width = 0;
		m_height = 0;
		m_pitch = 0;
		m_bitsPerPixel = 0;
		m_bytesPerPixel = 0;
		m_pixels = NULL;
		m_palette = NULL;
	}
	// name: inferred - expanded in 0x4f1b00, the file is not read when the memory is missing
	explicit Image(const char *fileName)
	{
		m_unk20 = 0;
		m_bytesPerPixel = 0;
		m_bitsPerPixel = 0;
		m_pitch = 0;
		m_height = 0;
		m_width = 0;
		m_format = -1;
		m_pixels = NULL;
		m_palette = NULL;
		LoadTga(fileName);
	}
	Image(int width, int height, int format);	// 0x004f7150
	~Image()
	{
		free(m_pixels);
		free(m_palette);
	}

	// name: inferred - expanded in 0x4f1b00, 0x4f2160 and 0x4bb7f0, only for the two formats with 32 bits
	void MakeTrueColor(int format)
	{
		if (m_format != format)
		{
			unsigned int *pixels = GetTrueColor();
			free(m_pixels);
			free(m_palette);
			m_palette = NULL;
			m_format = format;
			m_bytesPerPixel = 4;
			m_bitsPerPixel = 32;
			m_pixels = (unsigned char *)pixels;
			m_pitch = (m_width * m_bitsPerPixel + 7) >> 3;
		}
	}

	// name: inferred - expanded in 0x4f1b00 and 0x4f2160
	void Clear()
	{
		if (m_pixels)
		{
			unsigned char *line = m_pixels;
			int size = m_bytesPerPixel * m_width;
			for (int y = 0; y < m_height; y++)
			{
				memset(line, 0, size);
				line += m_pitch;
			}
		}
	}

	void Convert(int format);			// 0x004f71c0
	unsigned int *GetTrueColor() const;	// 0x004f7620
	BOOL LoadTga(const char *fileName);	// 0x004f7ad0
	BOOL ReadTga(const unsigned char *data);			// 0x004f8030
	void Resize(unsigned int width, unsigned int height, int format);	// 0x004f8450
	void CopyFrom(int x, int y, const Image &source, int sourceX, int sourceY, int width, int height);	// 0x004f8830

	int m_width;				// +0x00
	int m_height;				// +0x04
	int m_pitch;				// +0x08, bytes of a line
	int m_bitsPerPixel;			// +0x0C
	int m_bytesPerPixel;		// +0x10
	int m_format;				// +0x14
	unsigned char *m_pixels;	// +0x18
	unsigned char *m_palette;	// +0x1C
	int m_unk20;				// +0x20
};

#endif
