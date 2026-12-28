// A driver in the race, human or computer.
// File name: inferred (functions 0x447680..0x44a5f0).
#include "Car.h"
#include "Controller.h"
#include "DriverList.h"
#include "FloatToInt.h"
#include "ForceFeedback.h"
#include "Game.h"
#include "Camera.h"
#include "LoadingScreen.h"
#include "NetworkPlayer.h"
#include "Player.h"
#include "Protection.h"
#include "Race.h"
#include "RaceLoop.h"
#include "Scoring.h"
#include "VectorTools.h"

float g_unk6B0EC8;
float g_unk6B0ECC;
float g_unk6B0ED0;
float g_unk6B0ED4;
float g_unk6B0ED8;

// FUNCTION: FLATOUT 0x00447680
// name: inferred - constructor, stores the vtable 0x660598
Player::Player(int index) : m_unk36C(0xFFF0BDC1)
{
	m_sessionPlayer = NULL;
	m_unk4B8 = 0.0f;
	Unk4478a0();
	m_index = index;
	m_unk328 = 1;
}

// FUNCTION: FLATOUT 0x00447770
// name: inferred - destructor
// INSTANCE: FLATOUT 0x00447750 ??_GPlayer@@UAEPAXI@Z
Player::~Player()
{
	delete m_car;
}

// FUNCTION: FLATOUT 0x004478a0
// name: inferred - sets most members to 0, called by the constructor
void Player::Unk4478a0()
{
	m_unk2D0 = 0;
	m_unk2D4 = 1;
	m_unk328 = 0;
	m_index = 0;
	m_car = NULL;
	m_unk2C4 = 0;
	m_unk2C8 = 0;
	m_unk2B4 = 1;
	m_unk2B8 = 0;
	m_unk2BC = 0;
	m_unk320 = 1;
	m_unk31C = 0;
	m_digitalSteering = 0;
	m_digitalThrottle = 0;
	m_digitalBrake = 0;
	m_unk470 = 0;
	m_unk4A0 = 0;
	Unk449c40();
	m_unk32C = 1;
	m_unk2B0 = 0;
	m_unk338 = 0;
	m_unk33C = 0;
	m_unk340 = 0;
	m_trackPosition.m_section = NULL;
	m_trackPosition.m_unk4 = 0;
	m_trackPosition.m_unk8 = NULL;
	m_trackPosition.m_unk30 = 0;
	m_unk348 = 0;
	m_unk34C = 0;
	m_unk374 = 0;
	m_unk378 = 0;
	m_unk37C = 0.0f;
	m_unk384 = 0;
	m_unk334 = 0;
	m_unk20 = NULL;
	m_unk24 = NULL;
	m_unk2CC = false;
	m_unk2CD = false;
	m_unk330 = 0;
	m_unk4C0 = 0.0f;
}

// FUNCTION: FLATOUT 0x004479a0
// name: inferred - makes the car, its sounds, the pictures of the player and the cameras
void Player::Load(LoadingScreen *screen, bool a)
{
	if (m_car)
		return;
	int flags = 0;
	if (m_unk328 == 1)
	{
		flags = 1;
		if (!m_unk2C8)
			m_unk2C8 = 1;
	}
	if (!a)
		flags |= 0x40;
	if (m_unk2BC)
		flags |= 0x10;
	m_car = new Car(this, flags, screen);
	m_car->m_player = this;
	m_car->m_unk37B1 = m_unk2CD;
	m_car->m_unk37B0 = m_unk2CC;
	m_car->Load(screen);
	m_car->LoadSounds();
	if (screen)
		screen->AddProgress(0.05f);
	LoadPictures();
	if (screen)
		screen->AddProgress(0.05f);
	m_unk34C = 0;
	m_unk470 = 0;
	m_analogSteering = 0.0f;
	m_unk484 = 0.0f;
	m_steerLeft = 0;
	m_steerRight = 0;
	m_throttleKey = 0;
	m_brakeKey = 0;
	m_unk464 = 0;
	m_unk468 = 0;
	g_raceScreens->LoadCameras(this);
	if (screen)
		screen->AddProgress(0.1f);
	if (m_unk320)
		m_carMessage = new CarMessageBuffer;
	else
		m_carMessage = NULL;
}

// FUNCTION: FLATOUT 0x00447b20
// name: inferred - gives back the car, the parts and the pictures; the destructor of the race calls it for every driver
void Player::Free()
{
	delete m_car;
	m_car = NULL;
	for (int i = 0; i < m_cameras.GetCount(); i++)
		delete m_cameras[i];
	FreePictures();
	if (m_unk320)
		delete m_carMessage;
}

