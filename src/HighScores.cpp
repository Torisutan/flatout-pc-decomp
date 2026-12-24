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
	for (int i = 0; i < 80; i++)
	{
		HighScore *score = &m_arcade[i];
		memset(score, 0, sizeof(HighScore));
		wcscpy(score->m_name, L"");
		score->m_car = 0;
		score->m_score = 0;
		score->m_time = INT_MAX;
		score->m_unk2C = 0;
		memset(&m_career[i], 0, sizeof(HighScore));
		wcscpy(m_career[i].m_name, L"");
		m_career[i].m_car = -1;
		m_career[i].m_score = 0;
		m_career[i].m_time = INT_MAX;
		m_career[i].m_unk2C = 0;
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

// FUNCTION: FLATOUT 0x00446e00
// name: inferred - calls the function that the copy protection registered, otherwise the plain one
int Unk446E00(int a, int b)
{
	if (g_unk68E300.IsRegistered())
	{
		ProtectedFunction function = g_unk68E300.m_function;
		__int64 context = g_unk68E300.m_context;
		Arguments446E00 arguments(&a, &b);
		return function(context, (__int64)&arguments);
	}
	return Unk447590(a, b);
}
