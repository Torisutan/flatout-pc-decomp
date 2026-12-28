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
	if (g_unk68E8D8.m_object.IsRegistered())
	{
		ProtectedFunction function = g_unk68E8D8.m_object.m_function;
		__int64 context = g_unk68E8D8.m_object.m_context;
		Arguments43B380 arguments(&a, &b);
		return function(context, (__int64)&arguments);
	}
	return Unk43B5F0(a, b);
}

// FUNCTION: FLATOUT 0x0043b3f0
// name: inferred - calls the function that the copy protection registered, otherwise the plain one
int Unk43B3F0(int a, int b)
{
	if (g_unk68DB34.m_object.IsRegistered())
	{
		ProtectedFunction function = g_unk68DB34.m_object.m_function;
		__int64 context = g_unk68DB34.m_object.m_context;
		Arguments43B3F0 arguments(&a, &b);
		return function(context, (__int64)&arguments);
	}
	return Unk4D0580(a, b);
}

// FUNCTION: FLATOUT 0x0043b460
// name: inferred - calls the function that the copy protection registered, otherwise the plain one
int Unk43B460(int a, int b)
{
	if (g_unk68BFEC.m_object.IsRegistered())
	{
		ProtectedFunction function = g_unk68BFEC.m_object.m_function;
		__int64 context = g_unk68BFEC.m_object.m_context;
		Arguments43B460 arguments(&a, &b);
		return function(context, (__int64)&arguments);
	}
	return Unk43B800(a, b);
}

// FUNCTION: FLATOUT 0x0043b4d0
// name: inferred - calls the function that the copy protection registered, otherwise the plain one
int Unk43B4D0(int a, int b)
{
	if (g_unk691650.m_object.IsRegistered())
	{
		ProtectedFunction function = g_unk691650.m_object.m_function;
		__int64 context = g_unk691650.m_object.m_context;
		Arguments43B4D0 arguments(&a, &b);
		return function(context, (__int64)&arguments);
	}
	return Unk436AD0(a, b);
}

unsigned int g_unk695628[4] = { 0xEC83A10D, 0x94CE8F0D, 0xC7B45DCD, 0x7846320D };	// 0x00695628
unsigned int g_unk695638[4] = { 0xE027ABCD, 0xD866C5CD, 0xD3B0170D, 0x30E630CD };	// 0x00695638
// FUNCTION: FLATOUT 0x0043b770
// name: inferred - packs both arguments for the protection
// evidence: inline assembly - stores esp itself, not the address of a variable, which would take a lea, right behind a 0 in the same place
Arguments43B460::Arguments43B460(int *a, int *b)
{
	unsigned int place = 0;
	__asm
	{
		mov place, esp
	}
	PackArguments(m_unk0, g_unk695628, g_unk695638, 0x402C52C1, 0x402C52C5, 0x040C02CD, a, b, place);
}

unsigned int g_unk695608[4] = { 0xC1D6585A, 0xD9EF081A, 0xD5B9E7DA, 0x87E95BDA };	// 0x00695608
unsigned int g_unk695618[4] = { 0xD9DE421A, 0xD96B125A, 0x919DAF9A, 0x93411B9A };	// 0x00695618
// FUNCTION: FLATOUT 0x0043b8f0
// name: inferred - packs both arguments for the protection
// evidence: inline assembly - stores ebp, which this function never sets or saves, so a compiler has no value there to store
Arguments43B4D0::Arguments43B4D0(int *a, int *b)
{
	unsigned int place = 0;
	__asm
	{
		mov place, ebp
	}
	PackArguments(m_unk0, g_unk695608, g_unk695618, 0x188450C1, 0x188450C5, 0x1424408D, a, b, place);
}
