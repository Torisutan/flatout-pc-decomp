// Picture in main memory: TGA files, conversion between the pixel formats, change of the size.
// File name: inferred (0x4f70f0..0x4f88c0 are neighbours and share this class).
#include <string.h>
#include "Image.h"
#include "File.h"

// name: inferred - the numbers of the TGA format for the kind of the picture
enum
{
	TGA_PALETTE = 1,
	TGA_TRUE_COLOR = 2,
	TGA_PALETTE_PACKED = 9,
	TGA_TRUE_COLOR_PACKED = 10
};

// name: inferred - the head of a TGA file, 18 bytes read in 0x4f7ad0
struct TgaHeader
{
	unsigned char m_idLength;			// +0x00
	unsigned char m_hasPalette;			// +0x01
	unsigned char m_type;				// +0x02
	unsigned char m_paletteStart[2];	// +0x03
	unsigned char m_paletteLength[2];	// +0x05
	unsigned char m_paletteBits;		// +0x07
	unsigned char m_left[2];			// +0x08
	unsigned char m_top[2];				// +0x0A
	unsigned char m_width[2];			// +0x0C
	unsigned char m_height[2];			// +0x0E
	unsigned char m_bitsPerPixel;		// +0x10
	unsigned char m_flags;				// +0x11, 0x20: the first line is the one at the top
};

// name: inferred - a pixel with 32 bits, blue first, 0x4f8450 copies it as a whole and reads the four parts from memory
union PixelBytes
{
	unsigned int m_value;
	unsigned char m_bytes[4];
};

// name: inferred - number of two bytes, the lower one first
#define TGA_WORD(bytes) (((bytes)[1] << 8) | (bytes)[0])

// FUNCTION: FLATOUT 0x004f70f0
// name: inferred - bytes of a pixel, compressed formats count as 1
int GetPixelSize(int format)
{
	switch (format)
	{
	case FORMAT_P8:
	case FORMAT_A8:
		return 1;
	case FORMAT_X1R5G5B5:
	case FORMAT_R5G6B5:
	case FORMAT_V8U8:
	case FORMAT_L6V5U5:
	case FORMAT_A1R5G5B5:
	case FORMAT_A4R4G4B4:
		return 2;
	case FORMAT_R8G8B8:
		return 3;
	case FORMAT_X8R8G8B8:
	case FORMAT_X8L8V8U8:
	case FORMAT_Q8W8V8U8:
	case FORMAT_A8R8G8B8:
		return 4;
	}
	return 1;
}

// FUNCTION: FLATOUT 0x004f7150
// name: inferred - constructor for an empty picture of this size
Image::Image(int width, int height, int format)
{
	m_unk20 = 0;
	m_bytesPerPixel = GetPixelSize(format);
	if (m_bytesPerPixel && width && height)
	{
		int pitch = m_bytesPerPixel * width;
		m_pixels = (unsigned char *)malloc(height * pitch);
		m_palette = NULL;
		m_width = width;
		m_height = height;
		m_pitch = pitch;
		m_format = format;
		m_bitsPerPixel = m_bytesPerPixel * 8;
	}
}

