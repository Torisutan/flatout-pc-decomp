// Picture that fills the screen, cut into the textures that the device can hold.
// File name: inferred (0x4f1b00..0x4f283c are neighbours and share this class).
#include "FullScreenImage.h"
#include "RenderDevice.h"
#include "Texture.h"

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