// FUNCTION: FLATOUT 0x00447ba0
// name: inferred - position, directions, speed and its change for the driver, all without height.
// The original has inline assembly for the turned vector, written in C++, stays OPEN
void Player::Unk447ba0()
{
	Vector3 position = *(const Vector3 *)m_car->m_body.m_matrix.m[3];
	position.y = 0.0f;
	m_motion.m_position = position;

	const Matrix &matrix = m_car->m_body.m_matrix;
	Vector3 direction;
	direction.x = matrix.m[2][0];
	float height = fabsf(matrix.m[2][1]);
	direction.z = matrix.m[2][2];
	if (height >= 0.99f)
	{
		// the car stands on its nose or its tail
		if (IsNegative(matrix.m[2][1]))
		{
			direction.x = matrix.m[1][0];
			direction.z = matrix.m[1][2];
		}
		else
		{
			direction.x = -matrix.m[1][0];
			direction.z = -matrix.m[1][2];
		}
	}
	direction.y = 0.0f;
	float scale = 1.0f / sqrtf(direction.x * direction.x + direction.z * direction.z);
	direction *= scale;
	m_motion.m_unkC = direction;
	m_motion.m_unk18.x = direction.z;
	m_motion.m_unk18.y = 0.0f;
	m_motion.m_unk18.z = -direction.x;

	Vector3 speed = m_car->m_body.m_speed;
	Vector3 change = speed - m_motion.m_unk3C;
	change *= 75.0f;
	m_motion.m_unk48 *= 0.25f;
	m_motion.m_unk48 += change;
	m_motion.m_unk3C = speed;
	speed.y = 0.0f;
	m_motion.m_unk54 = speed.Length();
	if (m_motion.m_unk54 > 1.0f)
	{
		m_motion.m_unk24 = speed;
		Normalize(m_motion.m_unk24);
	}
	else
		m_motion.m_unk24 = m_motion.m_unkC;

	if (height >= 0.99f)
		m_motion.m_unk30 = m_motion.m_unkC;
	else
	{
		const Matrix &left = m_car->m_wheels[0].m_matrix;
		const Matrix &right = m_car->m_wheels[1].m_matrix;
		Vector3 sum;
		sum.x = right.m[2][0] + left.m[2][0];
		sum.y = 0.0f;
		sum.z = right.m[2][2] + left.m[2][2];
		Vector3 front;
		Rotate(front, sum, matrix);
		front.y = 0.0f;
		scale = 1.0f / sqrtf(front.x * front.x + front.z * front.z);
		front *= scale;
		m_motion.m_unk30 = front;
	}
}

// FUNCTION: FLATOUT 0x00447f30
// name: inferred - counts a checkpoint when the car changes to the other side of its plane, and a lap after all of them
void Player::Unk447f30()
{
	RaceTrack *track = m_car->m_track;
	int count = track->m_numCheckpoints;
	const RaceCheckpoint &checkpoint = track->m_checkpoints[m_unk444 % count];
	const float *place = m_car->m_body.m_matrix.m[3];
	Vector3 point(place[0], 0.0f, place[2]);
	if (checkpoint.Contains(point))
	{
		float side = checkpoint.GetSide(point);
		if (fabsf(side) < 3.0f)
		{
			if (m_unk44C && side * m_unk450 <= 0.001f)
			{
				m_unk444++;
				m_unk448 = m_unk444 / count;
			}
			m_unk450 = side;
			m_unk44C = 1;
		}
	}
	else
	{
		m_unk44C = 0;
		m_unk450 = 1.0e9f;
	}
}

// FUNCTION: FLATOUT 0x00448050
// name: inferred - looks for the section of the car and writes where the car lies in it and on the track.
// The original has inline assembly for the moved point, written in C++, stays OPEN
void Player::Unk448050()
{
	Unk447f30();
	RaceTrack *track = m_car->m_track;
	if (m_unk444 != m_trackPosition.m_unk30)
	{
		m_trackPosition.m_unk30 = m_unk444;
		if (!m_trackPosition.m_section)
		{
			int numCheckpoints = track->m_numCheckpoints;
			int checkpoint = m_unk444 - 1;
			if (checkpoint < 0)
				checkpoint = numCheckpoints - 1;
			TrackSection *last = g_driverList->GetSection(track->m_checkpoints[checkpoint % numCheckpoints].m_unk38);
			while (!last->m_canReset)
				last = last->m_previous;
			m_trackPosition.m_unk8 = last;
		}
	}

	const Vector3 &position = *(const Vector3 *)m_car->m_body.m_matrix.m[3];
	TrackSection *start = m_trackPosition.m_section ? m_trackPosition.m_section : m_trackPosition.m_unk8;
	TrackSection *section = g_driverList->FindSection(position, start, 50.0f);
	if (section != m_trackPosition.m_section)
	{
		m_trackPosition.m_unk4 = m_trackPosition.m_section;
		m_trackPosition.m_section = section;
		if (section)
			m_trackPosition.m_unk8 = section;
		m_trackPosition.m_unk2C = 0;
	}
	if (!section)
	{
		m_trackPosition.m_unk34 = 0.0f;
		m_trackPosition.m_unk20 = 0.0f;
		m_trackPosition.m_unk1C = 0.0f;
		m_trackPosition.m_unk2C = 0;
		return;
	}

	Vector3 a = position - section->m_left;
	Vector3 b = position - section->m_next->m_right;
	float front = a.Dot(section->m_unk20);
	float back = -b.Dot(section->m_next->m_unk20);
	m_trackPosition.m_unk10 = front / (front + back);
	float left = a.Dot(section->m_unk8);
	float right = b.Dot(section->m_unk14);
	m_trackPosition.m_side = left / (left + right);

	m_trackPosition.m_unk24 = m_trackPosition.m_unk10 * section->m_length;
	m_trackPosition.m_unk28 = m_unk1C = m_trackPosition.m_unk24 + section->m_distance;
	float distance = m_unk1C - track->m_checkpoints[track->m_numCheckpoints - 1].m_distance;
	m_unk3E8 = distance;
	float length = g_driverList->m_length;
	if (distance > length)
		m_unk3E8 = distance - length;
	else if (distance < 0.0f)
		m_unk3E8 = distance + length;
	m_unk3E8 += m_unk448 * length;

	const Car *car = m_car;
	const Matrix &matrix = car->m_body.m_matrix;
	const CenterBox &box = car->m_body.m_box;
	Vector3 center;
	TransformPoint(center, box.m_center, matrix);

	// the end of the car at the left border
	float extent = -(fabsf(section->m_unk8.Dot(*(const Vector3 *)matrix.m[2])) * box.m_halfSize.z + fabsf(section->m_unk8.Dot(*(const Vector3 *)matrix.m[0])) * box.m_halfSize.x);
	Vector3 end(extent * section->m_unk8.x + center.x, 0.0f, extent * section->m_unk8.z + center.z);
	a = end;
	a -= section->m_left;
	b = end;
	b -= section->m_next->m_right;
	left = a.Dot(section->m_unk8);
	if (left > 0.0f)
	{
		right = b.Dot(section->m_unk14);
		m_trackPosition.m_unk14 = left / (left + right);
	}
	else
		m_trackPosition.m_unk14 = 0.0f;

	// and the one at the right border
	extent = -(fabsf(section->m_unk14.Dot(*(const Vector3 *)matrix.m[2])) * box.m_halfSize.z + fabsf(section->m_unk14.Dot(*(const Vector3 *)matrix.m[0])) * box.m_halfSize.x);
	end = Vector3(extent * section->m_unk14.x + center.x, 0.0f, extent * section->m_unk14.z + center.z);
	a = end;
	a -= section->m_left;
	b = end;
	b -= section->m_next->m_right;
	right = b.Dot(section->m_unk14);
	if (right > 0.0f)
	{
		left = a.Dot(section->m_unk8);
		m_trackPosition.m_unk18 = left / (left + right);
	}
	else
		m_trackPosition.m_unk18 = 1.0f;

	float along = (position - section->m_unk44).Dot(section->m_unk50);
	if (along < 0.0f)
		along = 0.0f;
	else if (along > section->m_length)
		along = section->m_length;
	Vector3 line = section->GetLinePoint(along / section->m_length);
	m_trackPosition.m_unk34 = (position - line).Dot(section->m_unk5C);
	m_unk3E0 = section->m_unk50.Dot(m_car->m_body.m_speed);
	m_unk3E4 = section->m_unk5C.Dot(m_car->m_body.m_speed);
	m_trackPosition.m_unk1C = (position - section->m_left).Dot(section->m_unk8);
	m_trackPosition.m_unk20 = (position - section->m_right).Dot(section->m_unk14);
}

