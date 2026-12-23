// A race with other machines.
// File name: inferred (class with vtable 0x6632cc).
#include "RaceLoop.h"
#include "NetworkRace.h"
#include "Car.h"
#include "Game.h"
#include "NetworkPlayer.h"
#include "Session.h"
#include "Settings.h"

// FUNCTION: FLATOUT 0x0048fd40
// name: inferred - constructor
NetworkRace::NetworkRace()
	: m_loaded(false)
{
	g_race = this;
	m_isHost = true;
	m_unk1E1D4 = 10;
}

// FUNCTION: FLATOUT 0x0048fe00
// name: inferred - see Race::Update
void NetworkRace::Update(int timeStep)
{
	Race::Update(timeStep);
	if (!m_unk1E25C)
		UpdateNetwork();
	if (!m_loaded)
		m_unk1E3E0 += timeStep;
}

// FUNCTION: FLATOUT 0x0048fe40
// name: inferred - see Race::Unk10. The machines of the other players get the state of the cars from here on
void NetworkRace::Unk10(int a)
{
	Race::Unk10(a);
	if (!a)
	{
		for (int i = 0; i < GetNumLocalPlayers(); i++)
			GetLocalPlayer(i)->m_car->Unk42c400(1);
		for (int k = 0; k < GetNumPlayers(); k++)
		{
			Player *player = GetPlayer(k);
			if (player->m_unk328 == 2)
			{
				player->m_car->Unk42c400(0);
				if (player->m_sessionPlayer->m_unk3D)
				{
					for (int j = 0; j < GetNumLocalPlayers(); j++)
						g_network->AddCarMessage(player->m_unk4BC, GetLocalPlayer(j)->m_carMessage);
				}
			}
		}
		m_network = g_network;
		m_network->AddHandler(this, &NetworkRace::OnMessage);
		m_unk1E3E0 = 0;
	}
}

// FUNCTION: FLATOUT 0x004900c0
// name: inferred - see Race::Restart
void NetworkRace::Restart(int a)
{
	m_unk1E24C = -3000;
	m_unk1E260 = 0;
	int state = a ? RECORDER_PLAY : RECORDER_RECORD;
	if (a)
		Unk30();
	for (int i = 0; i < GetNumPlayers(); i++)
	{
		Car *car = GetPlayer(i)->m_car;
		car->m_unk3780 = 0;
		car->m_unk3788 = 0;
		car->SetRecorderState(state);
	}
	m_unk1E1D0 = 0;
	m_unk1E254 = 0;
	m_unk1E3DC = 0;
	m_damageTime = m_unk1E24C;
}

// FUNCTION: FLATOUT 0x00490190
// name: inferred - the end of the race, the opposite of Unk10
void NetworkRace::Unk14()
{
	int i;
	for (i = 0; i < GetNumPlayers(); i++)
	{
		Player *player = GetPlayer(i);
		if (player->m_unk328 == 2)
		{
			player->m_car->Unk42c400(0);
			if (player->m_sessionPlayer->m_unk3D)
			{
				for (int j = 0; j < GetNumLocalPlayers(); j++)
					g_network->RemoveCarMessage(player->m_unk4BC, GetLocalPlayer(j)->m_carMessage);
			}
		}
	}
	for (i = 0; i < GetNumPlayers(); i++)
		GetPlayer(i)->m_car->Unk42c400(0);
	StopSounds();
	g_network->StopRaceMessages();
}

// FUNCTION: FLATOUT 0x00490390
// name: inferred - see Race::Unk30. The host tells the others when it was
void NetworkRace::Unk30()
{
	Race::Unk30();
	if (!m_unk1E25C)
	{
		CountdownMessage message;
		g_networkClock.Update();
		message.m_time = g_networkClock.GetTotalTime();
		m_network->SendToAll(&message, 1, g_noConnections);
	}
}

