// The running race with its drivers.
// File name: inferred (functions from 0x44ab10).
#include "Car.h"
#include "Game.h"
#include "Race.h"
#include "Scoring.h"

Race *g_race;

// FUNCTION: FLATOUT 0x0044a9b0
// name: inferred - destructor
// INSTANCE: FLATOUT 0x0044a990 ??_GRace@@UAEPAXI@Z
Race::~Race()
{
	for (int i = 0; i < (int)m_players.GetCount(); i++)
		m_players[i]->Free();
	delete m_unk1E248;
}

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

// FUNCTION: FLATOUT 0x0044b4d0
// name: inferred - slot 12 of the vtable
void Race::Unk30()
{
	m_unk1E258 = 1;
	g_scoringManager->m_scoring->Unk10();
	for (int i = 0; i < GetNumLocalPlayers(); i++)
		GetLocalPlayer(i)->m_unk334 = 0;
}

// FUNCTION: FLATOUT 0x0044b560
// name: inferred - slot 8 of the vtable
int Race::Unk20(Player *player)
{
	Car *car = player->m_car;
	int result = 0;
	if (car)
	{
		car->m_player->Unk34(0);
		result = 1;
	}
	return result;
}