// FUNCTION: FLATOUT 0x004f71c0
// name: inferred - goes through 32 bits, every format it does not know becomes FORMAT_X8R8G8B8
void Image::Convert(int format)
{
	if (format == m_format)
		return;
	unsigned int *pixels = GetTrueColor();
	free(m_pixels);
	free(m_palette);
	m_palette = NULL;
	m_pixels = NULL;
	if (format == FORMAT_X1R5G5B5)
	{
		m_format = FORMAT_X1R5G5B5;
		m_bytesPerPixel = 2;
		m_bitsPerPixel = 16;
		int count = m_width * m_height;
		m_pixels = (unsigned char *)malloc(count * 2);
		unsigned short *target = (unsigned short *)m_pixels;
		const unsigned int *source = pixels;
		for (int i = 0; i < count; i++)
		{
			unsigned int color = *source++;
			*target++ = (unsigned short)(((color >> 9) & 0x7C00) | ((color >> 6) & 0x3E0) | ((color >> 3) & 0x1F));
		}
		free(pixels);
	}
	else if (format == FORMAT_R5G6B5)
	{
		m_format = FORMAT_R5G6B5;
		m_bytesPerPixel = 2;
		m_bitsPerPixel = 16;
		int count = m_width * m_height;
		m_pixels = (unsigned char *)malloc(count * 2);
		unsigned short *target = (unsigned short *)m_pixels;
		const unsigned int *source = pixels;
		for (int i = 0; i < count; i++)
		{
			unsigned int color = *source++;
			*target++ = (unsigned short)(((color >> 8) & 0xF800) | ((color >> 5) & 0x7E0) | ((color >> 3) & 0x1F));
		}
		free(pixels);
	}
	else if (format == FORMAT_R8G8B8)
	{
		m_format = FORMAT_R8G8B8;
		m_bytesPerPixel = 3;
		m_bitsPerPixel = 24;
		int count = m_width * m_height;
		m_pixels = (unsigned char *)malloc(count * 3);
		unsigned char *target = m_pixels;
		const unsigned char *source = (const unsigned char *)pixels;
		for (int i = 0; i < count; i++)
		{
			*target++ = *source++;
			*target++ = *source++;
			*target++ = *source++;
			source++;
		}
		free(pixels);
	}
	else if (format == FORMAT_A1R5G5B5)
	{
		m_format = FORMAT_A1R5G5B5;
		m_bytesPerPixel = 2;
		m_bitsPerPixel = 16;
		int count = m_width * m_height;
		m_pixels = (unsigned char *)malloc(count * 2);
		unsigned short *target = (unsigned short *)m_pixels;
		const unsigned int *source = pixels;
		for (int i = 0; i < count; i++)
		{
			unsigned int color = *source++;
			*target++ = (unsigned short)(((color >> 9) & 0x7C00) | ((color >> 6) & 0x3E0) | ((color >> 3) & 0x1F) | ((color >> 16) & 0x8000));
		}
		free(pixels);
	}
	else if (format == FORMAT_A4R4G4B4)
	{
		m_format = FORMAT_A4R4G4B4;
		m_bytesPerPixel = 2;
		m_bitsPerPixel = 16;
		int count = m_width * m_height;
		m_pixels = (unsigned char *)malloc(count * 2);
		unsigned short *target = (unsigned short *)m_pixels;
		const unsigned int *source = pixels;
		for (int i = 0; i < count; i++)
		{
			unsigned int color = *source++;
			*target++ = (unsigned short)(((color >> 16) & 0xF000) | ((color >> 12) & 0xF00) | ((color >> 8) & 0xF0) | ((color >> 4) & 0xF));
		}
		free(pixels);
	}
	else if (format == FORMAT_A8R8G8B8)
	{
		m_format = FORMAT_A8R8G8B8;
		m_bitsPerPixel = 32;
		m_bytesPerPixel = 4;
		m_pixels = (unsigned char *)pixels;
	}
	else if (format == FORMAT_ALPHA_BITS)
	{
		m_format = FORMAT_ALPHA_BITS;
		m_bytesPerPixel = 1;
		m_bitsPerPixel = 1;
		int pitch = (m_width + 7) >> 3;
		int size = m_height * pitch;
		m_pixels = (unsigned char *)malloc(size);
		memset(m_pixels, 0, size);
		const unsigned int *source = pixels;
		unsigned char *line = m_pixels;
		for (int y = 0; y < m_height; y++)
		{
			for (int x = 0; x < m_width; x++)
			{
				unsigned int color = *source++;
				if (color & 0x80000000)
					line[x >> 3] |= 1 << (x & 7);
			}
			line += pitch;
		}
		free(pixels);
	}
	else if (format == FORMAT_A8)
	{
		m_format = FORMAT_A8;
		m_bytesPerPixel = 1;
		m_bitsPerPixel = 8;
		int count = m_width * m_height;
		m_pixels = (unsigned char *)malloc(count);
		unsigned char *target = m_pixels;
		for (int i = 0; i < count; i++)
			target[i] = (unsigned char)(pixels[i] >> 24);
		free(pixels);
	}
	else if (format == FORMAT_P8)
	{
		m_format = FORMAT_P8;
		m_bytesPerPixel = 1;
		m_bitsPerPixel = 8;
		int count = m_width * m_height;
		m_pixels = (unsigned char *)malloc(count);
		unsigned char *target = m_pixels;
		const unsigned int *source = pixels;
		for (int i = 0; i < count; i++)
		{
			unsigned int color = *source++;
			*target++ = (unsigned char)(color >> 8);
		}
		m_palette = (unsigned char *)malloc(PALETTE_SIZE);
		for (int j = 0; j < 256; j++)
		{
			m_palette[j * 3] = (unsigned char)j;
			m_palette[j * 3 + 1] = (unsigned char)j;
			m_palette[j * 3 + 2] = (unsigned char)j;
		}
		free(pixels);
	}
	else
	{
		m_format = FORMAT_X8R8G8B8;
		m_bitsPerPixel = 32;
		m_bytesPerPixel = 4;
		m_pixels = (unsigned char *)pixels;
	}
	m_pitch = (m_bitsPerPixel * m_width + 7) >> 3;
}

