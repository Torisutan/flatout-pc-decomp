// The fonts that the scripts load by name.
// File name: inferred (functions 0x439530..0x4397b0).
#include <string.h>
#include "FontManager.h"
#include "ScriptHost.h"

FontManager *g_fontManager;
Font *g_ingameFont14;
Font *g_ingameFont10;
Font *g_ingameFont18;

static int AddFont(lua_State *L);
static int GetFont(lua_State *L);

// FUNCTION: FLATOUT 0x00439530
// name: inferred - deletes the fonts and their names. 0x4a7340 calls it right in front of the free of the object, like the other destructors there
FontManager::~FontManager()
{
	for (int i = 0; i < m_numFonts; i++)
	{
		if (m_fonts[i].m_name)
			delete[] m_fonts[i].m_name;
		delete m_fonts[i].m_font;
	}
	g_ingameFont14 = g_ingameFont10 = g_ingameFont18 = NULL;
}

// FUNCTION: FLATOUT 0x00439590
// name: inferred - registers the two script functions and runs the script with the table "Fonts"
void FontManager::RunScript(const char *fileName)
{
	lua_State *L = g_scriptHost->m_lua->m_state;
	LuaState lua(L);
	lua_register(L, "AddFont", ::AddFont);
	lua_register(L, "GetFont", ::GetFont);
	lua.RunFile(fileName, 0);
}

// FUNCTION: FLATOUT 0x00439620
// name: inferred - loads all fonts of the script and keeps the three that the game draws with
int FontManager::Init(const char *fileName)
{
	LuaState lua(g_scriptHost->m_lua->m_state);
	RunScript(fileName);
	lua.RunString(
		"function AddAllFonts()\n"
		"local k,v\n"
		"for k,v in pairs(Fonts) do\n"
		"\tif k ~= \"DataPath\" then\n"
		"\t\tAddFont(k,v.Texture,v.Data)\n"
		"\tend\n"
		"end\n"
		"end\n"
		"AddAllFonts()\n"
		"AddAllFonts=nil");
	g_ingameFont18 = GetFont("Ingame18");
	g_ingameFont10 = GetFont("Ingame10");
	g_ingameFont14 = GetFont("Ingame14");
	return 1;
}

// FUNCTION: FLATOUT 0x004396a0
// name: inferred - the script function "GetFont" returns its result
Font *FontManager::GetFont(const char *name)
{
	for (int i = 0; i < m_numFonts; i++)
	{
		if (!strcmp(m_fonts[i].m_name, name))
			return m_fonts[i].m_font;
	}
	return g_ingameFont18;
}

// FUNCTION: FLATOUT 0x00439710
// name: inferred - the script function "AddFont" calls it
void FontManager::AddFont(const char *name, const char *textureName, const char *dataName)
{
	m_fonts[m_numFonts].m_name = new char[strlen(name) + 1];
	FontEntry &entry = m_fonts[m_numFonts];
	strcpy(entry.m_name, name);
	entry.m_font = Font::Load(dataName, textureName);
	m_numFonts++;
}

// FUNCTION: FLATOUT 0x00439770
// name: string - 0x439590 registers it as "AddFont"
static int AddFont(lua_State *L)
{
	const char *name = luaL_checkstring(L, 1);
	const char *textureName = luaL_checkstring(L, 2);
	const char *dataName = luaL_checkstring(L, 3);
	g_fontManager->AddFont(name, textureName, dataName);
	return 0;
}

// FUNCTION: FLATOUT 0x004397b0
// name: script
static int GetFont(lua_State *L)
{
	lua_pushlightuserdata(L, g_fontManager->GetFont(luaL_checkstring(L, 1)));
	return 1;
}
