// The running race with its drivers.
// File name: inferred (functions from 0x44ab10).
#include "Camera.h"
#include "Car.h"
#include "CollisionSound.h"
#include "Game.h"
#include "Music.h"
#include "Race.h"
#include "Scoring.h"
#include "Settings.h"
#include "Sound.h"

Race *g_race;
int g_raceSpeed;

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
	int result = 0;
	Car *car = player->m_car;
	if (car)
	{
		car->m_player->Unk34(0);
		result = 1;
	}
	return result;
}

// FUNCTION: FLATOUT 0x0044b910
// name: inferred - engine sounds of all cars, collision sounds start again
void Race::StartSounds()
{
	ResetCollisionSounds();
	for (int i = 0; i < GetNumPlayers(); i++)
		GetPlayer(i)->m_car->StartSounds();
}

// FUNCTION: FLATOUT 0x0044b990
// name: inferred - see StartSounds
void Race::StopSounds()
{
	for (int i = 0; i < GetNumPlayers(); i++)
	{
		Car *car = GetPlayer(i)->m_car;
		car->m_engineSound.Stop();
		car->m_soundEffects.m_bank.Stop();
	}
}

// FUNCTION: FLATOUT 0x0044c150
// name: inferred - cars that wait enter the queues, the first two of a queue leave it
void Race::UpdateQueues()
{
	int numPlayers = GetNumPlayers();
	for (int i = 0; i < numPlayers; i++)
	{
		Player *player = GetPlayer(i);
		Car *car = player->m_car;
		if (car->m_unk1C70)
		{
			if (!car->m_unk3780 && car->m_contacts.m_end != car->m_contacts.m_begin)
				AddToQueue1(player);
		}
		if (!car->m_unk3788 && car->m_unk10DC)
			AddToQueue2(player);
	}

	int left = 2;
	if (!m_queue1.IsEmpty())
	{
		while (!m_queue1.IsEmpty() && left)
		{
			Player *player = m_queue1.GetFirst();
			left--;
			m_queue1.RemoveFirst();
			player->m_car->m_unk3784 = 1;
			player->m_car->m_unk3780 = 0;
		}
	}
	else
	{
		while (!m_queue2.IsEmpty() && left)
		{
			Player *player = m_queue2.GetFirst();
			left--;
			m_queue2.RemoveFirst();
			player->m_car->m_unk378C = 1;
			player->m_car->m_unk3788 = 0;
		}
	}
}

// FUNCTION: FLATOUT 0x0044c350
// name: inferred - players with m_unk328 = 1 go to the front, but not on a split screen
void Race::AddToQueue1(Player *player)
{
	if (g_game->m_gameMode == GAMEMODE_SPLITSCREEN && g_game->m_eventType != EVENTTYPE_STUNT)
		m_queue1.AddLast(player);
	else if (player->m_unk328 == 1)
		m_queue1.AddFirst(player);
	else
		m_queue1.AddLast(player);
	player->m_car->m_unk3780 = 1;
}

// FUNCTION: FLATOUT 0x0044c4e0
// name: inferred - see AddToQueue1
void Race::AddToQueue2(Player *player)
{
	m_queue2.AddLast(player);
	player->m_car->m_unk3788 = 1;
}
