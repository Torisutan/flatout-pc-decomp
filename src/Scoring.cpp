// Results of the drivers while a race, derby or stunt event is running.
// File name: inferred (functions 0x453c60..0x456d50 in address order).
#include <limits.h>
#include <stdlib.h>
#include <wchar.h>
#include "Game.h"
#include "HighScores.h"
#include "Material.h"
#include "Race.h"
#include "NetworkScoring.h"

ScoringManager *g_scoringManager;

// FUNCTION: FLATOUT 0x00453c80
// name: inferred - returns the member
bool LocalDriverResult::IsFinished()
{
	return m_finished;
}

// FUNCTION: FLATOUT 0x00453c90
// name: inferred - returns the member
bool LocalDriverResult::IsOut()
{
	return m_out;
}

// FUNCTION: FLATOUT 0x00453ca0
// name: inferred - returns the member
int LocalDriverResult::GetEndTime()
{
	return m_endTime;
}

// FUNCTION: FLATOUT 0x00453cb0
// name: inferred - returns the member
float LocalDriverResult::GetDistance()
{
	return m_distance;
}

// FUNCTION: FLATOUT 0x00453cc0
// name: inferred - returns the member
int LocalDriverResult::GetNumLaps()
{
	return m_numLaps;
}

static int __cdecl CompareResults(const void *first, const void *second);

// FUNCTION: FLATOUT 0x00453cd0
// name: inferred - true when this result comes first
bool LocalDriverResult::IsBetterThan(DriverResult *other)
{
	LocalDriverResult *a = this;
	LocalDriverResult *b = (LocalDriverResult *)other;
	return CompareResults(&a, &b) == -1;
}

// FUNCTION: FLATOUT 0x00453d00
// name: inferred - true when the results are equal
bool LocalDriverResult::IsEqualTo(DriverResult *other)
{
	LocalDriverResult *a = this;
	LocalDriverResult *b = (LocalDriverResult *)other;
	return CompareResults(&a, &b) == 0;
}

// FUNCTION: FLATOUT 0x00453d50
// name: inferred - returns the member
DriverResult **LocalScoring::GetResults()
{
	return (DriverResult **)m_results;
}

// FUNCTION: FLATOUT 0x00453d60
// name: inferred - back to the start, the points of earlier rounds stay
void LocalDriverResult::Reset()
{
	m_unk24 = 1e9f;
	m_unk28 = 1e9f;
	m_position = m_index + 1;
	m_finished = false;
	m_out = false;
	m_unk1C = 0;
	m_unk20 = 0;
	m_unk2C = 0;
	m_time = 0;
	m_endTime = INT_MAX;
	m_numLaps = 0;
	m_numLapTimes = 0;
	m_unkC = 0;
	m_unk10 = 0;
	m_unk14 = INT_MAX;
	m_lapDistance = 0.0f;
	m_distance = 0.0f;
	m_unk64 = 0;
	if (g_scoringManager->m_scoring->m_takeTurns && m_round != -1 && g_scoringManager->m_scoring->GetCurrentRound() != -1)
	{
		m_unk44 += m_unk38[m_round];
		m_unk48 += m_unk4C[m_round];
	}
	else
	{
		int i;
		m_unk44 = 0;
		m_unk48 = 0;
		for (i = 0; i < 10; i++)
			m_lapTimes[i] = INT_MAX;
		for (i = 0; i < 3; i++)
		{
			m_unk38[i] = 0;
			m_unk4C[i] = 0;
		}
	}
	m_round = g_scoringManager->m_scoring->GetCurrentRound();
}