// FUNCTION: FLATOUT 0x004f7620
// name: inferred - copy of the pixels with 32 bits, the caller frees it
unsigned int *Image::GetTrueColor() const
{
	int height = m_height;
	int width = m_width;
	int x, y;
	unsigned int *pixels = (unsigned int *)malloc(width * height * 4);
	unsigned int *target = pixels;
	switch (m_format)
	{
	case FORMAT_P8:
		{
			const unsigned char *line = m_pixels;
			for (y = 0; y < height; y++)
			{
				for (x = 0; x < width; x++)
				{
					int index = line[x] * 3;
					*target++ = PackColor(0xFF, m_palette[index + 2], m_palette[index + 1], m_palette[index]);
				}
				line += m_pitch;
			}
		}
		break;
	case FORMAT_X1R5G5B5:
		{
			const unsigned char *line = m_pixels;
			for (y = 0; y < height; y++)
			{
				for (x = 0; x < width; x++)
				{
					unsigned short color = ((const unsigned short *)line)[x];
					unsigned int blue = (color & 0x1F) << 3;
					blue |= blue >> 5;
					unsigned int green = (color & 0x3E0) << 6;
					green |= (green >> 5) & 0xFF00;
					unsigned int red = (color & 0x7C00) << 9;
					red |= (red >> 5) & 0xFF0000;
					*target++ = 0xFF000000 | red | green | blue;
				}
				line += m_pitch;
			}
		}
		break;
	case FORMAT_R5G6B5:
		{
			const unsigned char *line = m_pixels;
			for (y = 0; y < height; y++)
			{
				for (x = 0; x < width; x++)
				{
					unsigned short color = ((const unsigned short *)line)[x];
					unsigned int blue = (color & 0x1F) << 3;
					blue |= blue >> 5;
					unsigned int green = (color & 0x7E0) << 5;
					green |= (green >> 6) & 0xFF00;
					unsigned int red = (color & 0xF800) << 8;
					red |= (red >> 5) & 0xFF0000;
					*target++ = 0xFF000000 | red | green | blue;
				}
				line += m_pitch;
			}
		}
		break;
	case FORMAT_R8G8B8:
		{
			const unsigned char *line = m_pixels;
			for (y = 0; y < height; y++)
			{
				const unsigned char *source = line;
				for (x = 0; x < width; x++)
				{
					*target++ = PackColor(0xFF, source[2], source[1], source[0]);
					source += 3;
				}
				line += m_pitch;
			}
		}
		break;
	case FORMAT_X8R8G8B8:
		{
			const unsigned char *line = m_pixels;
			for (y = 0; y < height; y++)
			{
				for (x = 0; x < width; x++)
					*target++ = ((const unsigned int *)line)[x] | 0xFF000000;
				line += m_pitch;
			}
		}
		break;
	case FORMAT_A1R5G5B5:
		{
			const unsigned char *line = m_pixels;
			for (y = 0; y < height; y++)
			{
				for (x = 0; x < width; x++)
				{
					unsigned short color = ((const unsigned short *)line)[x];
					unsigned int blue = (color & 0x1F) << 3;
					blue |= blue >> 5;
					unsigned int green = (color & 0x3E0) << 6;
					green |= (green >> 5) & 0xFF00;
					unsigned int red = (color & 0x7C00) << 9;
					red |= (red >> 5) & 0xFF0000;
					unsigned int alpha = color & 0x8000;
					if (alpha)
						alpha = 0xFF000000;
					*target++ = alpha | red | green | blue;
				}
				line += m_pitch;
			}
		}
		break;
	case FORMAT_A4R4G4B4:
		{
			const unsigned char *line = m_pixels;
			for (y = 0; y < height; y++)
			{
				for (x = 0; x < width; x++)
				{
					unsigned short color = ((const unsigned short *)line)[x];
					unsigned int blue = (color & 0xF) << 4;
					unsigned int green = (color & 0xF0) << 8;
					unsigned int red = (color & 0xF00) << 12;
					unsigned int alpha = (color & 0xF000) << 16;
					blue |= blue >> 4;
					green |= (green >> 4) & 0xFF00;
					red |= (red >> 4) & 0xFF0000;
					alpha |= (alpha >> 4) & 0xFF000000;
					*target++ = alpha | red | green | blue;
				}
				line += m_pitch;
			}
		}
		break;
	case FORMAT_A8R8G8B8:
		{
			const unsigned char *line = m_pixels;
			for (y = 0; y < height; y++)
			{
				for (x = 0; x < width; x++)
					*target++ = ((const unsigned int *)line)[x];
				line += m_pitch;
			}
		}
		break;
	}
	return pixels;
}