// FUNCTION: FLATOUT 0x00448600
// name: inferred - slot 4 of the vtable, reads the controller of the player: axes first, buttons when the axis is in the middle
// When the copy protection has failed (0x44a6d0), the cars 9 and 15 only steer to one side after two minutes.
void Player::Unk10(int a, int b)
{
	Car *car = m_car;
	if (!car->m_unk1C70)
		return;
	m_unk36C = a;
	m_unk370 = b;
	if (m_unk304)
		m_unk308 += b;
	if (m_unk34C)
		m_unk350 += b;
	if (!m_unk33C && car->m_ragdoll.m_isSimulated)
	{
		m_unk33C = 1;
		m_unk340 = 0;
	}
	if (car->m_recorderState == RECORDER_PLAY)
	{
		car->Unk418120(a, b);
		return;
	}
	m_shift = 0;
	if (g_race && g_race->m_unk1E254 && !m_unk334 && g_game->m_eventType != EVENTTYPE_STUNT && g_race->m_unk1E24C > 100
		&& m_unk2B0->IsMenuButtonPressed(10))
	{
		if (g_game->m_eventType == EVENTTYPE_DERBY)
		{
			if (!m_unk33C && m_unk344 > 5000)
				Unk34(0);
		}
		else if (m_unk34C || m_unk340 > 2000 || car->m_body.m_speed.x * car->m_body.m_speed.x + car->m_body.m_speed.y * car->m_body.m_speed.y
			+ car->m_body.m_speed.z * car->m_body.m_speed.z < 7.7f && !m_unk33C)
			Unk34(0);
	}
	if (m_unk33C)
	{
		m_unk340 += b;
		m_steerLeft = 0;
		m_steerRight = 0;
		m_throttleKey = 0;
		m_brakeKey = 0;
		m_unk464 = 0;
		m_unk468 = 0;
		m_throttle = 0.0f;
		m_brake = 0.0f;
		m_analogSteering = 0.0f;
		m_car->Unk418120(a, b);
		return;
	}
	if (m_unk334)
	{
		Unk449c40();
		m_car->Unk418120(a, b);
		return;
	}
	car = m_car;
	if (!car)
		return;

	Controller *controller = m_unk2B0;
	float value;
	float steering = 0.0f;
	float throttle = 0.0f;
	float brake = 0.0f;
	if (controller->GetAxis(0, &value))
		steering = value;
	if (controller->GetAxis(1, &value))
		throttle = value;
	if (controller->GetAxis(2, &value))
		brake = value;
	if (steering != 0.0f)
	{
		m_digitalSteering = 0;
		m_analogSteering = steering;
	}
	else if (!m_digitalSteering && !controller->IsMenuButtonDown(0) && !controller->IsMenuButtonDown(1))
		m_analogSteering = 0.0f;
	else
	{
		if (Unk44A6D0(0xA9C8C681, 0xA9C8C681) && (m_unk2C4 == 15 || m_unk2C4 == 9) && a > 120000)
		{
			m_steerLeft = controller->IsMenuButtonDown(0) || controller->IsMenuButtonDown(1);
			m_steerRight = 0;
		}
		else
		{
			m_steerLeft = controller->IsMenuButtonDown(0);
			m_steerRight = controller->IsMenuButtonDown(1);
		}
		m_digitalSteering = 1;
	}
	if (throttle != 0.0f)
	{
		m_digitalThrottle = 0;
		m_throttle = throttle;
	}
	else if (!m_digitalThrottle && !controller->IsMenuButtonDown(2))
		m_throttle = 0.0f;
	else
	{
		m_throttleKey = controller->IsMenuButtonDown(2);
		m_digitalThrottle = 1;
	}
	if (brake != 0.0f)
	{
		m_digitalBrake = 0;
		m_brake = brake;
	}
	else if (!m_digitalBrake && !controller->IsMenuButtonDown(3))
		m_brake = 0.0f;
	else
	{
		m_brakeKey = controller->IsMenuButtonDown(3);
		m_digitalBrake = 1;
	}
	m_unk464 = controller->IsMenuButtonDown(4);
	if (a > -100 && controller->IsMenuButtonDown(8) && g_game->m_eventType != EVENTTYPE_STUNT && g_game->m_subEventType != SUBEVENTTYPE_RACE_TIMETRIAL)
		m_unk470 = 1;
	else if (m_unk470)
	{
		m_unk470 = 0;
		m_unk304 = 0;
	}
	if (controller->Unk1C())
	{
		m_unk2B8 = 0;
		if (controller->IsMenuButtonPressed(5))
			m_shift--;
		if (controller->IsMenuButtonPressed(6))
			m_shift++;
	}
	else
		m_unk2B8 = 1;
	m_unk468 = m_unk470;
	if (controller->IsMenuButtonDown(7))
	{
		m_unk378 = m_unk374 == 0;
		m_unk374 = 1;
	}
	else
	{
		m_unk378 = m_unk374 == 1;
		m_unk374 = 0;
	}
	if (g_game->m_eventType == EVENTTYPE_STUNT)
	{
		if (controller->IsMenuButtonDown(8) && g_race->m_unk1E24C > 0)
		{
			if (!m_unk384)
			{
				m_unk384 = 1;
				m_unk388 = 0;
				m_unk380 = 0;
				m_unk37C = 0.0f;
			}
			else
			{
				m_unk380 += b;
				int held = m_unk380;
				if (held > 800)
				{
					if (held < 1200)
						m_unk37C = 1.0f - (held - 800) * (1.0f / 400.0f);
					else
						m_unk37C = 0.0f;
				}
				else
					m_unk37C = held * (1.0f / 800.0f);
			}
		}
		else if (m_unk384 && !m_unk388)
		{
			m_unk388 = 1;
			if (g_game->m_subEventType == SUBEVENTTYPE_STUNT_HIGHJUMP)
				car->Unk4150f0(m_unk37C * 10.0f - 3.0f + 5.0f, 62.831856f);
			else
			{
				float less = m_unk37C > 0.6f ? m_unk37C * 4.0f : 0.0f;
				car->Unk4150f0(8.0f - less, m_unk37C * 1.5707964f);
			}
		}
		else
			m_unk37C = 0.0f;
	}
	car->Unk418120(a, b);
}

