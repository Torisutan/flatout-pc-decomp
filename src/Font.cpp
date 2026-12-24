// Bitmap fonts.
// File name: inferred (see Font.h).
#include "Font.h"
#include "File.h"
#include "Memory.h"
#include "RenderDevice.h"
#include "Setup.h"
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>

wchar_t g_formattedText[2048];

// FUNCTION: FLATOUT 0x004f0490
// name: inferred - 256 colors with three bytes from a file, red first
void LoadPalette(const char *fileName, unsigned int *palette)
{
	unsigned char colors[256][3];
	File file(fileName, STREAM_READ | FILE_UNK8);
	file.Read(colors, sizeof(colors));
	file.Close();
	for (int i = 0; i < 256; i++)
	{
		unsigned char *color = (unsigned char *)&palette[i];
		color[2] = colors[i][0];
		color[1] = colors[i][1];
		color[0] = colors[i][2];
		palette[i] |= 0xFF000000;
	}
}

// FUNCTION: FLATOUT 0x004f0590
// name: inferred - reads the table of the characters, the file has to be of version 5
Font *Font::Load(const char *dataName, const char *textureName)
{
	Font *font = NULL;
	Texture *texture = g_renderDevice->ReloadTexture(NULL, textureName, 0x26);
	File file(dataName, STREAM_READ | FILE_UNK8);
	int version;
	file.Read(&version, sizeof(version));
	if (version == 5)
	{
		font = new Font(texture);
		file.Read(&font->m_lineHeight, sizeof(font->m_lineHeight));
		file.Read(&font->m_unk10, sizeof(font->m_unk10));
		file.Read(&font->m_unk14, sizeof(font->m_unk14));
		file.Read(&font->m_lineSpacing, sizeof(font->m_lineSpacing));
		file.Read(&font->m_lastCharacter, sizeof(font->m_lastCharacter));
		font->m_glyphIndices = (unsigned short *)malloc((font->m_lastCharacter + 1) * sizeof(unsigned short));
		file.Read(font->m_glyphIndices, (font->m_lastCharacter + 1) * sizeof(unsigned short));
		int numGlyphs;
		file.Read(&numGlyphs, sizeof(numGlyphs));
		font->m_numGlyphs = numGlyphs;
		font->m_glyphs = (Glyph *)malloc((numGlyphs + 1) * sizeof(Glyph));
		file.Read(font->m_glyphs, font->m_numGlyphs * sizeof(Glyph));
		file.Close();
	}
	return font;
}

// FUNCTION: FLATOUT 0x004f06e0
// name: inferred - constructor, a material for the texture and no characters
Font::Font(Texture *texture)
{
	m_material = new Material;
	m_material->m_texture = texture;
	m_material->m_unk40.Set(0.0f, 0.0f, 0.0f, 0.0f);
	m_material->m_unk50.Set(0.0f, 0.0f, 0.0f, 0.0f);
	m_material->m_unk14 = 1;
	m_material->m_flags |= 0x42;
	m_glyphIndices = NULL;
	m_glyphs = NULL;
	m_numCharacters = 0;
	m_numGlyphs = 0;
	m_lastCharacter = 0;
	m_lineHeight = 0.0f;
	m_unk10 = 0;
	m_unk14 = 0;
	m_lineSpacing = 0.0f;
	m_depth = 0;
	m_numCommands = 0;
	m_x = 0.0f;
	m_y = 0.0f;
	m_scaleX = 1.0f;
	m_scaleY = 1.0f;
	m_flags = 0;
	m_color.m_value = 0xFFFFFFFF;
}

// FUNCTION: FLATOUT 0x004f0790
// name: inferred - frees the tables and the material with its texture
Font::~Font()
{
	if (m_glyphIndices)
		free(m_glyphIndices);
	if (m_glyphs)
		free(m_glyphs);
	if (m_material)
	{
		if (m_material->m_texture)
			m_material->m_texture->Release();
		delete m_material;
	}
}

// FUNCTION: FLATOUT 0x004f0810
// name: inferred - formats the text into a buffer and draws it without a limit
void Font::DrawFormatted(float x, float y, const wchar_t *format, ...)
{
	va_list arguments;
	va_start(arguments, format);
	vswprintf(g_formattedText, format, arguments);
	va_end(arguments);
	Draw(x, y, 0, 0.0f, g_formattedText);
}

// FUNCTION: FLATOUT 0x004f0850
// name: inferred - draws the text without flags and without a limit
void Font::Draw(float x, float y, const wchar_t *text)
{
	Draw(x, y, 0, 0.0f, text);
}

