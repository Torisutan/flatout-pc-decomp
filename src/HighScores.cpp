// Best results of each level.
// File name: inferred (0x4468e0).
#include <limits.h>
#include <string.h>
#include "Game.h"
#include "HighScores.h"
#include "Protection.h"

// FUNCTION: FLATOUT 0x004462b0
// name: inferred - empties both tables. The loop runs through the copy protection of the exe, so this one cannot match
void HighScores::Reset()
{
	// 0 to 80 in steps of 1, the size is that of an entry
	for (ProtectedInt447290 i(0, PROTECTED_PLAIN, 0); i < ProtectedInt447290(0, PROTECTED_ENCODED, 0x3EE87AD1); i.Increment())
	{
		HighScore *score = &m_arcade[i.Decode()];
		int size = ProtectedInt432DA0(0x84B90800).Decode();
		memset(&m_arcade[i.Decode()], 0, size);
		wcscpy(score->m_name, L"");
		score->m_car = 0;
		score->m_score = 0;
		score->m_time = INT_MAX;
		score->m_unk2C = 0;
		size = ProtectedInt432DA0(0x84B90800).Decode();
		memset(&m_career[i.Decode()], 0, size);
		wcscpy(m_career[i.Decode()].m_name, L"");
		m_career[i.Decode()].m_car = -1;
		m_career[i.Decode()].m_score = 0;
		m_career[i.Decode()].m_time = INT_MAX;
		m_career[i.Decode()].m_unk2C = 0;
	}
}

// FUNCTION: FLATOUT 0x00446840
// name: inferred - takes the arcade table out of the saved options; expanded in 0x443f60
void HighScores::ReadArcade(const unsigned char *data)
{
	memcpy(m_arcade, data, Unk446E00(0x7B0F6C, 0x7B0F6C));
	int number = Unk4469A0(0x4F14F95B, 0xEE56CC1B);
	Unk446D90(number, number);
}

// FUNCTION: FLATOUT 0x00446890
// name: inferred - puts the arcade table into the saved options
void HighScores::WriteArcade(unsigned char *data)
{
	memcpy(data, m_arcade, Unk446E00(0x7B0F6C, 0x7B0F6C));
	int number = Unk4469A0(0x4F14F95B, 0xEE56CC1B);
	Unk446D90(number, number);
}

// FUNCTION: FLATOUT 0x004468e0
// name: inferred - enters a result when it is better than the old one, returns 1 if it was entered
int HighScores::Add(HighScore *score, int level, unsigned char car)
{
	int added = 0;
	int stunt = g_game->m_eventType == EVENTTYPE_STUNT;
	if (g_game->m_careerMode == 0)
	{
		if ((stunt && score->m_score > m_arcade[level].m_score) || (!stunt && (score->m_time < m_arcade[level].m_time || m_arcade[level].m_time == 0)))
		{
			score->m_set = 1;
			m_changed = true;
			m_arcade[level] = *score;
			added = 1;
		}
	}
	else
	{
		if ((stunt && score->m_score > m_career[level].m_score) || (!stunt && (score->m_time < m_career[level].m_time || m_career[level].m_time == 0)))
		{
			m_changed = true;
			score->m_set = 1;
			score->m_car = car;
			m_career[level] = *score;
			added = 1;
		}
	}
	return added;
}

// FUNCTION: FLATOUT 0x004469a0
// name: inferred - calls the function that the copy protection registered, otherwise the plain one
int Unk4469A0(int a, int b)
{
	if (g_unk68E44C.m_object.IsRegistered())
	{
		ProtectedFunction function = g_unk68E44C.m_object.m_function;
		__int64 context = g_unk68E44C.m_object.m_context;
		Arguments4469A0 arguments(&a, &b);
		return function(context, (__int64)&arguments);
	}
	return Unk446CA0(a, b);
}

