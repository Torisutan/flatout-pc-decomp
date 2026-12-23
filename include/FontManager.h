// The fonts that the scripts load by name.
// File name: inferred (functions 0x439530..0x4397b0).
#ifndef FONTMANAGER_H
#define FONTMANAGER_H

#include "Font.h"
#include "LuaScript.h"

enum
{
	MAX_FONTS = 10	// name: inferred - the count lies behind ten pairs of pointers
};

// name: inferred - a font and the name that the script gave it
struct FontEntry
{
	char *m_name;	// +0x00
	Font *m_font;	// +0x04
};

// name: inferred - object behind the pointer 0x6c5240
class FontManager
{
public:
	FontManager() { m_numFonts = 0; }		// expanded in 0x4a7890
	int Init(const char *fileName);			// 0x00439620
	void RunScript(const char *fileName);		// 0x00439590
	void Release();								// 0x00439530
	Font *GetFont(const char *name);			// 0x004396a0
	void AddFont(const char *name, const char *textureName, const char *dataName);	// 0x00439710

	FontEntry m_fonts[MAX_FONTS];	// +0x00
	int m_numFonts;				// +0x50
};

extern FontManager *g_fontManager;	// 0x006c5240
// name: string - "Ingame18", "Ingame10" and "Ingame14" are the names they are looked up with
extern Font *g_ingameFont18;		// 0x006b0dbc
extern Font *g_ingameFont10;		// 0x006b0db8
extern Font *g_ingameFont14;		// 0x006b0db4

#endif
