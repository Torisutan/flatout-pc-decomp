// Bitmap fonts.
// File name: inferred (functions 0x4f0590..0x4f1260 work on the objects that the script function "GetFont" returns).
#ifndef FONT_H
#define FONT_H

#include "Material.h"

// name: inferred - place of one character in the texture
struct Glyph
{
	int m_unk0[6];	// +0x00
};

// name: script - "GetFont" returns this object
class Font
{
public:
	~Font();				// 0x004f0790
	static Font *Load(const char *dataName, const char *textureName);	// 0x004f0590

	Material *m_material;		// +0x00
	int m_unk4;					// +0x04
	Glyph *m_glyphs;			// +0x08
	int m_unkC;					// +0x0C
	int m_unk10;				// +0x10
	int m_unk14;				// +0x14
	int m_unk18;				// +0x18
	int m_unk1C;				// +0x1C
	int m_numGlyphs;			// +0x20
	unsigned short m_lastCharacter;	// +0x24
	unsigned short *m_glyphIndices;	// +0x28, one for each character code
	int m_unk2C;				// +0x2C
	int m_unk30;				// +0x30
	float m_unk34;				// +0x34
	float m_unk38;				// +0x38
	int m_unk3C;				// +0x3C
	int m_unk40;				// +0x40
	int m_unk44[0x401];			// +0x44
};

#endif
