// A driver on another machine.
// File name: inferred (functions 0x4918c0..0x4920a0).
#include "Car.h"
#include "FloatToInt.h"
#include "Game.h"
#include "Network.h"
#include "NetworkPlayer.h"
#include "Race.h"
#include "Scoring.h"
#include "Session.h"
#include "Settings.h"

float g_unk68BDD8 = 2.764f;

// FUNCTION: FLATOUT 0x004918c0
// name: inferred - slot 19 of the vtable
bool NetworkPlayer::Unk4C()
{
	return m_unk524;
}

// FUNCTION: FLATOUT 0x004918d0
// name: inferred - slot 20 of the vtable
bool NetworkPlayer::Unk50()
{
	return m_unk525;
}

// FUNCTION: FLATOUT 0x004918e0
// name: inferred - constructor
// INSTANCE: FLATOUT 0x00491990 ??_GNetworkPlayer@@UAEPAXI@Z
NetworkPlayer::NetworkPlayer(int index)
	: Player(index), m_unk4D0(-999999), m_unk4D4(-999999), m_inputTime(-999999), m_unk4DC(true), m_unk4E0(0),
	m_messages(3)
{
	m_message.m_state.m_time = -999999;
	m_unk524 = false;
	m_unk525 = false;
	m_unk320 = 0;
	m_unk328 = 2;
}

// FUNCTION: FLATOUT 0x004919c0
// name: inferred - slot 4 of the vtable
void NetworkPlayer::Unk10(int a, int timeStep)
{
	if (m_sessionPlayer->m_unk52)
		Unk4920a0();
	if (m_sessionPlayer->IsDisconnected() && !m_unk524)
	{
		m_car->Unk42c400(0);
		m_unk524 = true;
	}
	m_unk36C = a;
	Unk491ce0();
	m_unk4E0 = timeStep;
	if (m_car)
	{
		m_car->Unk418120(a, timeStep);
		if (m_car->m_recorderState == 2)
			return;
	}
	if (m_car->m_unk1C70 && m_message.m_state.m_time != -999999 && m_message.m_state.m_time <= (int)m_unk36C)
	{
		m_unk4D4 = m_unk36C;
		Unk491f20();
		m_message.m_state.m_time = -999999;
	}
}

// FUNCTION: FLATOUT 0x00491a80
// name: inferred - slot 10 of the vtable
void NetworkPlayer::Unk28()
{
	m_unk36C += m_unk4E0;
	Player::Unk28();
	if (g_game->m_eventType == EVENTTYPE_DERBY)
	{
		if (g_scoringManager->m_scoring->GetResult(m_index)->IsFinished())
			m_unk338 = 1;
	}
	else if (g_scoringManager->m_scoring->GetResult(m_index)->IsFinished())
		m_car->Unk42c400(0);
}

// FUNCTION: FLATOUT 0x00491b10
// name: inferred - slot 1 of the vtable, steers on as before and stops in the middle
void NetworkPlayer::Unk4(float time)
{
	float oldSteering = m_steering;
	m_steering += time * m_unk4B8;
	if (HaveDifferentSigns(m_steering, oldSteering))
	{
		m_steering = 0.0f;
		m_unk4B8 = 0.0f;
	}
	if (m_unk4B8 > g_unk68BDD8)
		m_unk4B8 = g_unk68BDD8;
	if (m_unk4B8 < -g_unk68BDD8)
		m_unk4B8 = -g_unk68BDD8;
	if (m_steering > 1.0f)
		m_steering = 1.0f;
	if (m_steering < -1.0f)
		m_steering = -1.0f;
	UpdateCar(time);
}

// FUNCTION: FLATOUT 0x00491bd0
// name: inferred - slot 17 of the vtable, puts the message into the list, at most three wait
void NetworkPlayer::Unk44(const CarMessage *message)
{
	if (m_messages.GetCount() == 3)
		return;
	CarMessage *place;
	for (place = m_messages.m_begin; place != m_messages.m_end; place++)
	{
		if (place->m_state.m_time > message->m_state.m_time)
			break;
	}
	m_messages.Insert(place, *message);
}