// FUNCTION: FLATOUT 0x00448c90
// name: inferred - slot 5 of the vtable
void Player::Unk14(PhysicsWorld *world, int b)
{
	if (!m_car)
		return;
	Unk447ba0();
	Unk448050();
	m_unk348 = 0;
	TrackSection *section = m_trackPosition.m_section;
	if (section)
	{
		TrackSection *previous = m_trackPosition.m_unk4;
		if (previous && (section->m_unk98 == previous->m_unk98 - 1 || previous->m_unk98 == 0 && section->m_unk98 == g_driverList->m_numSections - 1))
		{
			if (section->m_unk20.Dot(m_motion.m_unkC) < 0.0f)
				m_unk348 = 1;
		}
	}
	if (!m_unk34C)
	{
		if (!g_race->m_unk1E248->m_map->Contains(*(const Vector3 *)m_car->m_body.m_matrix.m[3]))
		{
			TrackSection *last = m_trackPosition.m_unk8;
			m_unk34C = 1;
			m_unk350 = 0;
			if (last)
			{
				m_unk360 = last->m_unk44;
				RaceTrack *track = m_car->m_track;
				int checkpoint = g_scoringManager->m_scoring->GetResult(m_index)->GetNumLaps() % track->m_numCheckpoints;
				m_unk354 = last->m_unk98;
				m_unk358 = track->m_checkpoints[checkpoint].m_unk38;
				if (m_unk358 == m_unk354)
					m_unk354--;
				m_unk358--;
				if (m_unk354 < 0)
					m_unk354 = g_driverList->m_numSections - 1;
				if (m_unk358 < 0)
					m_unk358 = g_driverList->m_numSections - 1;
			}
		}
	}
	else if (section)
	{
		int number = section->m_unk98;
		if (m_unk358 > m_unk354)
		{
			if (number >= m_unk354 && number <= m_unk358)
				m_unk34C = 0;
		}
		else if (number >= m_unk354 || number <= m_unk358)
			m_unk34C = 0;
	}
	Unk4(world->m_seconds);
	int time = world->m_milliseconds;
	if (m_unk34C || m_unk348 && g_game->m_eventType == EVENTTYPE_RACE ||
		m_unk33C && m_unk340 >= 2000 && g_game->m_eventType == EVENTTYPE_RACE || m_unk344 >= 5000)
	{
		m_unk35C += time;
		if (m_unk35C > 1000)
			m_unk35C = 1000;
	}
	else if (m_unk35C > 0)
	{
		m_unk35C -= time;
		if (m_unk35C < 0)
			m_unk35C = 0;
	}
	if (g_game->m_eventType == EVENTTYPE_DERBY && g_race->m_unk1E24C > 0)
	{
		if (m_car->m_body.m_speed.LengthSquared() < 4.0f)
			m_unk344 += time;
		else
			m_unk344 = 0;
	}
}

// FUNCTION: FLATOUT 0x00448f90
// name: inferred - adds a part of the nitro maximum to the nitro of the car
void Player::AddNitro(float amount)
{
	Car *car = m_car;
	float highest = car->m_performance.m_engine.m_maxNitro;
	amount = amount * highest + car->m_performance.m_engine.m_nitro;
	if (amount > highest)
		car->m_performance.m_engine.m_nitro = highest;
	else if (amount < 0.0f)
		car->m_performance.m_engine.m_nitro = 0.0f;
	else
		car->m_performance.m_engine.m_nitro = amount;
}

