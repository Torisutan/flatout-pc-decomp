// Bitmap fonts.
// File name: inferred (see Font.h).
#include "Font.h"

// FUNCTION: FLATOUT 0x004f0790
// name: inferred - frees the tables and the material with its texture
Font::~Font()
{
	if (m_glyphIndices)
		delete[] m_glyphIndices;
	if (m_glyphs)
		delete[] m_glyphs;
	delete m_material;
}