// FUNCTION: FLATOUT 0x00453e50
// name: inferred - comparison for qsort, -1 when the first result is better
static int __cdecl CompareResults(const void *first, const void *second)
{
	const LocalDriverResult *a = *(const LocalDriverResult *const *)first;
	const LocalDriverResult *b = *(const LocalDriverResult *const *)second;
	int result = 0;
	if (g_game->m_eventType != EVENTTYPE_STUNT && g_game->m_eventType != EVENTTYPE_DERBY)
	{
		if (a->m_finished != b->m_finished)
			result = a->m_finished ? -1 : 1;
		else if (a->m_finished)
		{
			if (a->m_endTime < b->m_endTime)
				result = -1;
			else if (a->m_endTime > b->m_endTime)
				result = 1;
			else
				result = a->m_index < b->m_index ? -1 : 1;
		}
		else if (a->m_numLaps > b->m_numLaps)
			result = -1;
		else if (a->m_numLaps < b->m_numLaps)
			result = 1;
		else if (a->m_lapDistance > b->m_lapDistance)
			result = -1;
		else if (a->m_lapDistance < b->m_lapDistance)
			result = 1;
	}
	if (g_game->m_eventType == EVENTTYPE_STUNT)
	{
		if (g_game->m_subEventType == SUBEVENTTYPE_STUNT_HIGHJUMP || g_game->m_subEventType == SUBEVENTTYPE_STUNT_LONGJUMP)
		{
			if (a->GetUnk38Sum() > b->GetUnk38Sum())
				result = -1;
			else if (a->GetUnk38Sum() < b->GetUnk38Sum())
				result = 1;
			else
				result = a->m_index < b->m_index ? -1 : 1;
		}
		else
		{
			if (a->GetUnk4CSum() > b->GetUnk4CSum())
				result = -1;
			else if (a->GetUnk4CSum() < b->GetUnk4CSum())
				result = 1;
			else
				result = a->m_index < b->m_index ? -1 : 1;
		}
	}
	if (g_game->m_eventType == EVENTTYPE_DERBY)
	{
		if (a->m_out != b->m_out)
			result = b->m_out ? -1 : 1;
		else if (a->m_out)
		{
			if (a->m_endTime > b->m_endTime)
				result = -1;
			else if (a->m_endTime < b->m_endTime)
				result = 1;
			else
				result = a->m_index < b->m_index ? -1 : 1;
		}
		else if (a->m_numLaps > b->m_numLaps)
			result = -1;
		else if (a->m_numLaps < b->m_numLaps)
			result = 1;
		else if (a->m_lapDistance > b->m_lapDistance)
			result = -1;
		else if (a->m_lapDistance < b->m_lapDistance)
			result = 1;
	}
	return result;
}

// FUNCTION: FLATOUT 0x00454360
// name: inferred - makes the object for the game mode and starts it, stunt events have 3 rounds
void ScoringManager::Start(int numResults, int numRounds, int takeTurns)
{
	delete m_scoring;
	m_scoring = 0;
	if (g_game->m_gameMode != GAMEMODE_HOST && g_game->m_gameMode != GAMEMODE_JOIN)
		m_scoring = new LocalScoring;
	else
	{
		if (g_game->m_eventType == EVENTTYPE_RACE)
			m_scoring = new NetworkRaceScoring;
		if (g_game->m_eventType == EVENTTYPE_DERBY)
			m_scoring = new NetworkDerbyScoring;
		if (g_game->m_subEventType == SUBEVENTTYPE_RACE_DOUBLESMASH)
			m_scoring = new NetworkDoubleSmashScoring;
	}
	if (takeTurns)
		numRounds = 3;
	m_scoring->Start(numResults, numRounds, takeTurns);
}

// FUNCTION: FLATOUT 0x004544a0
// name: inferred - 1 when no driver is still on the way
int ScoringManager::IsEveryoneFinished() const
{
	Scoring *scoring = m_scoring;
	int count = scoring->m_numResults;
	bool finished = true;
	for (int i = 0; i < count; i++)
		finished = finished && (scoring->GetResults()[i]->IsFinished() || scoring->GetResults()[i]->Unk18());
	return finished;
}

// FUNCTION: FLATOUT 0x004544f0
// name: inferred - the same for the drivers whose member +0x328 is 1
int ScoringManager::AreLocalPlayersFinished() const
{
	Scoring *scoring = m_scoring;
	int count = scoring->m_numResults;
	bool finished = true;
	for (int i = 0; i < count; i++)
	{
		if (g_race->GetPlayer(i)->m_unk328 == 1)
			finished = finished && (scoring->GetResults()[i]->IsFinished() || scoring->GetResults()[i]->Unk18());
	}
	return finished;
}

// FUNCTION: FLATOUT 0x004546e0
// name: inferred - deletes the pictures of a stunt event
void LocalScoring::Unk2C()
{
	if (m_takeTurns)
	{
		if (m_unk6C)
		{
			delete m_unk6C;
			m_unk6C = NULL;
		}
		if (m_unk70)
		{
			delete m_unk70;
			m_unk70 = NULL;
		}
	}
}

// FUNCTION: FLATOUT 0x00454780
// name: inferred - 1 when another player has a turn in this round
int LocalScoring::IsPlayerLeft()
{
	return m_currentPlayer < m_numResults - 1;
}

// FUNCTION: FLATOUT 0x004547a0
// name: inferred - 1 when a round has begun and it is not the last one
int LocalScoring::IsRoundLeft()
{
	return m_currentRound < m_numRounds - 1 && m_currentRound >= 0;
}

