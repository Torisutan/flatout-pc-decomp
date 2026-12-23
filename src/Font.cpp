// Bitmap fonts.
// File name: inferred (see Font.h).
#include "Font.h"
#include <stdarg.h>
#include <stdio.h>

wchar_t g_formattedText[2048];

// FUNCTION: FLATOUT 0x004f0790
// name: inferred - frees the tables and the material with its texture
Font::~Font()
{
	if (m_glyphIndices)
		delete[] m_glyphIndices;
	if (m_glyphs)
		delete[] m_glyphs;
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
	WideString::iterator lineStart = current;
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
	flags |= m_flags;
	int newLine = 1;
	if (m_numCommands >= MAX_FONT_COMMANDS)
	{
		Flush(1);
		m_numCommands = 0;
		m_numCharacters = 0;
	}
	const Glyph &dot = m_glyphs[m_glyphIndices['.']];
	float dots = (dot.m_unk10 + dot.m_unk14) * m_scaleX * 3.0f;
	if (maxWidth > 0.0f)
	{
		float width = 0.0f;
		float height = 0.0f;
		GetTextSize(text, &width, &height, 1);
		if (maxWidth > width)
			flags &= ~FONT_DOTS;
	}
	else
	{
		flags &= ~FONT_DOTS;
	}
	if (m_x != x || m_y != y)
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
			unsigned int align = flags & 3;
			if (align)
			{
				float width = 0.0f;
				float height = 0.0f;
				GetTextSize(text, &width, &height, 1);
				if (align == 1)
					m_x = x - width * 0.5f;
				if (align == 2)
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
			if ((flags & FONT_DOTS) && x + maxWidth < glyph.m_unk12 * m_scaleX + left + dots + m_x)
			{
				unsigned int oldFlags = m_flags;
				m_flags = 0;
				Draw(m_x, m_y, 0, 0.0f, L"...");
				m_flags = oldFlags;
				break;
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
