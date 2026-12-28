// Picture that fills the screen, cut into the textures that the device can hold.
// File name: inferred (0x4f1b00..0x4f283c are neighbours and share this class).
#include "FullScreenImage.h"
#include "Image.h"
#include "RenderDevice.h"
#include "Texture.h"

// FUNCTION: FLATOUT 0x004f1b00
// name: inferred - scales the picture to the screen and cuts it into tiles
FullScreenImage::FullScreenImage(const char *fileName, int unk)
{
	RenderDevice *device = g_renderDevice;
	int screenWidth = device->m_width;
	int screenHeight = device->m_height;
	Image *image = new Image(fileName);
	image->MakeTrueColor(FORMAT_X8R8G8B8);
	int newWidth = image->m_width;
	int newHeight = image->m_height;
	if (newWidth > screenWidth)
		newWidth = screenWidth;
	if (newHeight > screenHeight)
		newHeight = screenHeight;
	image->Resize(newWidth, newHeight, -1);
	unsigned int tileWidth = image->m_width;
	unsigned int tileHeight = image->m_height;
	device->FitTextureSize(&tileWidth, &tileHeight, 0, 2);
	int numRows = image->m_height / tileHeight;
	int numColumns = image->m_width / tileWidth;
	numRows += image->m_height % tileHeight != 0;
	numColumns += image->m_width % tileWidth != 0;
	m_numTiles = numRows * numColumns;
	m_tiles = new ImageTile[m_numTiles];
	int flags = 6;
	if (unk)
		flags |= 0x20;
	float scaleX = (float)screenWidth / image->m_width;
	float scaleY = (float)screenHeight / image->m_height;
	int numTiles = 0;
	int y = 0;
	while (y < image->m_height)
	{
		int x = 0;
		unsigned int height = image->m_height - y;
		if (height > tileHeight)
			height = tileHeight;
		while (x < image->m_width)
		{
			unsigned int width = image->m_width - x;
			if (width > tileWidth)
				width = tileWidth;
			unsigned int textureWidth = width;
			unsigned int textureHeight = height;
			device->FitTextureSize(&textureWidth, &textureHeight, 0, 2);
			Image *part = new Image(textureWidth, textureHeight, image->m_format);
			part->Clear();
			part->CopyFrom(0, 0, *image, x, y, width, height);
			m_tiles[numTiles].m_material.m_texture = device->LoadTextureFromImage(NULL, part, flags);
			m_tiles[numTiles].m_material.m_flags = 0xE;
			m_tiles[numTiles].m_top = y * scaleY;
			m_tiles[numTiles].m_left = x * scaleX;
			m_tiles[numTiles].m_bottom = (y + height) * scaleY;
			m_tiles[numTiles].m_right = (x + width) * scaleX;
			float pixelWidth = 1.0f / part->m_width;
			float pixelHeight = 1.0f / part->m_height;
			m_tiles[numTiles].m_sourceLeft = 0.5f * pixelWidth;
			m_tiles[numTiles].m_sourceRight = (width + 0.5f) * pixelWidth;
			m_tiles[numTiles].m_sourceTop = 0.5f * pixelHeight;
			m_tiles[numTiles].m_sourceBottom = (height + 0.5f) * pixelHeight;
			delete part;
			x += width;
			numTiles++;
		}
		y += height;
	}
	delete image;
}

// FUNCTION: FLATOUT 0x004f2160
// name: inferred - the same from a picture file in memory, the old textures are released
void FullScreenImage::Load(const void *file)
{
	RenderDevice *device = g_renderDevice;
	int screenWidth = device->m_width;
	int screenHeight = device->m_height;
	Image *image = new Image;
	image->ReadTga((const unsigned char *)file);
	image->MakeTrueColor(FORMAT_X8R8G8B8);
	for (int i = 0; i < m_numTiles; i++)
		m_tiles[i].m_material.m_texture->Release();
	int newWidth = image->m_width;
	int newHeight = image->m_height;
	if (newWidth > screenWidth)
		newWidth = screenWidth;
	if (newHeight > screenHeight)
		newHeight = screenHeight;
	image->Resize(newWidth, newHeight, -1);
	unsigned int tileWidth = image->m_width;
	unsigned int tileHeight = image->m_height;
	device->FitTextureSize(&tileWidth, &tileHeight, 0, 2);
	int numRows = image->m_height / tileHeight;
	int numColumns = image->m_width / tileWidth;
	numRows += image->m_height % tileHeight != 0;
	numColumns += image->m_width % tileWidth != 0;
	m_numTiles = numRows * numColumns;
	if (!m_tiles)
		m_tiles = new ImageTile[m_numTiles];
	float scaleX = (float)screenWidth / image->m_width;
	float scaleY = (float)screenHeight / image->m_height;
	int numTiles = 0;
	int y = 0;
	while (y < image->m_height)
	{
		int x = 0;
		unsigned int height = image->m_height - y;
		if (height > tileHeight)
			height = tileHeight;
		while (x < image->m_width)
		{
			unsigned int width = image->m_width - x;
			if (width > tileWidth)
				width = tileWidth;
			unsigned int textureWidth = width;
			unsigned int textureHeight = height;
			device->FitTextureSize(&textureWidth, &textureHeight, 0, 2);
			Image *part = new Image(textureWidth, textureHeight, image->m_format);
			part->Clear();
			part->CopyFrom(0, 0, *image, x, y, width, height);
			m_tiles[numTiles].m_material.m_texture = device->LoadTextureFromImage(NULL, part, 0xE);
			m_tiles[numTiles].m_material.m_flags = 0xE;
			m_tiles[numTiles].m_top = y * scaleY;
			m_tiles[numTiles].m_left = x * scaleX;
			m_tiles[numTiles].m_bottom = (y + height) * scaleY;
			m_tiles[numTiles].m_right = (x + width) * scaleX;
			float pixelWidth = 1.0f / part->m_width;
			float pixelHeight = 1.0f / part->m_height;
			m_tiles[numTiles].m_sourceLeft = 0.5f * pixelWidth;
			m_tiles[numTiles].m_sourceRight = (width + 0.5f) * pixelWidth;
			m_tiles[numTiles].m_sourceTop = 0.5f * pixelHeight;
			m_tiles[numTiles].m_sourceBottom = (height + 0.5f) * pixelHeight;
			delete part;
			numTiles++;
			x += width;
		}
		y += height;
	}
	delete image;
}

