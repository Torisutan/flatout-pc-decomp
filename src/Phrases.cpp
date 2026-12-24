// The texts shown to the player, by number.
// File name: inferred (functions 0x43a740..0x43abc0 load the texts and give them to the scripts).
#include <stdio.h>
#include <stdlib.h>
#include <wchar.h>
#include "File.h"
#include "GameString.h"
#include "LuaTable.h"
#include "Phrases.h"
#include "ScriptHost.h"

LanguageNames *g_languageNames;
PhraseTable *g_phrases;
const wchar_t *g_missingPhrase = L"NO_TEXT";

static int GetPhrase(lua_State *L);
static int WStringConcat(lua_State *L);

// FUNCTION: FLATOUT 0x0043a740
// name: inferred - "data/language/languages.dat" holds offsets, which become pointers here
void LoadLanguageNames()
{
	if (FileExists("data/language/languages.dat", 0))
	{
		File file("data/language/languages.dat", STREAM_READ | FILE_UNK8);
		int size = file.GetSize();
		LanguageNames *names = (LanguageNames *)malloc(size);
		file.Read(names, size);
		file.Close();
		g_languageNames = names;
		int count = names->m_count;
		for (int i = 0; i < count; i++)
			names->m_names[i] = (const wchar_t *)((char *)names + (int)names->m_names[i]);
		RegisterPhraseFunctions();
	}
}

// FUNCTION: FLATOUT 0x0043a850
// name: inferred - gives the two functions below to the scripts
void RegisterPhraseFunctions()
{
	SetFunction(g_scriptHost->m_lua->m_state, LUA_GLOBALSINDEX, "GetPhrase", GetPhrase);
	SetFunction(g_scriptHost->m_lua->m_state, LUA_GLOBALSINDEX, "WStringConcat", WStringConcat);
}

// FUNCTION: FLATOUT 0x0043aae0
// name: script - registered in 0x43a850
static int GetPhrase(lua_State *L)
{
	wchar_t text[256];
	if (!lua_isnumber(L, 1))
	{
		swprintf(text, L"NO_TEXTID");
		lua_pushlstring(L, (const char *)text, (wcslen(text) + 1) * sizeof(wchar_t));
		return 1;
	}
	int index = (int)luaL_checknumber(L, 1);
	if (index >= 0 && (unsigned int)index < g_phrases->m_count)
	{
		const wchar_t *phrase = g_phrases->m_phrases[index].m_text;
		lua_pushlstring(L, (const char *)phrase, (wcslen(phrase) + 1) * sizeof(wchar_t));
		return 1;
	}
	swprintf(text, L"INVALID_ID%d", index);
	lua_pushlstring(L, (const char *)text, (wcslen(text) + 1) * sizeof(wchar_t));
	return 1;
}

// FUNCTION: FLATOUT 0x0043abc0
// name: script - registered in 0x43a850
static int WStringConcat(lua_State *L)
{
	WideString text;
	LuaValue firstValue(L, 1);
	const wchar_t *first;
	if (lua_type(firstValue.m_state, firstValue.m_index) == LUA_TNUMBER)
		first = GetPhrase(firstValue.ToInt());
	else
		first = (const wchar_t *)firstValue.ToString();
	LuaValue secondValue(L, 2);
	const wchar_t *second;
	if (lua_type(secondValue.m_state, secondValue.m_index) == LUA_TNUMBER)
		second = GetPhrase(secondValue.ToInt());
	else
		second = (const wchar_t *)secondValue.ToString();
	text = first;
	text += second;
	const wchar_t *result = text.c_str();
	lua_pushlstring(L, (const char *)result, (wcslen(result) + 1) * sizeof(wchar_t));
	return 1;
}