// FUNCTION: FLATOUT 0x00490430
// name: inferred - called by Update, sends the state of the players on this machine
void NetworkRace::UpdateNetwork()
{
	NetworkManager *network = m_network;
	network->Lock();
	if (m_unk1E25C)
	{
		network->UpdateRaceMessages(m_unk1E24C);
	}
	else if (m_unk1E258)
	{
		if (m_unk1E24C > 0)
			network->UpdateRace(m_unk1E24C);
		for (int i = 0; i < GetNumPlayers(); i++)
		{
			Player *player = GetPlayer(i);
			if (player->m_unk328 == 2 && player->m_sessionPlayer->m_unk3D)
			{
				int connection = player->m_unk4BC;
				for (int j = 0; j < GetNumLocalPlayers(); j++)
				{
					Player *localPlayer = GetLocalPlayer(j);
					localPlayer->WriteCarMessage();
					if (m_unk1E24C >= m_damageTime + g_settings.m_damageSendInterval)
					{
						m_damageTime = m_unk1E24C;
						CarDamageMessage message(localPlayer->m_index - 1);
						localPlayer->m_car->GetDamage(&message.m_damage);
						network->Send(connection, &message, 0);
					}
				}
			}
		}
	}
	else if (!m_loaded)
	{
		if ((g_networkClock.m_synchronized && !m_isHost) || m_isHost)
		{
			m_unk1E3DC++;
			if (m_unk1E3DC > m_unk1E1D4)
			{
				m_loaded = true;
				for (int i = 0; i < GetNumLocalPlayers(); i++)
				{
					PlayerLoadedMessage message(GetLocalPlayer(i)->m_index - 1);
					network->SendToAll(&message, 1, g_noConnections);
				}
				network->m_events[1].m_interval = g_settings.m_frameSendInterval;
			}
		}
		if (!m_loaded && m_unk1E3E0 > 20000)
			g_network->Disconnect();
	}
	network->UnlockAndSend();
}

// FUNCTION: FLATOUT 0x00490760
// name: inferred - see Race::Unk28, for the picture of each player on this machine
void NetworkRace::Unk28()
{
	for (int i = 0; i < GetNumLocalPlayers(); i++)
	{
		CameraView *view = &g_raceScreens->m_screens[i]->m_view;
		DrawNames(view, GetLocalPlayer(i), 4, 150.0f, 50.0f);
	}
}

// FUNCTION: FLATOUT 0x004907f0
// name: inferred - see Race::Unk2C, 1 when all other machines are ready
int NetworkRace::Unk2C()
{
	if (m_unk1E1D0 < m_unk1E1D4)
		return 0;
	Session *session = g_session;
	if (!session->m_unk10 || !session->GetInfo().m_ratedGame || session->m_unk10->Unk9())
	{
		for (int i = 0; i < GetNumPlayers(); i++)
		{
			Player *player = GetPlayer(i);
			if (player->m_unk328 == 2 && !player->m_sessionPlayer->m_unk52 && !player->m_sessionPlayer->IsDisconnected())
				return 0;
		}
		return 1;
	}
	return 0;
}

// FUNCTION: FLATOUT 0x00490a10
// name: inferred - handler of the network manager
void NetworkRace::OnMessage(const NetworkMessage *message, const MessageSender &sender)
{
	if (m_unk1E25C)
		return;
	switch (message->m_type)
	{
	case 0x6B:
		OnCar((const CarMessage *)message);
		break;
	case 0x6C:
		OnCarDamage((const CarDamageMessage *)message);
		break;
	case 0x6D:
	case 0x6E:
		break;
	case 0x6F:
		OnCountdown((const CountdownMessage *)message);
		break;
	case 0x70:
		OnRagdoll((const RagdollMessage *)message);
		break;
	}
}

// FUNCTION: FLATOUT 0x00490a70
// name: inferred - where the car of another machine is
void NetworkRace::OnCar(const CarMessage *message)
{
	GetPlayer(message->m_player)->Unk44(message);
}

// FUNCTION: FLATOUT 0x00490ab0
// name: inferred - damage of the car of another machine
void NetworkRace::OnCarDamage(const CarDamageMessage *message)
{
	GetPlayer(message->m_player)->m_car->SetDamage(&message->m_damage);
}

// FUNCTION: FLATOUT 0x00490af0
// name: inferred - the host has started the countdown
void NetworkRace::OnCountdown(const CountdownMessage *message)
{
	g_networkClock.Update();
	int time = g_networkClock.GetTotalTime() - message->m_time;
	m_unk1E24C = (time / 10 - 300) * 10;
	Race::Unk30();
}

// FUNCTION: FLATOUT 0x00490b60
// name: inferred - the driver of another machine has left the car
void NetworkRace::OnRagdoll(const RagdollMessage *message)
{
	if (GetPlayer(message->m_player)->m_car->m_unk1C70)
		GetPlayer(message->m_player)->m_car->ReleaseRagdoll(message);
}