// FUNCTION: FLATOUT 0x004f26d0
// name: inferred - releases the textures and the array of 0x4f1b00
FullScreenImage::~FullScreenImage()
{
	for (int i = 0; i < m_numTiles; i++)
		m_tiles[i].m_material.m_texture->Release();
	delete[] m_tiles;
}

// FUNCTION: FLATOUT 0x004f2710
// name: inferred - draws every part of the picture as a strip of two triangles
void FullScreenImage::Draw(float brightness)
{
	RenderDevice *device = g_renderDevice;
	SpriteVertex vertices[4];
	unsigned char shade = (unsigned char)(unsigned int)(brightness * 255.0f);
	unsigned int color = (((((shade << 8) | shade) << 8) | shade) << 8) | shade;
	vertices[0].m_color = color;
	vertices[1].m_color = color;
	vertices[2].m_color = color;
	vertices[3].m_color = color;
	vertices[0].m_position.z = 1.0f;
	vertices[1].m_position.z = 1.0f;
	vertices[2].m_position.z = 1.0f;
	vertices[3].m_position.z = 1.0f;
	device->Unk40();
	for (int i = 0; i < m_numTiles; i++)
	{
		ImageTile *tile = &m_tiles[i];
		tile->m_material.m_unk14 = 0;
		device->SetMaterial(&tile->m_material);
		vertices[0].m_position.x = vertices[3].m_position.x = tile->m_left;
		vertices[0].m_position.y = vertices[1].m_position.y = tile->m_top;
		vertices[1].m_position.x = vertices[2].m_position.x = tile->m_right;
		vertices[2].m_position.y = vertices[3].m_position.y = tile->m_bottom;
		vertices[0].m_u = vertices[3].m_u = tile->m_sourceLeft;
		vertices[0].m_v = vertices[1].m_v = tile->m_sourceTop;
		vertices[1].m_u = vertices[2].m_u = tile->m_sourceRight;
		vertices[2].m_v = vertices[3].m_v = tile->m_sourceBottom;
		device->DrawVertices(vertices);
	}
	device->Flush(3);
	device->Unk44();
}

// FUNCTION: FLATOUT 0x004f2840
// name: inferred - the same with a colour, blended when its alpha is less than 255
void FullScreenImage::Draw(Color color)
{
	RenderDevice *device = g_renderDevice;
	SpriteVertex vertices[4];
	vertices[0].m_color = color.m_value;
	vertices[1].m_color = color.m_value;
	vertices[2].m_color = color.m_value;
	vertices[3].m_color = color.m_value;
	vertices[0].m_position.z = 1.0f;
	vertices[1].m_position.z = 1.0f;
	vertices[2].m_position.z = 1.0f;
	vertices[3].m_position.z = 1.0f;
	device->Unk40();
	for (int i = 0; i < m_numTiles; i++)
	{
		ImageTile *tile = &m_tiles[i];
		if ((color.m_value >> 24) < 255)
			tile->m_material.m_unk14 = 1;
		else
			tile->m_material.m_unk14 = 0;
		device->SetMaterial(&tile->m_material);
		vertices[0].m_position.x = vertices[3].m_position.x = tile->m_left;
		vertices[0].m_position.y = vertices[1].m_position.y = tile->m_top;
		vertices[1].m_position.x = vertices[2].m_position.x = tile->m_right;
		vertices[2].m_position.y = vertices[3].m_position.y = tile->m_bottom;
		vertices[0].m_u = vertices[3].m_u = tile->m_sourceLeft;
		vertices[0].m_v = vertices[1].m_v = tile->m_sourceTop;
		vertices[1].m_u = vertices[2].m_u = tile->m_sourceRight;
		vertices[2].m_v = vertices[3].m_v = tile->m_sourceBottom;
		device->DrawVertices(vertices);
	}
	device->Unk44();
}