// FUNCTION: FLATOUT 0x004f7ad0
// name: inferred - see the head of 18 bytes and the kinds 1, 2, 9 and 10, which are those of a TGA file
BOOL Image::LoadTga(const char *fileName)
{
	File file(fileName, STREAM_READ | FILE_UNK8);
	TgaHeader header;
	file.Read(&header, sizeof(header));
	file.m_stream->Seek(header.m_idLength, 0);

	int paletteLength = TGA_WORD(header.m_paletteLength);
	switch (header.m_bitsPerPixel)
	{
	case 32:
		m_format = FORMAT_A8R8G8B8;
		break;
	case 24:
		m_format = FORMAT_R8G8B8;
		break;
	case 16:
		m_format = FORMAT_X1R5G5B5;
		break;
	default:
		m_format = FORMAT_P8;
		break;
	}

	if (header.m_type == TGA_PALETTE || header.m_type == TGA_PALETTE_PACKED)
	{
		m_palette = (unsigned char *)malloc(PALETTE_SIZE);
		unsigned char *entry = m_palette + TGA_WORD(header.m_paletteStart) * 3;
		unsigned char color[4];
		switch (header.m_paletteBits)
		{
		case 32:
			{
				for (int i = 0; i < paletteLength; i++)
				{
					file.Read(color, 4);
					entry[0] = color[0];
					entry[1] = color[1];
					entry[2] = color[2];
					entry += 3;
				}
			}
			break;
		case 24:
			{
				for (int i = 0; i < paletteLength; i++)
				{
					file.Read(color, 3);
					entry[0] = color[0];
					entry[1] = color[1];
					entry[2] = color[2];
					entry += 3;
				}
			}
			break;
		case 16:
			{
				for (int i = 0; i < paletteLength; i++)
				{
					file.Read(color, 2);
					unsigned int value = TGA_WORD(color);
					entry[0] = (unsigned char)(value << 3);
					entry[1] = (unsigned char)((value >> 2) & 0xF8);
					entry[2] = (unsigned char)((value >> 7) & 0xF8);
					entry += 3;
				}
			}
			break;
		}
	}

	m_width = TGA_WORD(header.m_width);
	m_height = TGA_WORD(header.m_height);
	m_bitsPerPixel = header.m_bitsPerPixel;
	m_bytesPerPixel = (m_bitsPerPixel + 7) >> 3;
	m_pitch = m_width * m_bytesPerPixel;
	m_pixels = (unsigned char *)malloc(m_width * m_height * m_bytesPerPixel);
	bool fromTop = ((header.m_flags >> 5) & 1) != 0;

	if (header.m_type != TGA_PALETTE && header.m_type != TGA_TRUE_COLOR)
	{
		if (header.m_type == TGA_PALETTE_PACKED)
		{
			int numPixels = m_width * m_height;
			int numRead = 0;
			int column = 0;
			unsigned char *line;
			int step;
			if (fromTop)
			{
				step = m_pitch;
				line = m_pixels;
			}
			else
			{
				step = -m_pitch;
				line = m_pixels + (m_height - 1) * m_pitch;
			}
			while (numRead < numPixels)
			{
				unsigned char control;
				file.Read(&control, 1);
				if (control & 0x80)
				{
					int count = (control & 0x7F) + 1;
					numRead += count;
					unsigned char index;
					file.Read(&index, 1);
					for (int i = 0; i < count; i++)
					{
						line[column++] = index;
						if (column >= m_pitch)
						{
							column = 0;
							line += step;
						}
					}
				}
				else
				{
					int count = (control & 0x7F) + 1;
					numRead += count;
					for (int i = 0; i < count; i++)
					{
						unsigned char index;
						file.Read(&index, 1);
						line[column++] = index;
						if (column >= m_pitch)
						{
							column = 0;
							line += step;
						}
					}
				}
			}
		}
		else if (header.m_type == TGA_TRUE_COLOR_PACKED)
		{
			int numPixels = m_width * m_height;
			int numRead = 0;
			int column = 0;
			unsigned char *line;
			int step;
			if (fromTop)
			{
				step = m_pitch;
				line = m_pixels;
			}
			else
			{
				step = -m_pitch;
				line = m_pixels + (m_height - 1) * m_pitch;
			}
			while (numRead < numPixels)
			{
				unsigned char control;
				file.Read(&control, 1);
				if (control & 0x80)
				{
					int count = (control & 0x7F) + 1;
					numRead += count;
					unsigned char color[4];
					file.Read(color, m_bytesPerPixel);
					for (int i = 0; i < count; i++)
					{
						for (int j = 0; j < m_bytesPerPixel; j++)
						{
							line[column++] = color[j];
							if (column >= m_pitch)
							{
								column = 0;
								line += step;
							}
						}
					}
				}
				else
				{
					int count = (control & 0x7F) + 1;
					numRead += count;
					int size = m_bytesPerPixel * count;
					for (int i = 0; i < size; i++)
					{
						unsigned char part;
						file.Read(&part, 1);
						line[column++] = part;
						if (column >= m_pitch)
						{
							column = 0;
							line += step;
						}
					}
				}
			}
		}
		else
		{
			file.Close();
			return FALSE;
		}
	}
	else
	{
		if (fromTop)
			file.Read(m_pixels, m_bytesPerPixel * m_height * m_width);
		else
		{
			unsigned char *line = m_pixels + (m_height - 1) * m_pitch;
			for (int y = 0; y < m_height; y++)
			{
				file.Read(line, m_pitch);
				line -= m_pitch;
			}
		}
	}
	file.Close();
	return TRUE;
}