// FUNCTION: FLATOUT 0x00446a10
// name: inferred - calls the function that the copy protection registered, otherwise the plain one
int Unk446A10(int a, int b)
{
	if (g_unk68D82C.m_object.IsRegistered())
	{
		ProtectedFunction function = g_unk68D82C.m_object.m_function;
		__int64 context = g_unk68D82C.m_object.m_context;
		Arguments446A10 arguments(&a, &b);
		return function(context, (__int64)&arguments);
	}
	return Unk446F00(a, b);
}

unsigned int g_unk695848[4] = { 0xD6D07184, 0x69EB40C4, 0x93AF4284, 0xB2ECE684 };	// 0x00695848
unsigned int g_unk695858[4] = { 0xDE7C2905, 0x216F4245, 0xD3AB4005, 0xFE60AC05 };	// 0x00695858
// FUNCTION: FLATOUT 0x00446c10
// name: inferred - packs both arguments for the protection
// evidence: inline assembly - stores ebp, which this function never sets or saves, so a compiler has no value there to store
Arguments4469A0::Arguments4469A0(int *a, int *b)
{
	unsigned int place = 0;
	__asm
	{
		mov place, ebp
	}
	PackArguments(m_unk0, g_unk695848, g_unk695858, 0x1C840280, 0x1C840284, 0x04A85083, a, b, place);
}

// FUNCTION: FLATOUT 0x00446d90
// name: inferred - calls the function that the copy protection registered, otherwise the plain one
int Unk446D90(int a, int b)
{
	if (g_unk68E44C.m_object.IsRegistered())
	{
		ProtectedFunction function = g_unk68E44C.m_object.m_function;
		__int64 context = g_unk68E44C.m_object.m_context;
		Arguments446D90 arguments(&a, &b);
		return function(context, (__int64)&arguments);
	}
	return Unk447410(a, b);
}

// FUNCTION: FLATOUT 0x00446e00
// name: inferred - calls the function that the copy protection registered, otherwise the plain one
int Unk446E00(int a, int b)
{
	if (g_unk68E2C8.m_object.IsRegistered())
	{
		ProtectedFunction function = g_unk68E2C8.m_object.m_function;
		__int64 context = g_unk68E2C8.m_object.m_context;
		Arguments446E00 arguments(&a, &b);
		return function(context, (__int64)&arguments);
	}
	return Unk447590(a, b);
}

unsigned int g_unk695828[4] = { 0xAF3BDACC, 0x574FBA0C, 0x155233CC, 0xCAA0708C };	// 0x00695828
unsigned int g_unk695838[4] = { 0xF3979A0C, 0x576BFACC, 0x1D563B0C, 0xCE2C304C };	// 0x00695838
// FUNCTION: FLATOUT 0x00446e70
// name: inferred - packs both arguments for the protection
// evidence: inline assembly - stores esp itself, not the address of a variable, which would take a lea, right behind a 0 in the same place
Arguments446A10::Arguments446A10(int *a, int *b)
{
	unsigned int place = 0;
	__asm
	{
		mov place, esp
	}
	PackArguments(m_unk0, g_unk695828, g_unk695838, 0x442852C1, 0x442852C5, 0x442852C1, a, b, place);
}

unsigned int g_unk6957A8[4] = { 0xE5579E84, 0xC6E07C84, 0xA5E31E04, 0x198E1E84 };	// 0x006957a8
unsigned int g_unk6957B8[4] = { 0xA15B9405, 0xD2603605, 0xA1CF1485, 0x41AA1405 };	// 0x006957b8
// FUNCTION: FLATOUT 0x00447380
// name: inferred - packs both arguments for the protection
// evidence: inline assembly - stores esp itself, not the address of a variable, which would take a lea, right behind a 0 in the same place
Arguments446D90::Arguments446D90(int *a, int *b)
{
	unsigned int place = 0;
	__asm
	{
		mov place, esp
	}
	PackArguments(m_unk0, g_unk6957A8, g_unk6957B8, 0x1C840280, 0x1C840284, 0x540C528C, a, b, place);
}
