// Picture that fills the screen, cut into the textures that the device can hold.
// File name: inferred (0x4f1b00..0x4f283c are neighbours and share this class).
#ifndef FULL_SCREEN_IMAGE_H
#define FULL_SCREEN_IMAGE_H

#include "Color.h"
#include "Material.h"

// name: inferred - 0x4f1b00 makes one for every texture of the picture, 0xC0 bytes
// INSTANCE: FLATOUT 0x004f2060 ??_EImageTile@@QAEPAXI@Z
// INSTANCE: FLATOUT 0x004f2120 ??1ImageTile@@QAE@XZ
struct ImageTile
{
	Material m_material;	// +0x00
	float m_top;			// +0xA0
	float m_left;			// +0xA4
	float m_bottom;			// +0xA8
	float m_right;			// +0xAC
	float m_sourceLeft;		// +0xB0
	float m_sourceTop;		// +0xB4
	float m_sourceRight;	// +0xB8
	float m_sourceBottom;	// +0xBC
};

// name: inferred - resource of the type BITMAP_LARGE and picture of the loading screen, 8 bytes allocated in 0x4c0490
class FullScreenImage
{
public:
	FullScreenImage(const char *fileName, int unk);	// 0x004f1b00, unk not 0 adds 0x20 to the flags of the textures
	FullScreenImage() : m_numTiles(0), m_tiles(NULL) {}
	~FullScreenImage();
	void Load(const void *file);	// 0x004f2160, name: inferred - makes the tiles from a picture file in memory
	void Draw(float brightness);
	void Draw(Color color);	// 0x004f2840

	int m_numTiles;			// +0x00
	ImageTile *m_tiles;		// +0x04
};

#endif