// FUNCTION: FLATOUT 0x004f8030
// name: inferred - as 0x4f7ad0 with the file in memory
BOOL Image::ReadTga(const unsigned char *data)
{
	TgaHeader header = *(const TgaHeader *)data;
	data += sizeof(TgaHeader) + header.m_idLength;

	int paletteLength = TGA_WORD(header.m_paletteLength);
	switch (header.m_bitsPerPixel)
	{
	case 32:
		m_format = FORMAT_A8R8G8B8;
		break;
	case 24:
		m_format = FORMAT_R8G8B8;
		break;
	case 16:
		m_format = FORMAT_X1R5G5B5;
		break;
	default:
		m_format = FORMAT_P8;
		break;
	}

	if (header.m_type == TGA_PALETTE || header.m_type == TGA_PALETTE_PACKED)
	{
		m_palette = (unsigned char *)malloc(PALETTE_SIZE);
		unsigned char *entry = m_palette + TGA_WORD(header.m_paletteStart) * 3;
		unsigned char color[4];
		switch (header.m_paletteBits)
		{
		case 32:
			{
				for (int i = 0; i < paletteLength; i++)
				{
					memcpy(color, data, 4);
					data += 4;
					entry[0] = color[0];
					entry[1] = color[1];
					entry[2] = color[2];
					entry += 3;
				}
			}
			break;
		case 24:
			{
				for (int i = 0; i < paletteLength; i++)
				{
					memcpy(color, data, 3);
					data += 3;
					entry[0] = color[0];
					entry[1] = color[1];
					entry[2] = color[2];
					entry += 3;
				}
			}
			break;
		case 16:
			{
				for (int i = 0; i < paletteLength; i++)
				{
					memcpy(color, data, 2);
					data += 2;
					unsigned int value = TGA_WORD(color);
					entry[0] = (unsigned char)(value << 3);
					entry[1] = (unsigned char)((value >> 2) & 0xF8);
					entry[2] = (unsigned char)((value >> 7) & 0xF8);
					entry += 3;
				}
			}
			break;
		}
	}

	m_width = TGA_WORD(header.m_width);
	m_height = TGA_WORD(header.m_height);
	m_bitsPerPixel = header.m_bitsPerPixel;
	m_bytesPerPixel = (m_bitsPerPixel + 7) >> 3;
	m_pitch = m_width * m_bytesPerPixel;
	m_pixels = (unsigned char *)malloc(m_width * m_height * m_bytesPerPixel);
	bool fromTop = ((header.m_flags >> 5) & 1) != 0;

	if (header.m_type != TGA_PALETTE && header.m_type != TGA_TRUE_COLOR)
	{
		if (header.m_type == TGA_PALETTE_PACKED)
		{
			int numPixels = m_width * m_height;
			int numRead = 0;
			int column = 0;
			unsigned char *line;
			int step;
			if (fromTop)
			{
				step = m_pitch;
				line = m_pixels;
			}
			else
			{
				step = -m_pitch;
				line = m_pixels + (m_height - 1) * m_pitch;
			}
			while (numRead < numPixels)
			{
				unsigned char control = *data++;
				if (control & 0x80)
				{
					int count = (control & 0x7F) + 1;
					numRead += count;
					unsigned char index = *data++;
					for (int i = 0; i < count; i++)
					{
						line[column++] = index;
						if (column >= m_pitch)
						{
							column = 0;
							line += step;
						}
					}
				}
				else
				{
					int count = (control & 0x7F) + 1;
					numRead += count;
					for (int i = 0; i < count; i++)
					{
						line[column++] = *data++;
						if (column >= m_pitch)
						{
							column = 0;
							line += step;
						}
					}
				}
			}
		}
		else if (header.m_type == TGA_TRUE_COLOR_PACKED)
		{
			int numPixels = m_width * m_height;
			int numRead = 0;
			int column = 0;
			unsigned char *line;
			int step;
			if (fromTop)
			{
				step = m_pitch;
				line = m_pixels;
			}
			else
			{
				step = -m_pitch;
				line = m_pixels + (m_height - 1) * m_pitch;
			}
			while (numRead < numPixels)
			{
				unsigned char control = *data++;
				if (control & 0x80)
				{
					int count = (control & 0x7F) + 1;
					numRead += count;
					unsigned char color[4];
					memcpy(color, data, m_bytesPerPixel);
					data += m_bytesPerPixel;
					for (int i = 0; i < count; i++)
					{
						for (int j = 0; j < m_bytesPerPixel; j++)
						{
							line[column++] = color[j];
							if (column >= m_pitch)
							{
								column = 0;
								line += step;
							}
						}
					}
				}
				else
				{
					int count = (control & 0x7F) + 1;
					numRead += count;
					int size = m_bytesPerPixel * count;
					for (int i = 0; i < size; i++)
					{
						line[column++] = *data++;
						if (column >= m_pitch)
						{
							column = 0;
							line += step;
						}
					}
				}
			}
		}
		else
			return FALSE;
	}
	else
	{
		if (fromTop)
			memcpy(m_pixels, data, m_bytesPerPixel * m_height * m_width);
		else
		{
			unsigned char *line = m_pixels + (m_height - 1) * m_pitch;
			for (int y = 0; y < m_height; y++)
			{
				memcpy(line, data, m_pitch);
				data += m_pitch;
				line -= m_pitch;
			}
		}
	}
	return TRUE;
}

