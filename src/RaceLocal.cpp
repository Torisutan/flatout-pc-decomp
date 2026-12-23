// A race on this machine.
// File name: inferred (functions of the vtable 0x660ed4).
#include "Car.h"
#include "Game.h"
#include "Race.h"

// FUNCTION: FLATOUT 0x00457510
// name: inferred - slot 1 of the vtable
void LocalRace::Update(int timeStep)
{
	Race::Update(timeStep);
}

// FUNCTION: FLATOUT 0x00457520
// name: inferred - slot 4 of the vtable
void LocalRace::Unk10(int a)
{
	Race::Unk10(a);
}

// FUNCTION: FLATOUT 0x00457530
// name: inferred - slot 6 of the vtable
void LocalRace::Restart(int a)
{
	m_unk1E24C = -3000;
	m_unk1E260 = 0;
	int state = a ? 2 : 1;
	if (a)
	{
		m_unk1E24C = 0;
		Unk30();
		m_unk1E260 = 0;
	}
	for (int i = 0; i < GetNumPlayers(); i++)
	{
		Car *car = GetPlayer(i)->m_car;
		car->m_unk3780 = 0;
		car->m_unk3788 = 0;
		car->SetRecorderState(state);
	}
	m_unk1E1D0 = 0;
	m_unk1E254 = 0;
	Unk34(a);
}

// FUNCTION: FLATOUT 0x00457610
// name: inferred - slot 5 of the vtable
void LocalRace::Unk14()
{
	if (g_game->IsTakingTurns())
	{
		for (int i = 0; i < (int)m_players.GetCount(); i++)
			m_players[i]->m_car->Unk42c400(0);
	}
	else
	{
		for (int i = 0; i < GetNumPlayers(); i++)
			GetPlayer(i)->m_car->Unk42c400(0);
	}
	StopSounds();
	Unk38();
}