// FUNCTION: FLATOUT 0x004f0980
// name: inferred - goes on with a new line where the next word is over the width
void Font::DrawWrapped(float x, float y, float width, const wchar_t *text)
{
	WideString line;
	WideString rest(text);
	WideString::iterator current = rest.begin();
	WideString::iterator lineStart = rest.begin();
	WideString::iterator lineEnd = rest.begin();
	float lineY = y;
	while (current != rest.end())
	{
		WideString::iterator wordEnd = FindWordEnd(current, rest.end());
		line.append(current, wordEnd);
		float lineWidth = 0.0f;
		float lineHeight = 0.0f;
		GetTextSize(line.c_str(), &lineWidth, &lineHeight, 1);
		if (lineWidth < width)
		{
			current = wordEnd;
			lineEnd = wordEnd;
		}
		else
		{
			WideString part(lineStart, lineEnd);
			Draw(x, lineY, 0, 0.0f, part.c_str());
			lineY += lineHeight;
			line = L"";
			current = SkipSpaces(current, rest.end());
			lineStart = current;
		}
	}
	if (line != L"")
		Draw(x, lineY, 0, 0.0f, line.c_str());
}

// FUNCTION: FLATOUT 0x004f0d00
// name: inferred - fills the list of commands, a text wider than the limit ends with three dots
void Font::Draw(float x, float y, unsigned int flags, float maxWidth, const wchar_t *text)
{
	if (m_depth == 0)
	{
		m_numCommands = 0;
		m_numCharacters = 0;
		m_x = 4286578688.0f;
		m_y = 4286578688.0f;
	}
	m_depth++;
	int newLine = 1;
	flags |= m_flags;
	if (m_numCommands >= MAX_FONT_COMMANDS)
	{
		Flush(1);
		m_numCommands = 0;
		m_numCharacters = 0;
	}
	const Glyph &dot = m_glyphs[m_glyphIndices['.']];
	float dots = (dot.m_unk10 + dot.m_unk14) * m_scaleX * 3.0f;
	if (maxWidth <= 0.0f)
	{
		flags &= ~FONT_DOTS;
	}
	else
	{
		float width = 0.0f;
		float height = 0.0f;
		GetTextSize(text, &width, &height, 1);
		if (maxWidth > width)
			flags &= ~FONT_DOTS;
	}
	if (x != m_x || y != m_y)
	{
		m_commands[m_numCommands].m_type = FONT_MOVE;
		m_commands[++m_numCommands].m_position = x;
		m_commands[++m_numCommands].m_position = y;
		m_numCommands++;
		m_x = x;
		m_y = y;
	}
	while (*text)
	{
		int command = m_numCommands;
		if (m_numCommands >= MAX_FONT_COMMANDS)
			return;
		if (newLine)
		{
			if (flags & 3)
			{
				float width = 0.0f;
				float height = 0.0f;
				GetTextSize(text, &width, &height, 1);
				if ((flags & 3) == 1)
					m_x = x - width * 0.5f;
				if ((flags & 3) == 2)
					m_x = x - width;
				m_commands[command].m_type = FONT_MOVE;
				m_commands[++m_numCommands].m_position = m_x;
				m_commands[++m_numCommands].m_position = m_y;
				m_numCommands++;
			}
			newLine = 0;
		}
		wchar_t character = *text++;
		if (character == '\n')
		{
			m_x = x;
			m_y += m_lineSpacing * m_scaleY;
			newLine = 1;
			m_commands[m_numCommands].m_type = FONT_NEW_LINE;
			m_numCommands++;
		}
		else
		{
			short index = GetGlyphIndex(character);
			const Glyph &glyph = m_glyphs[index];
			float left = glyph.m_unk10 * m_scaleX;
			float right = glyph.m_unk14 * m_scaleX;
			if ((flags & FONT_DOTS) && glyph.m_unk12 * m_scaleX + left + dots + m_x > x + maxWidth)
			{
				unsigned int oldFlags = m_flags;
				m_flags = 0;
				Draw(m_x, m_y, 0, 0.0f, L"...");
				m_flags = oldFlags;
				Flush(0);
				return;
			}
			m_commands[m_numCommands].m_type = FONT_CHARACTER;
			m_commands[m_numCommands].m_glyph = index;
			m_numCommands++;
			m_x += left + right;
			m_numCharacters++;
		}
	}
	Flush(0);
}