// FUNCTION: FLATOUT 0x004f8450
// name: inferred - every new pixel is the weighted average of four old ones, format -1 keeps the format
void Image::Resize(unsigned int width, unsigned int height, int format)
{
	if (width == m_width && height == m_height)
		return;
	int oldFormat = m_format;
	unsigned int *pixels;
	if (m_bytesPerPixel != 4)
	{
		pixels = GetTrueColor();
		free(m_pixels);
		free(m_palette);
	}
	else
		pixels = (unsigned int *)m_pixels;
	m_format = FORMAT_A8R8G8B8;
	m_pixels = (unsigned char *)malloc(width * height * 4);
	m_palette = NULL;
	unsigned int *target = (unsigned int *)m_pixels;
	for (unsigned int y = 0; y < height; y++)
	{
		unsigned int sourceY = (y << 16) / (height - 1) * (m_height - 1);
		unsigned int row = sourceY >> 16;
		const PixelBytes *line = (const PixelBytes *)pixels + row * m_width;
		const PixelBytes *nextLine;
		if (row >= (unsigned int)(m_height - 1))
			nextLine = line;
		else
			nextLine = line + m_width;
		float down = (sourceY & 0xFFFF) * (1.0f / 65536.0f);
		float up = 1.0f - down;
		for (unsigned int x = 0; x < width; x++)
		{
			unsigned int sourceX = (x << 16) / (width - 1) * (m_width - 1);
			unsigned int column = sourceX >> 16;
			unsigned int next = 1;
			if (column >= (unsigned int)(m_width - 1))
				next = 0;
			PixelBytes color0 = line[column];
			PixelBytes color1 = line[column + next];
			PixelBytes color2 = nextLine[column];
			PixelBytes color3 = nextLine[column + next];
			float right = (sourceX & 0xFFFF) * (1.0f / 65536.0f);
			float left = 1.0f - right;
			float weight0 = up * left;
			float weight1 = right * up;
			float weight2 = left * down;
			float weight3 = right * down;
			int blue = (unsigned int)(color0.m_bytes[0] * weight0 + color1.m_bytes[0] * weight1 + color2.m_bytes[0] * weight2 + color3.m_bytes[0] * weight3 + 0.5f);
			int green = (unsigned int)(color0.m_bytes[1] * weight0 + color1.m_bytes[1] * weight1 + color2.m_bytes[1] * weight2 + color3.m_bytes[1] * weight3 + 0.5f);
			int red = (unsigned int)(color0.m_bytes[2] * weight0 + color1.m_bytes[2] * weight1 + color2.m_bytes[2] * weight2 + color3.m_bytes[2] * weight3 + 0.5f);
			int alpha = (unsigned int)(color0.m_bytes[3] * weight0 + color1.m_bytes[3] * weight1 + color2.m_bytes[3] * weight2 + color3.m_bytes[3] * weight3 + 0.5f);
			blue = ClampColor(blue);
			green = ClampColor(green);
			red = ClampColor(red);
			alpha = ClampColor(alpha);
			*target++ = PackColor(alpha, red, green, blue);
		}
	}
	free(pixels);
	m_height = height;
	m_width = width;
	m_pitch = m_width * 4;
	m_bitsPerPixel = 32;
	m_bytesPerPixel = 4;
	if (format == -1)
		Convert(oldFormat);
	else
		Convert(format);
}

// FUNCTION: FLATOUT 0x004f8830
// name: inferred - copies a rectangle, only between pictures of the same format
void Image::CopyFrom(int x, int y, const Image &source, int sourceX, int sourceY, int width, int height)
{
	if (m_format != source.m_format)
		return;
	const unsigned char *from = source.m_pixels + source.m_bytesPerPixel * sourceX + source.m_pitch * sourceY;
	int sourcePitch = source.m_pitch;
	unsigned char *to = m_pixels + m_pitch * y + m_bytesPerPixel * x;
	int pitch = m_pitch;
	int size = m_bytesPerPixel * width;
	for (int i = 0; i < height; i++)
	{
		memcpy(to, from, size);
		to += pitch;
		from += sourcePitch;
	}
}