// FUNCTION: FLATOUT 0x004547c0
// name: inferred - makes the results; when the players take turns there is one for each of them
void LocalScoring::Start(int numResults, int numRounds, int takeTurns)
{
	Free();
	m_isHighScore = 0;
	m_takeTurns = takeTurns;
	m_numResults = numResults;
	if (takeTurns)
	{
		m_numResults = g_game->m_unk2C;
		m_currentPlayer = -1;
		m_currentRound = -1;
	}
	m_running = 1;
	m_numRounds = numRounds;
	m_lastSortTime = -500;
	m_unk18 = 0;
	m_results = new LocalDriverResult *[m_numResults];
	for (int i = 0; i < m_numResults; i++)
		m_results[i] = new LocalDriverResult(i);
}

// FUNCTION: FLATOUT 0x00454870
// name: inferred - goes on to the next player or round, or starts again; without a current round (-1) the sums are cleared too
void LocalScoring::Reset()
{
	if (m_takeTurns && m_currentRound >= 0)
	{
		m_currentPlayer++;
		if (m_currentPlayer > m_numResults - 1)
		{
			m_currentPlayer = 0;
			if (m_currentRound < m_numRounds - 1)
				m_currentRound++;
			else
			{
				m_currentRound = -1;
				m_isHighScore = 0;
				for (int i = 0; i < m_numResults; i++)
					m_results[i]->Reset();
				m_currentRound = 0;
			}
		}
	}
	else
	{
		m_currentPlayer = 0;
		m_isHighScore = 0;
		m_currentRound = 0;
	}
	for (int i = 0; i < m_numResults; i++)
		m_results[i]->Reset();
	m_unk18 = 0;
	m_running = 1;
	m_lastSortTime = -500;
	g_game->m_unk30 = m_currentPlayer;
}

// FUNCTION: FLATOUT 0x00454920
// name: inferred - after the last turn of a stunt event the best result goes into the table
void LocalScoring::EnterHighScore()
{
	if (m_takeTurns && !IsPlayerLeft() && !IsRoundLeft())
	{
		HighScore score;
		Sort();
		score.m_car = g_race->GetLocalPlayer(0)->m_unk2C4 + 1;
		LocalDriverResult *best = m_results[0];
		wcscpy(score.m_name, g_game->m_stuntModePlayerNames[best->m_index]);
		score.m_unk2C = best->m_unk64;
		if (g_game->m_subEventType >= SUBEVENTTYPE_STUNT_LONGJUMP && g_game->m_subEventType <= SUBEVENTTYPE_STUNT_HIGHJUMP)
			score.m_score = m_results[0]->GetUnk38Sum();
		else
		{
			score.m_score = m_results[0]->GetUnk4CSum();
			score.m_time = 36000;
		}
		m_isHighScore = g_game->m_highScores.Add(&score, g_game->m_currentLevel, 0);
	}
}

// FUNCTION: FLATOUT 0x00454a00
// name: inferred - deletes the results
void LocalScoring::Free()
{
	if (m_results)
	{
		for (int i = 0; i < m_numResults; i++)
			delete m_results[i];
	}
	delete[] m_results;
	m_results = 0;
}

// FUNCTION: FLATOUT 0x00454a40
// name: inferred - sorts the results twice a second until everyone is finished
void LocalScoring::Update(int time)
{
	if (m_running && !g_scoringManager->IsEveryoneFinished() && !m_takeTurns && time >= m_lastSortTime + 500)
	{
		Sort();
		if (g_game->m_subEventType != SUBEVENTTYPE_RACE_TIMETRIAL)
		{
			LocalDriverResult *first = m_results[0];
			LocalDriverResult *second = m_results[1];
			if (second->m_unkC && !first->m_unk10)
			{
				first->m_unk10 = 1;
				first->m_unk14 = time;
			}
		}
		m_lastSortTime = time;
	}
}

// FUNCTION: FLATOUT 0x00454ab0
// name: inferred - sorts the results and numbers the positions
void LocalScoring::Sort()
{
	qsort(m_results, m_numResults, sizeof(LocalDriverResult *), CompareResults);
	for (int i = 0; i < m_numResults; i++)
		m_results[i]->m_position = i + 1;
}

// FUNCTION: FLATOUT 0x00456d50
// name: inferred - finds the result of a driver, counted from 1; the current player when they take turns
DriverResult *LocalScoring::GetResult(int number)
{
	if (g_game->m_eventType == EVENTTYPE_STUNT)
		number = m_currentPlayer + 1;
	for (int i = 0; i < m_numResults; i++)
	{
		LocalDriverResult *result = m_results[i];
		if (result->m_index == number - 1)
			return result;
	}
	return 0;
}
