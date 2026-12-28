// The running race with its drivers.
// File name: inferred (functions from 0x44ab10).
#include <math.h>
#include "AIDriver.h"
#include "Camera.h"
#include "Car.h"
#include "CollisionSound.h"
#include "Game.h"
#include "LoadingScreen.h"
#include "Music.h"
#include "ParticleSystem.h"
#include "DriverList.h"
#include "FontManager.h"
#include "RadixSort.h"
#include "RenderDevice.h"
#include "Race.h"
#include "RaceLoop.h"
#include "Scoring.h"
#include "Settings.h"
#include "Protection.h"
#include "SkidMarks.h"
#include "Sound.h"
#include "TrackObject.h"

Race *g_race;
Vector4 g_unk6C0AA0;
int g_raceSpeed;

// FUNCTION: FLATOUT 0x0044a810
// name: inferred - constructor
Race::Race()
{
	m_unk1E23C = 1;
	m_unk1E240 = 1;
	m_unk1E24C = -3000;
	m_unk1E260 = 1;
	m_unk1E258 = 0;
	m_unk1E248 = NULL;
	m_unk1E254 = 0;
	m_unk1E25C = 0;
	m_unk1E238 = 0;
	m_players.Reserve(8);
	m_localPlayers.Reserve(8);
	m_numViewports = -1;
	SetNumViewports(1);
	m_unk1E1D4 = Unk44D360(0x31985034, 0x31985034);
	m_loadingScreen = NULL;
}

// FUNCTION: FLATOUT 0x0044a9b0
// name: inferred - destructor
// INSTANCE: FLATOUT 0x0044a990 ??_GRace@@UAEPAXI@Z
Race::~Race()
{
	for (int i = 0; i < m_players.GetCount(); i++)
		m_players[i]->Free();
	delete m_unk1E248;
}

// FUNCTION: FLATOUT 0x0044aa30
// name: inferred - divides the screen. The counter of the loop is encoded: 0x190AA5A0 is the start and the result of the comparison that ends it.
// Missing: the exe keeps the test of this loop at the top and jumps back to it
void Race::SetNumViewports(int count)
{
	if (count == m_numViewports)
		return;
	for (ProtectedInt44D440 i(0x190AA5A0); i < ProtectedInt44D440(0x9A58219C); i.Increment())
		m_viewports[i.Decode()].m_player = NULL;
	int width = g_renderDevice->m_width;
	int height = g_renderDevice->m_height;
	m_numViewports = count;
	m_viewports[0].m_x = 0;
	m_viewports[0].m_y = 0;
	switch (count)
	{
	default:
		m_viewports[0].m_width = width;
		m_viewports[0].m_height = height;
		break;
	case 4:
		m_viewports[0].m_width = width / 2;
		m_viewports[0].m_height = height / 2;
		m_viewports[1].m_x = width / 2;
		m_viewports[1].m_y = 0;
		m_viewports[1].m_width = width / 2;
		m_viewports[1].m_height = height / 2;
		m_viewports[2].m_x = 0;
		m_viewports[2].m_y = height / 2;
		m_viewports[2].m_width = width / 2;
		m_viewports[2].m_height = height / 2;
		m_viewports[3].m_x = width / 2;
		m_viewports[3].m_y = height / 2;
		m_viewports[3].m_width = width / 2;
		m_viewports[3].m_height = height / 2;
		break;
	case 2:
		m_viewports[0].m_width = width;
		m_viewports[0].m_height = height / 2;
		m_viewports[1].m_x = 0;
		m_viewports[1].m_y = height / 2;
		m_viewports[1].m_width = width;
		m_viewports[1].m_height = height / 2;
		break;
	}
}

// FUNCTION: FLATOUT 0x0044ab10
// name: inferred - in stunt events on one screen the players take turns, so there is only one
int Race::GetNumLocalPlayers() const
{
	if (g_game->IsTakingTurns())
		return 1;
	return m_localPlayers.GetCount();
}

// FUNCTION: FLATOUT 0x0044ab40
// name: inferred - the index has no meaning when the players take turns
Player *Race::GetLocalPlayer(int index) const
{
	if (g_game->IsTakingTurns())
		return m_localPlayers.Begin()[g_game->m_unk30];
	return m_localPlayers.Begin()[index];
}