// FUNCTION: FLATOUT 0x00448f70
// name: inferred - slot 9 of the vtable
void Player::Unk24(PhysicsWorld *world)
{
	if (m_car)
		m_car->Unk419920(world, false);
}

// FUNCTION: FLATOUT 0x00448ff0
// name: inferred - slot 10 of the vtable, updates the car and gives the driver the nitro for what the car has hit
void Player::Unk28()
{
	if (!m_car->m_unk1C70)
		return;
	if (m_unk33C && m_unk340 > 7000 && g_game->m_eventType != EVENTTYPE_STUNT && g_game->m_eventType != EVENTTYPE_DERBY)
	{
		m_unk33C = 0;
		Unk34(0);
	}
	Car *car = m_car;
	if (car)
		car->Unk418290();
	if (g_game->m_subEventType == SUBEVENTTYPE_RACE_TIMETRIAL || g_game->m_eventType == EVENTTYPE_DERBY || g_game->m_eventType == EVENTTYPE_STUNT)
	{
		car->m_performance.m_engine.m_nitro = 0.0f;
		m_unk310 = 0.0f;
		m_unk314 = 0.0f;
		return;
	}
	Engine &engine = car->m_performance.m_engine;
	if (!car->m_ragdoll.m_isSimulated)
	{
		float amount = 0.0f;
		for (int i = 0; i < 10; i++)
			amount += car->m_unk0[i] * g_smashNitro[i];
		m_smashNitroChange = amount - m_smashNitro;
		m_smashNitro = amount;
		float received = m_smashNitroChange;
		float hits = 0.0f;
		for (int j = 0; j < 8; j++)
		{
			if (j != m_index - 1)
			{
				hits += car->m_hits[j].m_nitro;
				car->m_hits[j].m_nitro = 0.0f;
			}
		}
		float highest = engine.m_maxNitro;
		float nitro = (received + hits) * highest + engine.m_nitro;
		if (nitro > highest)
			nitro = highest;
		else if (nitro < 0.0f)
			nitro = 0.0f;
		engine.m_nitro = nitro;
	}
	m_unk310 = engine.m_nitro / engine.m_maxNitro;
	float change = m_unk310 - m_unk314;
	if (fabsf(change) < 0.01f)
		m_unk314 = m_unk310;
	else
	{
		float speed = m_unk370 * 0.01f;
		m_unk314 += speed * change;
	}
	if (m_unk314 > 0.02f)
		m_unk304 = 1;
	else
		m_unk304 = 0;
	if (m_unk304 && m_unk308 > 400)
		m_unk308 = 0;
	if (m_unk470)
		m_unk314 = m_unk310;
}

// FUNCTION: FLATOUT 0x00449280
// name: inferred - slot 13 of the vtable: puts the car back on the track, 40 m away from the others and where nothing is in the way, or to its start place.
// The game mode that the exe reads and does not use comes from GetNumPlayers: the event is no stunt here, so half of its question falls away
int Player::Unk34(int a)
{
	TrackSection *section = m_trackPosition.m_unk8;
	if (g_game->m_eventType == EVENTTYPE_STUNT)
		return 1;
	if (m_unk34C)
		section = g_driverList->FindSectionNear(m_unk360, NULL);
	if (section)
	{
		Player *others[8];
		float distances[8];
		int numOthers = 0;
		Race *race = g_race;
		int numPlayers = race->GetNumPlayers();
		for (int i = 0; i < numPlayers; i++)
		{
			Player *player = race->GetPlayer(i);
			if (player != this && player->m_trackPosition.m_section)
			{
				others[numOthers] = player;
				distances[numOthers] = player->m_trackPosition.m_unk28;
				numOthers++;
			}
		}
		float length = g_driverList->m_length;
		float halfLength = length * 0.5f;
		Vector3 halfSize = m_car->m_body.m_box.m_halfSize;
		Vector3 center = m_car->m_body.m_box.m_center;
		halfSize.x += 0.75f;
		halfSize.y += 3.5f;
		halfSize.z += 0.75f;
		CenterBox box;
		box.m_center = center;
		box.m_halfSize = halfSize;
		int numTries = 5;
		for (;;)
		{
			while (!section->m_canReset)
				section = section->m_previous;
			float start = section->m_distance;
			int other = -1;
			for (int i = 0; i < numOthers; i++)
			{
				float distance = start - distances[i];
				if (distance > halfLength)
					distance -= length;
				if (distance < -halfLength)
					distance += length;
				if (distance < 40.0f && distance > -10.0f)
				{
					other = i;
					break;
				}
			}
			if (other != -1)
			{
				section = others[other]->m_trackPosition.m_section->m_previous;
				if (other != numOthers - 1)
				{
					others[other] = others[numOthers - 1];
					distances[other] = distances[numOthers - 1];
				}
				numOthers--;
				continue;
			}
			int occupied = 0;
			if (numTries)
			{
				Vector3 place;
				place.SetScaledSum(section->m_unk50, 0.2f, section->m_unk44);
				Vector3 point = place;
				place.y = GetGroundHeight(point) + 0.4f;
				Matrix matrix;
				matrix.SetIdentity();
				*(Vector3 *)matrix.m[2] = section->m_unk50;
				matrix.m[0][0] = matrix.m[2][2];
				matrix.m[0][2] = -matrix.m[2][0];
				SetCross(*(Vector3 *)matrix.m[1], *(const Vector3 *)matrix.m[2], *(const Vector3 *)matrix.m[0]);
				matrix.SetPosition(place);
				if (g_scene->m_physics->IsOccupied(box, matrix, 29, m_car->m_body.m_shape.m_group))
					occupied = 1;
				numTries--;
			}
			if (!occupied)
				break;
			section = section->m_previous;
		}

		Vector3 position;
		position.SetScaledSum(section->m_unk50, 0.2f, section->m_unk44);
		Vector3 point = position;
		position.y = GetGroundHeight(point) + 0.5f;
		Matrix matrix;
		matrix.SetIdentity();
		*(Vector3 *)matrix.m[2] = section->m_unk50;
		matrix.m[0][0] = matrix.m[2][2];
		matrix.m[0][2] = -matrix.m[2][0];
		SetCross(*(Vector3 *)matrix.m[1], *(const Vector3 *)matrix.m[2], *(const Vector3 *)matrix.m[0]);
		m_car->Unk41ab90(position, matrix);
		m_trackPosition.m_section = section;
	}
	else
	{
		m_car->Unk41ab90(m_car->m_track->m_startPlaces[m_unk32C - 1].m_position, m_car->m_track->m_startPlaces[m_unk32C - 1].m_matrix);
	}
	m_unk388 = 0;
	m_unk384 = 0;
	m_unk34C = 0;
	m_unk348 = 0;
	m_unk33C = 0;
	m_unk340 = 0;
	m_unk344 = 0;
	m_unk35C = 0;
	m_unk4C0 = 0.0f;
	return 1;
}