// FUNCTION: FLATOUT 0x00491ce0
// name: inferred - uses all messages whose time has come
void NetworkPlayer::Unk491ce0()
{
	while (m_messages.m_begin != m_messages.m_end)
	{
		CarMessage *message = m_messages.m_begin;
		if (message->m_state.m_time > (int)m_unk36C)
			break;
		Unk491d40(message);
		m_messages.Remove(message);
	}
}

// FUNCTION: FLATOUT 0x00491d40
// name: inferred - steers as the message says and keeps it when the car should move to its place
void NetworkPlayer::Unk491d40(const CarMessage *message)
{
	int time = message->m_state.m_time;
	if (time > m_unk4D0 && (int)m_unk36C - time < g_settings.m_ghostModeLatency)
	{
		m_unk4B8 = (message->m_unk31[0] * (1.0f / 255.0f)) * 6.0f - 3.0f;
		m_steering = message->m_state.m_steering * (1.0f / 127.0f);
		m_unk4D0 = time;
		if (message->m_state.m_isReversing)
		{
			m_throttle = UnpackUnit(message->m_state.m_brake);
			m_brake = UnpackUnit(message->m_state.m_throttle);
		}
		else
		{
			m_throttle = UnpackUnit(message->m_state.m_throttle);
			m_brake = UnpackUnit(message->m_state.m_brake);
		}
		m_unk494 = UnpackUnit(message->m_state.m_unk6);
		m_unk498 = 0.0f;
		if (time > m_car->m_unk505C + g_settings.m_updateDelayAfterCollision || (int)m_unk36C - m_unk4D4 > g_settings.m_forceUpdateAfter)
		{
			m_message = *message;
			m_unk4DC = false;
		}
	}
}

// FUNCTION: FLATOUT 0x00491e80
// name: inferred - slot 18 of the vtable, older messages than the last one are ignored
void NetworkPlayer::Unk48(const CarInputMessage *message)
{
	if (message->m_time > m_inputTime)
	{
		m_inputTime = message->m_time;
		m_car->m_steering = message->m_steering * (1.0f / 127.0f);
		m_car->m_throttle = message->m_throttle * (1.0f / 255.0f);
		if (m_car->m_unk12A4)
			m_car->m_brake = 1.0f;
		else
			m_car->m_brake = message->m_brake * (1.0f / 255.0f);
		m_car->m_unk12B4 = message->m_unkA * (1.0f / 255.0f);
	}
}

// FUNCTION: FLATOUT 0x00491f20
// name: inferred - moves the car to the place of the message and simulates it from the time of the message until now
void NetworkPlayer::Unk491f20()
{
	int timeStep = g_settings.m_deadReckonTimestep;
	m_car->ReadState(&m_message.m_state);
	m_steering = m_message.m_state.m_steering * (1.0f / 127.0f);
	m_unk4B8 = (m_message.m_unk31[0] * (1.0f / 255.0f)) * 6.0f - 3.0f;
	PhysicsWorld *world = m_car->m_world;
	world->SetTimeStep(timeStep);
	int time = (int)m_unk36C - m_message.m_state.m_time;
	for (int done = 0; done < time; )
	{
		int step = time - done;
		if (step > timeStep)
			step = timeStep;
		float seconds = step * 0.001f;
		Unk4(seconds);
		Car *car = m_car;
		car->Unk418510(world, true);
		car->m_body.Unk4aba80(seconds);
		world->Move(&car->m_body);
		car->Unk419920(world, true);
		done += step;
	}
	world->SetTimeStep(10);
}

// FUNCTION: FLATOUT 0x00492080
// name: inferred - slot 16 of the vtable
int NetworkPlayer::Unk40()
{
	return g_network->m_transport->GetUnk3908(m_unk4BC);
}

// FUNCTION: FLATOUT 0x004920a0
// name: inferred - puts the car back to its start place once
void NetworkPlayer::Unk4920a0()
{
	if (!m_unk524 && !m_unk525)
	{
		Car *car = m_car;
		car->Unk42c400(true);
		RaceTrack *track = g_race->m_unk1E248;
		car->Unk41ab90((const Vector3 &)track->m_startPlaces[m_unk32C - 1].m_position, (const Matrix &)track->m_startPlaces[m_unk32C - 1].m_matrix);
		m_unk525 = true;
	}
	else if (m_unk524)
		m_unk525 = false;
}
