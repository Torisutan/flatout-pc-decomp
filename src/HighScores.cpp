// Best results of each level.
// File name: inferred (0x4468e0).
#include "Game.h"
#include "HighScores.h"

// FUNCTION: FLATOUT 0x004468e0
// name: inferred - enters a result when it is better than the old one, returns 1 if it was entered
int HighScores::Add(HighScore *score, int level, unsigned char car)
{
	int added = 0;
	int stunt = g_game->m_eventType == EVENTTYPE_STUNT;
	if (g_game->m_careerMode == 0)
	{
		if (stunt)
		{
			if (score->m_score <= m_arcade[level].m_score)
				return added;
		}
		else if (score->m_time >= m_arcade[level].m_time && m_arcade[level].m_time != 0)
			return added;
		score->m_set = 1;
		m_changed = true;
		m_arcade[level] = *score;
		added = 1;
	}
	else
	{
		if (stunt)
		{
			if (score->m_score <= m_career[level].m_score)
				return added;
		}
		else if (score->m_time >= m_career[level].m_time && m_career[level].m_time != 0)
			return added;
		m_changed = true;
		score->m_set = 1;
		score->m_car = car;
		m_career[level] = *score;
		added = 1;
	}
	return added;
}