// FUNCTION: FLATOUT 0x00449920
// name: inferred - slot 3 of the vtable, the driver starts again
void Player::UnkC()
{
	m_car->Reset();
	m_car->m_throttle = 0.0f;
	m_car->SetBrake(1.0f);
	m_car->m_unk12B4 = 0.0f;
	m_car->m_steering = 0.0f;
	m_car->m_unk12B0 = 0.0f;
	Unk449c40();
	m_unk35C = 0;
	m_unk374 = 0;
	m_unk378 = 0;
	m_unk348 = 0;
	m_unk34C = 0;
	m_unk33C = 0;
	m_unk340 = 0;
	m_unk344 = 0;
	m_unk338 = 0;
	m_trackPosition.m_section = NULL;
	m_trackPosition.m_unk4 = 0;
	m_trackPosition.m_unk8 = NULL;
	m_trackPosition.m_unk2C = 0;
	m_trackPosition.m_unk30 = 0;
	m_unk3E8 = 0.0f;
	m_trackPosition.m_unk28 = 0.0f;
	m_motion.m_unk3C.Clear();
	m_motion.m_unk48.Clear();
	m_unk44C = 0;
	m_unk448 = 0;
	m_unk444 = 0;
	m_unk450 = 1e9f;
	m_unk470 = 0;
	m_unk304 = 0;
	m_unk384 = 0;
	m_unk388 = 0;
	m_unk310 = 0.0f;
	m_unk314 = 0.0f;
	m_smashNitro = 0.0f;
	m_unk37C = 0.0f;
	m_unk318 = 0;
	m_unk4C0 = 0.0f;
	m_unk330 = 0;
}

// FUNCTION: FLATOUT 0x00449a50
// name: inferred - slot 2 of the vtable, the same before a race with the parts of the things that can be smashed
void Player::Unk8()
{
	m_car->Reset();
	m_car->m_throttle = 0.0f;
	m_car->SetBrake(1.0f);
	m_car->m_unk12B4 = 0.0f;
	m_car->m_steering = 0.0f;
	m_car->m_unk12B0 = 0.0f;
	Unk449c40();
	int count = 0;
	for (int i = 0; i < 10; i++)
		count += g_smashObjects[i];
	int total = (int)(count * 0.75f);
	m_unk35C = 0;
	m_unk374 = 0;
	m_unk378 = 0;
	m_unk348 = 0;
	m_unk34C = 0;
	m_unk33C = 0;
	m_unk340 = 0;
	m_unk338 = 0;
	m_trackPosition.m_section = NULL;
	m_trackPosition.m_unk4 = 0;
	m_trackPosition.m_unk8 = NULL;
	m_trackPosition.m_unk2C = 0;
	m_trackPosition.m_unk30 = 0;
	m_motion.m_unk3C.Clear();
	m_motion.m_unk48.Clear();
	m_unk470 = 0;
	m_unk304 = 0;
	m_unk384 = 0;
	m_unk388 = 0;
	m_unk310 = 0.0f;
	m_unk314 = 0.0f;
	m_smashNitro = 0.0f;
	m_unk318 = 0;
	m_unk2E0 = total;
	m_unk2E8 = 0;
	m_unk2EC[0] = (float)(m_unk2E0 / 10);
	m_unk2EC[1] = (float)(m_unk2E0 / 5);
	m_unk2EC[2] = (float)(m_unk2E0 / 2);
	m_unk2EC[3] = (float)m_unk2E0;
	m_unk2EC[4] = (float)m_unk2E0;
	m_unk4C0 = 0.0f;
	m_unk330 = 0;
	m_unk300 = 1;
	m_unk2E4 = 5;
}

// FUNCTION: FLATOUT 0x00449c40
// name: inferred - called by 0x4478a0
void Player::Unk449c40()
{
	m_steerLeft = 0;
	m_steerRight = 0;
	m_throttleKey = 0;
	m_brakeKey = 0;
	m_unk464 = 0;
	m_unk468 = 0;
	m_steering = 0.0f;
	m_throttle = 0.0f;
	m_brake = 0.0f;
	m_unk494 = 0.0f;
	m_unk498 = 0.0f;
	m_digitalAmount = 0.0f;
	m_unk4AC = 0;
	m_unk4A4 = 0.0f;
	m_unk4A8 = 0.0f;
	m_digitalSteering = 0;
	m_digitalThrottle = 0;
	m_digitalBrake = 0;
	g_unk6B0EC8 = 0.5f;
	g_unk6B0ECC = 5.528f;
	g_unk6B0ED0 = 1.0f;
	g_unk6B0ED4 = 0.1f;
	g_unk6B0ED8 = 1.0f;
}

