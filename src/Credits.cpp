// Text and pictures of the credits.
// File name: inferred (functions 0x4576f0 and 0x457a10, names of the files they read).
#include <malloc.h>
#include <stdlib.h>
#include <string.h>
#include "File.h"
#include "GUI.h"
#include "LuaTable.h"

enum
{
	MAX_CREDITS_LINES = 4096	// name: inferred - room on the stack in 0x4576f0
};

// FUNCTION: FLATOUT 0x004576f0
// name: inferred - reads "data/language/credits.txt" and "data/menu/credits.bed". The first character of the file marks it as wide text
void GUI::LoadCredits()
{
	File file("data/language/credits.txt", 9);
	int length = file.GetSize() / 2 - 1;
	m_creditsText = (wchar_t *)malloc(length * sizeof(wchar_t));
	file.m_stream->Seek(2, 0);
	file.Read(m_creditsText, length * sizeof(wchar_t));
	file.Close();

	wchar_t **lines = (wchar_t **)_alloca(MAX_CREDITS_LINES * sizeof(wchar_t *));
	int numLines = 0;
	lines[0] = m_creditsText;
	for (int i = 0; i < length; i++)
	{
		if (m_creditsText[i] == L'\r')
			m_creditsText[i] = 0;
		else if (m_creditsText[i] == L'\n')
		{
			m_creditsText[i] = 0;
			numLines++;
			if (i < length - 2)
				lines[numLines] = &m_creditsText[i + 1];
		}
	}
	m_numCreditsLines = numLines;
	m_creditsLines = (wchar_t **)malloc(numLines * sizeof(wchar_t *));
	memcpy(m_creditsLines, lines, numLines * sizeof(wchar_t *));

	LuaState lua("unnamed");
	lua.RunFile("data/menu/credits.bed", 0);
	LuaValue pictures = lua["Pictures"];
	m_numCreditsPictures = pictures.GetCount();
	m_creditsPictures = new String[m_numCreditsPictures];
	int numPictures = m_numCreditsPictures;
	for (int j = 0; j < numPictures; j++)
		m_creditsPictures[j] = pictures[j + 1].ToString();
}
