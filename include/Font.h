// Bitmap fonts.
// File name: inferred (functions 0x4f0590..0x4f1260 work on the objects that the script function "GetFont" returns).
#ifndef FONT_H
#define FONT_H

#include "Color.h"
#include "GameString.h"
#include "Material.h"

// name: inferred - place of one character in the texture
struct Glyph
{
	float m_left;		// +0x00, place in the texture, 0x4facd0 copies it to the quad
	float m_top;		// +0x04
	float m_right;		// +0x08
	float m_bottom;		// +0x0C
	short m_unk10;		// +0x10, the next character is m_unk10 + m_unk14 further
	short m_unk12;		// +0x12, width on the screen
	short m_unk14;		// +0x14
	short m_unk16;		// +0x16
};

enum
{
	MAX_FONT_COMMANDS = 0x400,
	FONT_DOTS = 0x100	// flag
};

// name: inferred - values of FontCommand::m_type
enum FontCommandType
{
	FONT_CHARACTER = 1,
	FONT_MOVE = 2,		// two positions follow
	FONT_NEW_LINE = 3
};

// name: inferred - 0x4f0d00 fills a list of them
union FontCommand
{
	struct
	{
		short m_glyph;		// +0x00
		short m_type : 4;	// +0x02, 0x4fab60 extends the sign of both
		short m_unk2 : 12;
	};
	float m_position;
};

// name: script - "GetFont" returns this object
class Font
{
public:
	Font(Texture *texture);	// 0x004f06e0
	~Font();				// 0x004f0790
	static Font *Load(const char *dataName, const char *textureName);	// 0x004f0590

	void Draw(float x, float y, unsigned int flags, float maxWidth, const wchar_t *text);	// 0x004f0d00

	void DrawPlain(float x, float y, const wchar_t *text);	// 0x004f1070
	float GetTextWidth(const wchar_t *format, ...);	// 0x004f1210
	void GetTextSize(const wchar_t *text, float *width, float *height, int firstLineOnly);	// 0x004f1260
	void DrawFormatted(float x, float y, const wchar_t *format, ...);	// 0x004f0810
	void Draw(float x, float y, const wchar_t *text);	// 0x004f0850
	void DrawWrapped(float x, float y, float width, const wchar_t *text);	// 0x004f0980
	void Flush(int more);	// 0x004fab60
	void DrawGlyph(const Glyph &glyph);	// 0x004facd0

	// name: inferred - the lowest two bits of the flags, 1: centered. 0x459c80 sets them to 0 and puts them back.
	unsigned int GetAlignment() const { return m_flags & 3; }
	void SetAlignment(unsigned int alignment)
	{
		m_flags &= ~3;
		m_flags |= alignment;
	}

	unsigned short GetGlyphIndex(wchar_t character) const
	{
		if (character <= m_lastCharacter && m_glyphIndices[character])
			return m_glyphIndices[character];
		return 0;
	}
	const Glyph &GetGlyph(wchar_t character) const
	{
		if (character <= m_lastCharacter && m_glyphIndices[character])
			return m_glyphs[m_glyphIndices[character]];
		return m_glyphs[0];
	}

	Material *m_material;		// +0x00
	Color m_color;				// +0x04
	Glyph *m_glyphs;			// +0x08
	float m_lineHeight;			// +0x0C
	int m_unk10;				// +0x10
	int m_unk14;				// +0x14
	float m_lineSpacing;		// +0x18
	unsigned int m_flags;		// +0x1C
	int m_numGlyphs;			// +0x20
	unsigned short m_lastCharacter;	// +0x24
	unsigned short *m_glyphIndices;	// +0x28, one for each character code
	float m_x;					// +0x2C
	float m_y;					// +0x30
	float m_scaleX;				// +0x34
	float m_scaleY;				// +0x38
	int m_depth;				// +0x3C, Draw calls itself for the dots
	unsigned int m_numCharacters;	// +0x40
	unsigned int m_numCommands;	// +0x44
	FontCommand m_commands[MAX_FONT_COMMANDS];	// +0x48
};

extern wchar_t g_formattedText[2048];	// 0x006bddc8

// FUNCTION: FLATOUT 0x004f0870
// name: inferred - returns the first character that is no space and no line end
inline WideString::iterator SkipSpaces(WideString::iterator first, WideString::iterator last)
{
	for (; first != last; ++first)
	{
		WideString character(first, first + 1);
		if (character != L" " && character != L"\n")
			return first;
	}
	return last;
}

// FUNCTION: FLATOUT 0x004e6680
// name: inferred - returns the end of the next word
inline WideString::iterator FindWordEnd(WideString::iterator first, WideString::iterator last)
{
	for (; first != last; ++first)
	{
		WideString character(first, first + 1);
		if (character != L" " && character != L"\n")
			break;
	}
	for (WideString::iterator end = first; end != last; ++end)
	{
		WideString character(end, end + 1);
		if (character == L" " || character == L"\n")
			return end;
	}
	return last;
}

#endif