// FUNCTION: FLATOUT 0x00449cf0
// name: inferred - slot 1 of the vtable, steering, throttle and brake from keys or a controller
void Player::Unk4(float time)
{
	float oldSteering = m_steering;
	if (m_digitalThrottle)
	{
		if (m_throttleKey)
			m_throttle += time * 4.0f;
		else
			m_throttle -= time * 10.0f;
	}
	if (m_digitalBrake)
	{
		if (m_brakeKey)
			m_brake += time * 5.0f;
		else
			m_brake -= time * 5.0f;
	}
	if (m_unk464)
		m_unk494 += time * 2.0f;
	else
		m_unk494 -= time * 5.0f;
	if (m_unk468)
		m_unk498 += time * 5.0f;
	else
		m_unk498 -= time * 5.0f;
	if (m_digitalSteering)
	{
		int direction = 0;
		if (m_steerLeft)
			direction--;
		if (m_steerRight)
			direction++;
		if (direction == 0)
		{
			m_digitalAmount = 0.0f;
			m_steering *= FastPower(1.0f - g_selectedController.m_digitalCenteringSpeed, time);
		}
		else
		{
			float amount = fabsf(m_steering);
			if (amount > m_digitalAmount)
				m_digitalAmount = amount;
			float change = ((1.0f - m_digitalAmount) * g_selectedController.m_digitalSteeringMinSpeed + g_selectedController.m_digitalSteeringMaxSpeed * m_digitalAmount) * time;
			if (direction < 0)
				m_steering -= change;
			else
				m_steering += change;
		}
	}
	else if (m_unk2B0->m_type != 3)
	{
		float part = fabsf(m_car->m_body.m_speed.z * m_car->m_body.m_matrix.m[2][2] + m_car->m_body.m_speed.y * m_car->m_body.m_matrix.m[2][1]
			+ m_car->m_body.m_speed.x * m_car->m_body.m_matrix.m[2][0]);
		if (part > 20.0f)
			part = 0.0f;
		else
			part = 1.0f - part * (1.0f / 20.0f);
		part = 1.0f - part;
		float cube = m_analogSteering * m_analogSteering * m_analogSteering;
		float change = cube * part + (1.0f - part) * m_analogSteering - m_steering;
		float highest = g_unk6B0ED0 * time;
		float lowest = g_unk6B0ECC * time;
		float limit = (fabsf(change) - g_unk6B0ED4) / (g_unk6B0ED8 - g_unk6B0ED4);
		if (limit < 0.0f)
			limit = 0.0f;
		else if (limit > 1.0f)
			limit = 1.0f;
		limit = (lowest - highest) * limit + highest;
		if (change > limit)
			change = limit;
		limit = -limit;
		if (change < limit)
			change = limit;
		m_steering += change;
	}
	else
		m_steering = m_analogSteering;
	ClampToOne(m_throttle);
	ClampToOne(m_brake);
	ClampToOne(m_unk498);
	ClampToOne(m_unk494);
	if (m_steering < -1.0f)
		m_steering = -1.0f;
	else if (m_steering > 1.0f)
		m_steering = 1.0f;
	m_unk4B8 = (m_steering - oldSteering) / time;
	UpdateCar(time);
}

// FUNCTION: FLATOUT 0x0044a0b0
// name: inferred - gives steering, throttle and brake to the car and shifts the gears; brake and throttle change places in reverse gear
void Player::UpdateCar(float time)
{
	if (g_race->m_unk1E25C)
		return;
	if (g_game->m_gameMode == GAMEMODE_SINGLEPLAYER && g_game->m_eventType == EVENTTYPE_RACE
		&& g_scoringManager->m_scoring->GetResult(m_index)->IsFinished())
	{
		m_car->m_steering = m_steering;
		m_car->m_unk12B4 = 0.0f;
		m_car->m_unk12B0 = 0.0f;
		m_car->SetBrake(1.0f);
		m_car->m_throttle = 0.0f;
		return;
	}
	m_car->m_steering = m_steering;
	m_car->m_unk12B4 = m_unk494;
	m_car->m_unk12B0 = m_unk498;
	float brake;
	if (m_unk4A0 & 1)
		brake = 1.0f;
	else
		brake = m_brake;
	Gearbox *gearbox = &m_car->m_performance.m_gearbox;
	int gear = gearbox->m_gear;
	if (m_unk4A0 & 2)
	{
		if (gear)
			gearbox->ShiftGear(0);
		m_unk4A4 = 0.0f;
		m_unk4A8 = 0.0f;
		m_car->m_throttle = m_throttle;
		m_car->SetBrake(brake);
		if (g_game->m_eventType == EVENTTYPE_RACE)
		{
			float difference = m_car->m_performance.m_engine.m_rpm - gearbox->m_unk98[1] * 1.25f;
			if (difference < 0.0f)
				difference *= -2.0f;
			if (difference >= 2000.0f)
				m_unk330 = 300;
			else
				m_unk330 = (int)(difference * 0.15f);
		}
		return;
	}
	if (g_race->m_unk1E24C < m_unk330)
	{
		m_car->m_throttle = m_brake;
		m_car->SetBrake(m_throttle);
		return;
	}
	if (m_unk2B4 == 0 && m_unk2B8 == 0)
	{
		m_car->m_throttle = m_throttle;
		m_car->SetBrake(brake);
		if (m_shift)
		{
			int nextGear = gearbox->m_nextGear + m_shift;
			if (nextGear >= -1 && nextGear <= gearbox->m_numGears)
			{
				gearbox->ShiftGear(nextGear);
				m_shift = 0;
			}
		}
		return;
	}
	if (m_unk330 > 0)
	{
		m_unk330 = 0;
		gearbox->ShiftGear(1);
		m_unk4A8 = 1.2f;
		m_car->m_throttle = m_throttle;
		m_car->SetBrake(brake);
		return;
	}
	m_unk4A4 -= time;
	m_unk4A8 -= time;
	if (m_unk4AC == 0)
	{
		if (m_brake > 0.5f && m_car->m_body.m_speed.z * m_car->m_body.m_matrix.m[2][2] + m_car->m_body.m_speed.y * m_car->m_body.m_matrix.m[2][1]
			+ m_car->m_body.m_speed.x * m_car->m_body.m_matrix.m[2][0] < 1.5f)
		{
			m_unk4A4 = 0.0f;
			m_unk4A8 = 0.0f;
			m_unk4AC = 1;
			gearbox->ShiftGear(-1);
			m_car->m_throttle = m_brake;
			m_car->SetBrake(m_throttle);
		}
		else
		{
			m_car->m_throttle = m_throttle;
			m_car->SetBrake(brake);
			int bestGear = gearbox->GetGearForSpeed();
			if (bestGear != gear)
			{
				if (bestGear > gear)
				{
					if (m_unk4A4 <= 0.0f)
					{
						gearbox->ShiftGear(bestGear);
						m_unk4A8 = 1.2f;
					}
				}
				else if (m_unk4A8 <= 0.0f)
				{
					gearbox->ShiftGear(bestGear);
					m_unk4A4 = 1.2f;
				}
			}
		}
	}
	else
	{
		m_car->m_throttle = m_brake;
		m_car->SetBrake(m_throttle);
		if (m_brake <= 0.1f)
			m_unk4AC = 0;
	}
	if (IsNegative(m_unk4A4))
		m_unk4A4 = 0.0f;
	if (IsNegative(m_unk4A8))
		m_unk4A8 = 0.0f;
}

