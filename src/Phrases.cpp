// The texts shown to the player, by number.
// File name: inferred (functions 0x43a740..0x43abc0 load the texts and give them to the scripts).
#include <stdio.h>
#include <stdlib.h>
#include <wchar.h>
#include "File.h"
#include "GameString.h"
#include "LuaTable.h"
#include "Phrases.h"
#include "Protection.h"
#include "ScriptHost.h"
#include "VirtualKeyboard.h"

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

// FUNCTION: FLATOUT 0x0043a8c0
// name: inferred - "data/language/language%i.dat" holds offsets, which become pointers here; the virtual keyboard gets the texts of its keys
void LoadPhrases(int language)
{
	if (!g_languageNames)
		return;
	if (g_phrases)
	{
		free(g_phrases);
		g_phrases = NULL;
	}
	char name[512];
	sprintf(name, "data/language/language%i.dat", language);
	File file;
	file.Open(name, STREAM_READ | FILE_UNK8);
	int size = file.GetSize();
	PhraseTable *phrases = (PhraseTable *)malloc(size);
	file.Read(phrases, size);
	file.Close();
	int count = phrases->m_count;
	g_phrases = phrases;
	for (int i = 0; i < count; i++)
		phrases->m_phrases[i].m_text = (const wchar_t *)((char *)phrases + (int)phrases->m_phrases[i].m_text);
	g_accentsKeyText = GetPhrase(Unk43B380(0xD8C45BE1, 0xD8C45BE1));
	g_lettersKeyText = GetPhrase(Unk43B3F0(0xD3A620B9, 0xD3A620B9));
	g_deleteKeyText = GetPhrase(Unk43B460(0x95E640C3, 0x95E640C3));
	g_doneKeyText = GetPhrase(Unk43B4D0(0x3B64BA4A, 0x3B64BA4A));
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

// FUNCTION: FLATOUT 0x0043b380
// name: inferred - calls the function that the copy protection registered, otherwise the plain one
int Unk43B380(int a, int b)
{
	if (g_unk68E910.IsRegistered())
	{
		ProtectedFunction function = g_unk68E910.m_function;
		__int64 context = g_unk68E910.m_context;
		Arguments43B380 arguments(&a, &b);
		return function(context, (__int64)&arguments);
	}
	return Unk43B5F0(a, b);
}

// FUNCTION: FLATOUT 0x0043b3f0
// name: inferred - calls the function that the copy protection registered, otherwise the plain one
int Unk43B3F0(int a, int b)
{
	if (g_unk68DB6C.IsRegistered())
	{
		ProtectedFunction function = g_unk68DB6C.m_function;
		__int64 context = g_unk68DB6C.m_context;
		Arguments43B3F0 arguments(&a, &b);
		return function(context, (__int64)&arguments);
	}
	return Unk4D0580(a, b);
}