// FUNCTION: FLATOUT 0x0044ab70
// name: inferred - see GetLocalPlayer, for all drivers of the race
Player *Race::GetPlayer(int index) const
{
	if (g_game->IsTakingTurns())
		return m_players.Begin()[g_game->m_unk30];
	return m_players.Begin()[index];
}

// FUNCTION: FLATOUT 0x0044aba0
// name: inferred - see GetNumLocalPlayers, for all drivers of the race
int Race::GetNumPlayers() const
{
	if (g_game->IsTakingTurns())
		return 1;
	return m_players.GetCount();
}

// FUNCTION: FLATOUT 0x0044abd0
// name: inferred - loads all drivers, the file for the tires is looked up before each
void Race::LoadPlayers(RaceTrack *track, int a)
{
	if (g_bfsManager)
		g_bfsManager->ReadAhead("data/global/dynamics/tiredynamics.bed", 0);
	ClearSkidMarks();
	int count = m_players.GetCount();
	for (int i = 0; i < count; i++)
	{
		LoadingScreen *screen = m_loadingScreen;
		m_players[i]->Load(screen, false);
		if (i < count - 1 && g_bfsManager)
			g_bfsManager->ReadAhead("data/global/dynamics/tiredynamics.bed", 0);
		m_players[i]->m_car->Unk41e540(track);
		screen->EndPart();
	}
	g_unk6C0AA0 = track->m_unkD60;
}