// FUNCTION: FLATOUT 0x0044a4f0
// name: inferred - fills the message that goes to the machines of the other players
void Player::WriteCarMessage()
{
	if (m_carMessage)
	{
		CarMessage *message = m_carMessage->Lock();
		m_car->WriteState(&message->m_state);
		SetBits<0, 8>(message->m_unk31, LIMIT_TO_BITS(RANGE_TO_UNIT(m_unk4B8, -3.0f, 3.0f) * 255.0f, 255.0f));
		message->m_state.m_isDriving = !m_car->m_ragdoll.m_isSimulated;
		message->m_state.m_time = m_unk370 + m_unk36C;
		message->m_player = m_index - 1;
		LeaveCriticalSection(&m_carMessage->m_lock);
		m_carMessage->m_isNew = true;
	}
}

// FUNCTION: FLATOUT 0x0044a5f0
// name: inferred - follows the speed of the car and its nitro slowly, always half when m_unk33C is set
void Player::UpdateNoise()
{
	float amount;
	if (m_unk33C)
		amount = 0.5f;
	else
	{
		amount = m_car->m_body.m_speed.Length() * (1.0f / 30.0f);
		if (amount > 1.0f)
			amount = 1.0f;
		amount = amount * 0.2f + 0.05f;
		if (m_car->m_unk12B0 > 0.01f && m_car->m_performance.m_engine.m_nitro > 0.01f)
			amount += m_car->m_unk12B0 * 0.25f;
	}
	float old = m_unk4C0 * 0.95f;
	m_unk4C0 = old + amount * 0.05f;
}

// FUNCTION: FLATOUT 0x0044a6d0
// name: inferred - calls the function that the copy protection registered, otherwise the plain one
int Unk44A6D0(int a, int b)
{
	if (g_unk68D82C.m_object.IsRegistered())
	{
		ProtectedFunction function = g_unk68D82C.m_object.m_function;
		__int64 context = g_unk68D82C.m_object.m_context;
		Arguments44A6D0 arguments(&a, &b);
		return function(context, (__int64)&arguments);
	}
	return Unk447290(a, b);
}

unsigned int g_unk695888[4] = { 0x9C65E529, 0x03029F29, 0x5E0AD929, 0x5C80BD29 };	// 0x00695888
unsigned int g_unk695898[4] = { 0xDCEDAF69, 0x17A6D569, 0x0E8EC369, 0x5CACF769 };	// 0x00695898
// FUNCTION: FLATOUT 0x0044a750
// name: inferred - packs both arguments for the protection
// evidence: inline assembly - stores esp itself, not the address of a variable, which would take a lea, right behind a 0 in the same place
Arguments44A6D0::Arguments44A6D0(int *a, int *b)
{
	unsigned int place = 0;
	__asm
	{
		mov place, esp
	}
	PackArguments(m_unk0, g_unk695888, g_unk695898, 0x442852C1, 0x442852C5, 0x442040CD, a, b, place);
}

// FOLDED: FLATOUT 0x00448f60 ?Unk18@Player@@UAEXPAVPhysicsWorld@@H@Z
// name: inferred - does nothing here, the vtable of Player has this address in the slot at 0x18
void Player::Unk18(PhysicsWorld *world, int b)
{
}

// FOLDED: FLATOUT 0x00448f60 ?Unk1C@Player@@UAEXPAVPhysicsWorld@@H@Z
// name: inferred - does nothing here, the vtable of Player has this address in the slot at 0x1C
void Player::Unk1C(PhysicsWorld *world, int b)
{
}

// FOLDED: FLATOUT 0x00448f60 ?Unk20@Player@@UAEXPAVPhysicsWorld@@H@Z
// name: inferred - does nothing here, the vtable of Player has this address in the slot at 0x20
void Player::Unk20(PhysicsWorld *world, int b)
{
}
