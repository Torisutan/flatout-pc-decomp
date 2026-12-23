// The running race with its drivers.
// File name: inferred (functions from 0x44ab10).
#include "Game.h"
#include "Race.h"

Race *g_race;

// FUNCTION: FLATOUT 0x0044ab10
// name: inferred - in stunt events on one screen the players take turns, so there is only one
int Race::GetNumLocalPlayers() const
{
	if (g_game->IsTakingTurns())
		return 1;
	return m_localPlayers.m_end - m_localPlayers.m_begin;
}

// FUNCTION: FLATOUT 0x0044ab40
// name: inferred - the index has no meaning when the players take turns
Player *Race::GetLocalPlayer(int index) const
{
	if (g_game->IsTakingTurns())
		return m_localPlayers.m_begin[g_game->m_unk30];
	return m_localPlayers.m_begin[index];
}

// FUNCTION: FLATOUT 0x0044ab70
// name: inferred - see GetLocalPlayer, for all drivers of the race
Player *Race::GetPlayer(int index) const
{
	if (g_game->IsTakingTurns())
		return m_players.m_begin[g_game->m_unk30];
	return m_players.m_begin[index];
}

// FUNCTION: FLATOUT 0x0044aba0
// name: inferred - see GetNumLocalPlayers, for all drivers of the race
int Race::GetNumPlayers() const
{
	if (g_game->IsTakingTurns())
		return 1;
	return m_players.m_end - m_players.m_begin;
}