// FUNCTION: FLATOUT 0x0044ad00
// name: inferred - handicap of the computer drivers, the track, the lines of the drivers and all cars
void Race::Load(LoadingScreen *screen, int a)
{
	m_loadingScreen = screen;
	int handicap = g_game->GetAIHandicapLevel();
	{
		LuaState lua("unnamed");
		lua.RunFile("data/scripts/handicap.bed", 0);
		LuaValue level = lua["Levels"][handicap];
		m_airborneDelay = level.GetInt("AirborneDelayMs");
		if (level["HandicapLimitDistance"].IsNil())
			m_handicapLimitDistance = 1200.0f;
		else
			m_handicapLimitDistance = level.GetFloat("HandicapLimitDistance");
		LuaValue table = level["Racing"];
		m_handicapRacing.Load(table);
		table = level["Airborne"];
		m_handicapAirborne.Load(table);
		table = level["OffTrack"];
		m_handicapOffTrack.Load(table);
	}
	screen->AddProgress(0.01f);
	RaceTrack *track = new RaceTrack(m_unk1E23C, m_unk1E240, m_unk1E244, 0, screen);
	m_unk1E248 = track;
	track->m_physics = &m_world;
	if (track->m_objects)
		m_world.SetMatrix(track->m_objects->m_unk60);
	g_driverList->Load(m_unk1E248);
	screen->AddProgress(0.02f);
	m_unk1E248->LoadCheckpoints();
	screen->AddProgress(0.02f);
	screen->EndPart();
	// The exe keeps the argument that nobody reads, so it was handed on to a function that ignores it. It does not show which one, LoadPlayers is only our choice.
	LoadPlayers(m_unk1E248, a);
	m_world.SetTrack(g_scene->m_collision);
	m_world.m_surfaces = g_scene->m_surfaces;
	track = m_unk1E248;
	if (track->m_objects)
		track->m_objects->Show(&g_scene->m_nodes, &m_world, track->m_shadowMap, track->m_collision);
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

// FUNCTION: FLATOUT 0x0044b5b0
// name: inferred - slot 4 of the vtable, everything back to the start of the race
void Race::Unk10(int a)
{
	m_queue1.Clear();
	m_queue2.Clear();
	m_unk1E25C = a;
	m_airborneTime = 0;
	m_unk1E24C = 0;
	m_unk1E260 = 0;
	m_unk1E238 = 0;
	RaceTrack *track = m_unk1E248;
	if (track->m_objects)
		track->m_objects->Reset(&m_world, track->m_shadowMap, track->m_collision);
	if (g_game->m_eventType == EVENTTYPE_STUNT)
	{
		Player *player = m_localPlayers.Begin()[g_game->m_unk30];
		if (g_game->m_gameMode == GAMEMODE_SPLITSCREEN)
			m_viewports[0].m_player = player;
		PlacePlayer(player, a);
		g_game->Unk440e40();
	}
	else
	{
		for (int i = 0; i < GetNumPlayers(); i++)
			PlacePlayer(GetPlayer(i), a);
	}
	m_unk1E1D0 = 0;
	m_unk1E254 = 0;
	g_particleRenderer.m_timeLeft = 0;
	g_particleRenderer.m_numSteps = 0;
	g_particleRenderer.m_unk20 = 0.04f;
	g_particleRenderer.m_unk24 = 1.0f;
	g_particleRenderer.m_stepTime = 0.04f;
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

// FUNCTION: FLATOUT 0x0044ba20
// name: inferred - collisions, cars and the places the sounds are heard from
void Race::UpdateSounds(int numViews, const CameraView *const *views, int time)
{
	PlayCollisionSounds(time);
	for (int i = 0; i < GetNumPlayers(); i++)
		GetPlayer(i)->m_car->Unk414220(time);
	if (numViews == 1)
	{
		const CameraView *view = views[0];
		const float *velocity = &view->m_velocity.x;
		FSOUND_3D_Listener_SetAttributes(view->m_matrix.m[3], g_useSoundVelocity ? velocity : NULL,
			view->m_matrix.m[2][0], view->m_matrix.m[2][1], view->m_matrix.m[2][2], view->m_matrix.m[1][0], view->m_matrix.m[1][1], view->m_matrix.m[1][2]);
		g_numListeners = numViews;
		g_listenerPositions[0] = *(const Vector3 *)view->m_matrix.m[3];
	}
	else
	{
		Vector3 positions[MAX_LISTENERS];
		for (int j = 0; j < numViews; j++)
			positions[j] = *(const Vector3 *)views[j]->m_matrix.m[3];
		SetListeners(positions, numViews);
	}
	int volume = g_settings.m_ingameSfxVolume * 255 / 100;
	if (g_sfxMasterVolume != volume)
	{
		g_sfxMasterVolume = volume;
		if (!g_sfxMuted)
			FSOUND_SetSFXMasterVolume(volume);
	}
	UpdateMusic();
	FSOUND_Update();
}

// FUNCTION: FLATOUT 0x0044bc20
// name: inferred - moves the drivers and the world in steps of 10 ms, every step begins with another half of the drivers
void Race::Simulate(int time, int duration, int isStarting)
{
	int mask = -1;
	if (m_unk1E1D0 == 1)
		mask = 0;
	int done = 0;
	int numPlayers = GetNumPlayers();
	while (done < duration)
	{
		int i;
		int step = duration - done;
		if (step > 10)
			step = 10;
		done += step;
		if (isStarting && time + done >= 0)
		{
			for (i = 0; i < numPlayers; i++)
				GetPlayer(i)->m_unk4A0 = 0;
		}
		for (i = 0; i < numPlayers; i++)
		{
			int isOther = (~i ^ m_unk1E1D0) & 1;
			if (GetPlayer(i)->m_car->m_unk1C70)
				GetPlayer(i)->Unk14(&m_world, isOther & mask);
		}
		for (i = 0; i < numPlayers; i++)
		{
			int isOther = (~i ^ m_unk1E1D0) & 1;
			if (GetPlayer(i)->m_car->m_unk1C70)
				GetPlayer(i)->Unk18(&m_world, isOther & mask);
		}
		for (i = 0; i < numPlayers; i++)
		{
			int isOther = (~i ^ m_unk1E1D0) & 1;
			if (GetPlayer(i)->m_car->m_unk1C70)
				GetPlayer(i)->Unk1C(&m_world, isOther & mask);
		}
		for (i = 0; i < numPlayers; i++)
		{
			int isOther = (~i ^ m_unk1E1D0) & 1;
			if (GetPlayer(i)->m_car->m_unk1C70)
				GetPlayer(i)->Unk20(&m_world, isOther & mask);
		}
		for (i = 0; i < numPlayers; i++)
		{
			if (GetPlayer(i)->m_car->m_unk1C70)
			{
				Car *car = GetPlayer(i)->m_car;
				if (car)
					car->Unk418510(&m_world, false);
			}
		}
		m_world.Step(0.01f);
		g_scene->UpdateWires();
		g_particleRenderer.Update(step);

		Car *cars[8];
		int numCars = 0;
		for (i = 0; i < numPlayers; i++)
		{
			Car *car = GetPlayer(i)->m_car;
			if (car && car->m_unk1C70)
				cars[numCars++] = car;
		}
		for (i = 0; i < numCars; i++)
			cars[i]->Unk419700();
		for (i = 0; i < numCars; i++)
			cars[i]->Unk419780();
		for (i = 0; i < numCars; i++)
			cars[i]->Unk419810(&m_world);
		for (i = 0; i < numCars; i++)
		{
			if (!cars[i]->m_unk37CC)
				cars[i]->Unk42ed00();
		}
		for (i = 0; i < numCars; i++)
		{
			if (!cars[i]->m_unk37CC)
				cars[i]->Unk42f100();
		}
		for (i = 0; i < numCars; i++)
		{
			if (!cars[i]->m_unk37CC)
				cars[i]->Unk42f190();
		}
		for (i = 0; i < numCars; i++)
		{
			if (!cars[i]->m_unk37CC)
				cars[i]->Unk42ee60();
		}
		for (i = 0; i < numCars; i++)
			cars[i]->Unk419890();
		g_raceScreens->Update(m_world.m_seconds);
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
			if (!car->m_unk3780 && car->m_body.m_contacts->m_end != car->m_body.m_contacts->m_begin)
				AddToQueue1(player);
			if (!car->m_unk3788 && car->m_unk10DC)
				AddToQueue2(player);
		}
	}

	int left = 2;
	if (!m_queue1.IsEmpty())
	{
		while (!m_queue1.IsEmpty() && left)
		{
			Player *player = m_queue1.GetFirst();
			left--;
			m_queue1.Pop();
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
			m_queue2.Pop();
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
		m_queue1.Add(player);
	else if (player->m_unk328 == 1)
		m_queue1.AddFirst(player);
	else
		m_queue1.Add(player);
	player->m_car->m_unk3780 = 1;
}

// FUNCTION: FLATOUT 0x0044c4e0
// name: inferred - see AddToQueue1
void Race::AddToQueue2(Player *player)
{
	m_queue2.Add(player);
	player->m_car->m_unk3788 = 1;
}

// FUNCTION: FLATOUT 0x0044c570
// name: inferred - slot 1 of the vtable, one frame of the race. Eight seconds after the end the cars no longer move sideways
void Race::Update(int timeStep)
{
	m_unk1E1D0++;
	if (m_unk1E1D0 >= m_unk1E1D4 && m_unk1E258)
		m_unk1E254 = 1;
	if (!m_unk1E254 && m_unk1E250 > 8000 && g_game->m_gameMode != GAMEMODE_HOST && g_game->m_gameMode != GAMEMODE_JOIN)
	{
		if (!m_unk1E238)
		{
			m_unk1E238 = 1;
			for (int i = 0, count = GetNumPlayers(); i < count; i++)
				m_unk1E1D8[i] = *(const Vector3 *)GetPlayer(i)->m_car->m_body.m_matrix.m[3];
		}
		else
		{
			for (int i = 0, count = GetNumPlayers(); i < count; i++)
			{
				RigidBody &body = GetPlayer(i)->m_car->m_body;
				Vector3 position(m_unk1E1D8[i].x, body.m_matrix.m[3][1], m_unk1E1D8[i].z);
				*(Vector3 *)body.m_matrix.m[3] = position;
				body.SetFlags(0x10);
			}
		}
	}
	int time = m_unk1E24C;
	m_unk1E24C += timeStep;
	if (m_unk1E24C >= 1000 || !m_unk1E254)
		m_unk1E260 = 0;
	int isStarting = m_unk1E254 && time <= 0 && m_unk1E24C > 0;
	m_world.SetTimeStep(10);
	for (int i = 0; i < GetNumPlayers(); i++)
		GetPlayer(i)->Unk10(time, timeStep);
	g_driverList->Unk4010b0();
	if (g_game->m_eventType != EVENTTYPE_DERBY)
	{
		// computer drivers far ahead of the player become slower, those far behind get an extra push
		int kind = 0;
		const HandicapSettings *settings = &m_handicapRacing;
		float playerDistance = GetLocalPlayer(0)->m_unk3E8;
		if (GetLocalPlayer(0)->m_unk33C)
		{
			m_airborneTime = m_airborneDelay;
			kind = 2;
		}
		m_airborneTime -= timeStep;
		if (m_airborneTime <= 0)
		{
			m_airborneTime = 0;
			if (!GetLocalPlayer(0)->m_trackPosition.m_section
				|| m_unk1E24C > 10000 && GetLocalPlayer(0)->m_car->m_body.m_speed.LengthSquared() < 3.0f)
			{
				settings = &m_handicapOffTrack;
				kind = 1;
			}
		}
		else
			settings = &m_handicapAirborne;
		for (int i = 0; i < GetNumPlayers(); i++)
		{
			Player *player = GetPlayer(i);
			if (player->m_unk328 != 4)
				continue;
			AIDriver *driver = (AIDriver *)player;
			float ahead;
			float behind;
			switch (kind)
			{
			case 1:
				ahead = driver->m_unk500[driver->m_unk66C].m_unk24[1];
				behind = driver->m_unk500[driver->m_unk66C].m_unk30[1];
				break;
			case 2:
				ahead = driver->m_unk500[driver->m_unk66C].m_unk24[2];
				behind = driver->m_unk500[driver->m_unk66C].m_unk30[2];
				break;
			default:
				ahead = driver->m_unk500[driver->m_unk66C].m_unk24[0];
				behind = driver->m_unk500[driver->m_unk66C].m_unk30[0];
				break;
			}
			float distance = driver->m_unk3E8 - playerDistance;
			int isFar = 0;
			float turbo = 0.0f;
			if (distance > m_handicapLimitDistance)
				isFar = 1;
			if (distance > settings->m_turboRangeAhead.x)
			{
				if (distance > settings->m_turboRangeAhead.y)
					turbo = ahead * settings->m_turboAdjustAhead;
				else
					turbo = (distance - settings->m_turboRangeAhead.x) * settings->m_turboAdjustAhead * ahead
						/ (settings->m_turboRangeAhead.y - settings->m_turboRangeAhead.x);
			}
			else if (distance < -settings->m_turboRangeBehind.x)
			{
				if (distance < -settings->m_turboRangeBehind.y)
					turbo = behind * settings->m_turboAdjustBehind;
				else
					turbo = (fabsf(distance) - settings->m_turboRangeBehind.x) * settings->m_turboAdjustBehind * behind
						/ (settings->m_turboRangeBehind.y - settings->m_turboRangeBehind.x);
			}
			driver->m_car->m_unk12A0 = turbo;
			if (distance > settings->m_turnRange.x)
			{
				float turn;
				if (distance > settings->m_turnRange.y)
					turn = settings->m_turnScale - 1.0f;
				else
					turn = (distance - settings->m_turnRange.x) / (settings->m_turnRange.y - settings->m_turnRange.x) * (settings->m_turnScale - 1.0f);
				turn = turn * ahead + 1.0f;
				if (isFar)
				{
					turn *= 0.5f;
					if (turn < 1.0f)
						turn = 1.0f;
				}
				driver->m_unk678 = 1.0f / turn;
			}
			else
				driver->m_unk678 = 1.0f;
			float throttle = 1.0f;
			if (!isFar && distance > settings->m_throttleRange.x)
			{
				if (distance > settings->m_throttleRange.y)
					throttle = 1.0f - ahead * settings->m_throttleReduction;
				else
					throttle = 1.0f - (distance - settings->m_throttleRange.x) / (settings->m_throttleRange.y - settings->m_throttleRange.x)
						* settings->m_throttleReduction * ahead;
			}
			float limit = driver->m_unk500[driver->m_unk66C].m_throttleLimit;
			driver->m_unk67C = ((1.0f - limit) * settings->m_throttleMax.x + limit * settings->m_throttleMax.y) * throttle;
		}
	}
	Simulate(time, timeStep, isStarting);
	UpdateQueues();
	for (int i = 0; i < GetNumPlayers(); i++)
		GetPlayer(i)->Unk28();
	UpdateParticleRandoms();
	for (int i = 0; i < GetNumPlayers(); i++)
	{
		Car *car = GetPlayer(i)->m_car;
		if (car && !car->m_unk37CC)
			car->Unk42efe0();
	}
	for (ParticleSystem **system = g_particleRenderer.m_unk4.Begin(); system != g_particleRenderer.m_unk4.End(); system++)
		(*system)->UpdateBounds();
	m_world.CallMoved();
	g_scene->m_nodes.FreeFlaggedNodes();
	if (!m_unk1E254)
		m_unk1E24C = time;
}

// FUNCTION: FLATOUT 0x0044cc60
// name: inferred - writes the names of the next players above their cars, from the farthest to the nearest
void Race::DrawNames(CameraView *view, Player *player, int maxCount, float maxDistance, float fadeDistance)
{
	Player *players[8];
	float distances[8];
	int count = 0;
	float length = g_driverList->m_length;
	for (int i = 0, numPlayers = GetNumPlayers(); i < numPlayers; i++)
	{
		Player *other = GetPlayer(i);
		if (other == player)
			continue;
		const float *place = other->m_car->m_body.m_matrix.m[3];
		const Matrix &matrix = view->m_worldMatrix;
		Vector3 offset(place[0] - matrix.m[3][0], place[1] - matrix.m[3][1], place[2] - matrix.m[3][2]);
		float depth = offset.Dot(*(const Vector3 *)matrix.m[2]);
		if (depth > view->m_nearClipping && depth < maxDistance)
		{
			float distance = other->m_trackPosition.m_unk28 - player->m_trackPosition.m_unk28;
			if (distance > length * 0.5f)
				distance -= length;
			else if (distance < length * -0.5f)
				distance += length;
			players[count] = other;
			distances[count] = distance + 50.0f;
			count++;
		}
	}
	if (!count)
		return;
	RadixSort(distances, (void **)players, count, 0);
	if (count > maxCount)
		count = maxCount;
	Matrix projection;
	view->m_volume.GetProjection(projection);
	Matrix inverse;
	const Matrix &camera = view->m_worldMatrix;
	inverse.SetInverseColumn(0, camera);
	inverse.SetInverseColumn(1, camera);
	inverse.SetInverseColumn(2, camera);
	inverse.SetLastColumn();
	Matrix transform;
	transform.SetFullProduct(inverse, projection);
	RenderDevice *device = g_renderDevice;
	device->Unk40();
	int screenWidth = device->m_width;
	int screenHeight = device->m_height;
	int x, y, width, height;
	device->GetViewport(&x, &y, &width, &height);
	float halfWidth = (float)(width >> 1);
	float halfHeight = (float)(height >> 1);
	Font *font = g_fontManager->GetFont("Ingame24");
	float scaleX = font->m_scaleX;
	float scaleY = font->m_scaleY;
	Color color = font->m_color;
	font->m_scaleX = screenWidth * (1.0f / 1024.0f);
	font->m_scaleY = screenHeight * (1.0f / 768.0f);
	unsigned int textColor = (g_palette[1] & 0xFFFFFF) | 0x60000000;
	font->m_color.m_value = textColor;
	float fade = 1.0f / (maxDistance - fadeDistance);
	while (--count >= 0)
	{
		Player *other = players[count];
		const float *place = other->m_car->m_body.m_matrix.m[3];
		Vector3 position(place[0], place[1], place[2]);
		position.y += other->m_car->m_body.m_box.m_halfSize.y + other->m_car->m_body.m_box.m_center.y;
		Vector4 point;
		point.x = position.x * transform.m[0][0] + position.y * transform.m[1][0] + position.z * transform.m[2][0] + transform.m[3][0];
		point.y = position.x * transform.m[0][1] + position.y * transform.m[1][1] + position.z * transform.m[2][1] + transform.m[3][1];
		point.z = position.x * transform.m[0][2] + position.y * transform.m[1][2] + position.z * transform.m[2][2] + transform.m[3][2];
		point.w = position.x * transform.m[0][3] + position.y * transform.m[1][3] + position.z * transform.m[2][3] + transform.m[3][3];
		if (point.z > 0.0f && point.w < maxDistance)
		{
			textColor &= 0xFFFFFF;
			if (point.w > fadeDistance)
				textColor |= (unsigned int)((maxDistance - point.w) * fade * 96.0f) << 24;
			else
				textColor |= 0x60000000;
			font->m_color.m_value = textColor;
			float scale = 1.0f / point.w;
			float textX = (point.x * scale + 1.0f) * halfWidth + x;
			float textY = (1.0f - point.y * scale) * halfHeight + y;
			float textWidth = 0.0f;
			float textHeight = 0.0f;
			const wchar_t *name = other->m_name.c_str();
			font->GetTextSize(name, &textWidth, &textHeight, 0);
			font->Draw(textX - textWidth * 0.5f, textY - textHeight * 1.25f, 0, 0, name);
		}
	}
	font->m_scaleX = scaleX;
	font->m_scaleY = scaleY;
	font->m_color = color;
	device->Unk44();
}

// FUNCTION: FLATOUT 0x0044d260
// name: inferred - calls the function that the copy protection registered, otherwise the plain one
int Unk44D260(int a, int b)
{
	if (g_unk690728.m_object.IsRegistered())
	{
		ProtectedFunction function = g_unk690728.m_object.m_function;
		__int64 context = g_unk690728.m_object.m_context;
		Arguments44D260 arguments(&a, &b);
		return function(context, (__int64)&arguments);
	}
	return Unk4D0190(a, b);
}

unsigned int g_unk695908[4] = { 0x234C517D, 0x73C6FCBD, 0xE697B0FD, 0x4532063D };	// 0x00695908
unsigned int g_unk695918[4] = { 0x3FE819FD, 0x77CABE3D, 0xE237AA7D, 0x4DB204BD };	// 0x00695918
// FUNCTION: FLATOUT 0x0044d2d0
// name: inferred - packs both arguments for the protection
// evidence: inline assembly - stores esp itself, not the address of a variable, which would take a lea, right behind a 0 in the same place
Arguments44D260::Arguments44D260(int *a, int *b)
{
	unsigned int place = 0;
	__asm
	{
		mov place, esp
	}
	PackArguments(m_unk0, g_unk695908, g_unk695918, 0x5CAC1AC1, 0x5CAC1AC5, 0x1C80528E, a, b, place);
}

// FUNCTION: FLATOUT 0x0044d360
// name: inferred - calls the function that the copy protection registered, otherwise the plain one
int Unk44D360(int a, int b)
{
	if (g_unk68D098.m_object.IsRegistered())
	{
		ProtectedFunction function = g_unk68D098.m_object.m_function;
		__int64 context = g_unk68D098.m_object.m_context;
		Arguments44D360 arguments(&a, &b);
		return function(context, (__int64)&arguments);
	}
	return Unk4C4D70(a, b);
}

// FUNCTION: FLATOUT 0x0044d3d0
// name: inferred - calls the function that the copy protection registered, otherwise the plain one
int Unk44D3D0(int a, int b)
{
	if (g_unk690728.m_object.IsRegistered())
	{
		ProtectedFunction function = g_unk690728.m_object.m_function;
		__int64 context = g_unk690728.m_object.m_context;
		Arguments44D3D0 arguments(&a, &b);
		return function(context, (__int64)&arguments);
	}
	return Unk44D5E0(a, b);
}

// FUNCTION: FLATOUT 0x0044d440
// name: inferred - calls the function that the copy protection registered, otherwise the plain one
int Unk44D440(int a, int b)
{
	if (g_unk690728.m_object.IsRegistered())
	{
		ProtectedFunction function = g_unk690728.m_object.m_function;
		__int64 context = g_unk690728.m_object.m_context;
		Arguments44D440 arguments(&a, &b);
		return function(context, (__int64)&arguments);
	}
	return Unk4D0790(a, b);
}

unsigned int g_unk6958C8[4] = { 0x13095BBD, 0x2F6C943D, 0xDC34D13D, 0x1514873D };	// 0x006958c8
unsigned int g_unk6958D8[4] = { 0x4F2D133D, 0x3FE896BD, 0x88B899BD, 0x45B497BD };	// 0x006958d8
// FUNCTION: FLATOUT 0x0044d550
// name: inferred - packs both arguments for the protection
// evidence: inline assembly - stores esp itself, not the address of a variable, which would take a lea, right behind a 0 in the same place
Arguments44D3D0::Arguments44D3D0(int *a, int *b)
{
	unsigned int place = 0;
	__asm
	{
		mov place, esp
	}
	PackArguments(m_unk0, g_unk6958C8, g_unk6958D8, 0x5CAC1AC1, 0x5CAC1AC5, 0x48A04002, a, b, place);
}