// FUNCTION: FLATOUT 0x004f1070
// name: inferred - Draw without alignment and largest width, the credits use it
void Font::DrawPlain(float x, float y, const wchar_t *text)
{
	if (m_depth == 0)
	{
		m_numCommands = 0;
		m_numCharacters = 0;
		m_x = 4286578688.0f;
		m_y = 4286578688.0f;
	}
	m_depth++;
	int newLine = 1;
	if (m_numCommands >= MAX_FONT_COMMANDS)
	{
		Flush(1);
		m_numCommands = 0;
		m_numCharacters = 0;
	}
	if (x != m_x || y != m_y)
	{
		m_commands[m_numCommands].m_type = FONT_MOVE;
		m_commands[++m_numCommands].m_position = x;
		m_commands[++m_numCommands].m_position = y;
		m_numCommands++;
		m_x = x;
		m_y = y;
	}
	while (*text)
	{
		if (m_numCommands >= MAX_FONT_COMMANDS)
			return;
		if (newLine)
			newLine = 0;
		wchar_t character = *text++;
		if (character == '\n')
		{
			m_x = x;
			m_y += m_lineSpacing * m_scaleY;
			newLine = 1;
			m_commands[m_numCommands].m_type = FONT_NEW_LINE;
			m_numCommands++;
		}
		else
		{
			short index = GetGlyphIndex(character);
			const Glyph &glyph = m_glyphs[index];
			float left = glyph.m_unk10 * m_scaleX;
			float right = glyph.m_unk14 * m_scaleX;
			m_commands[m_numCommands].m_type = FONT_CHARACTER;
			m_commands[m_numCommands].m_glyph = index;
			m_numCommands++;
			m_x += left + right;
			m_numCharacters++;
		}
	}
	Flush(0);
}

// FUNCTION: FLATOUT 0x004f1210
// name: inferred - formats the text and returns the width of the widest line
float Font::GetTextWidth(const wchar_t *format, ...)
{
	va_list arguments;
	va_start(arguments, format);
	vswprintf(g_formattedText, format, arguments);
	va_end(arguments);
	float width = 0.0f;
	float height = 0.0f;
	GetTextSize(g_formattedText, &width, &height, 0);
	return width;
}

// FUNCTION: FLATOUT 0x004f1260
// name: inferred - the caller sets width and height to 0, they only get bigger here
void Font::GetTextSize(const wchar_t *text, float *width, float *height, int firstLineOnly)
{
	float lineWidth = 0.0f;
	float textHeight = m_lineHeight * m_scaleY;
	while (*text)
	{
		wchar_t character = *text++;
		if (character == '\n')
		{
			if (firstLineOnly)
				return;
			lineWidth = 0.0f;
			textHeight += m_lineSpacing * m_scaleY;
		}
		const Glyph *glyph;
		if (character <= m_lastCharacter && m_glyphIndices[character])
			glyph = &m_glyphs[m_glyphIndices[character]];
		else
			glyph = m_glyphs;
		lineWidth += glyph->m_unk10 * m_scaleX;
		lineWidth += glyph->m_unk14 * m_scaleX;
		if (lineWidth > *width)
			*width = lineWidth;
		if (textHeight > *height)
			*height = textHeight;
	}
}

// FUNCTION: FLATOUT 0x004fab60
// name: inferred - carries out the list of commands, without the flag only when the outermost Draw is done
void Font::Flush(int more)
{
	if (!more)
	{
		if (!m_depth)
			return;
		if (--m_depth)
			return;
	}
	if (m_numCharacters > 0)
	{
		g_renderDevice->Unk40();
		g_renderDevice->SetMaterial(m_material);
	}
	unsigned int i = 0;
	float lineStart = 0.0f;
	while (i < m_numCommands)
	{
		switch (m_commands[i].m_type)
		{
		case FONT_CHARACTER:
			{
				const Glyph &glyph = m_glyphs[m_commands[i].m_glyph];
				m_x += glyph.m_unk10 * m_scaleX;
				DrawGlyph(glyph);
				m_x += glyph.m_unk14 * m_scaleX;
			}
			i++;
			break;
		case FONT_MOVE:
			lineStart = m_x = m_commands[i + 1].m_position;
			m_y = m_commands[i + 2].m_position;
			i += 3;
			break;
		case FONT_NEW_LINE:
			m_x = lineStart;
			m_y += m_lineSpacing * m_scaleY;
			i++;
			break;
		}
	}
	if (m_numCharacters > 0)
		g_renderDevice->Unk44();
}

// FUNCTION: FLATOUT 0x004facd0
// name: inferred - one character at the current place, half a pixel to the left and up
void Font::DrawGlyph(const Glyph &glyph)
{
	Quad quad;
	quad.m_color = m_color;
	float x = m_x - 0.5f;
	quad.m_left = x;
	float y = m_y - 0.5f;
	quad.m_top = y;
	quad.m_right = glyph.m_unk12 * m_scaleX + x;
	quad.m_bottom = m_lineHeight * m_scaleY + y;
	quad.m_sourceLeft = glyph.m_left;
	quad.m_sourceTop = glyph.m_top;
	quad.m_sourceRight = glyph.m_right;
	quad.m_sourceBottom = glyph.m_bottom;
	g_renderDevice->DrawQuad(quad);
}
