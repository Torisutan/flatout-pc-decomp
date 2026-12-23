// File name: inferred, see AIDriver.h.
#include "AIDriver.h"
#include "Car.h"
#include "Game.h"
#include "Race.h"
#include "Random.h"
#include <math.h>

// FUNCTION: FLATOUT 0x00406420
// name: inferred - constructor, stores the vtable 0x65d428
AIDriver::AIDriver(int index, int a, int b) : Player(index)
{
	m_unk668 = a;
	m_unk66C = b;
	m_unk4D4 = 0;
	m_unk4D0 = false;
	m_unk33C = 0;
	m_unk350 = 0;
	m_unk340 = 0;
	LoadParameters();
	m_unk2C8 = m_unk500[m_unk66C].m_unk4;
	m_unk2D4 = m_unk500[m_unk66C].m_unkC;
	m_unk2D0 = m_unk500[m_unk66C].m_unk8;
	m_mode = 7;
	m_unk688 = 0;
	m_unk2C4 = m_unk500[m_unk66C].m_unk0 - 1;
	m_unk328 = 4;
	m_manoeuvre.Init(this);
}

// FUNCTION: FLATOUT 0x00406c70
// name: inferred - slot 7 of the vtable, updates the driver unless the car is in the state 2
void AIDriver::Unk1C(RaceWorld *world, int b)
{
	if (m_car && m_car->m_unk3764 != 2)
		Update(world->m_unk1E128);
}

// FUNCTION: FLATOUT 0x00406ca0
// name: inferred - slot 8 of the vtable, passes a value of the race on to slot 1
void AIDriver::Unk20(RaceWorld *world, int b)
{
	if (m_car && m_car->m_unk3764 != 2)
		Unk4(world->m_unk1E120);
}

// FUNCTION: FLATOUT 0x00406f20
// name: inferred - slot 14 of the vtable, only this class has it. Sets the driver back to its first state.
void AIDriver::Unk38(int a)
{
	m_unk674 = g_game->m_eventType == 1;
	m_behaviour.Clear();
	SetMode(0);
	m_unk1C = 0;
	m_unk350 = 0;
	m_unk340 = 0;
	m_stuckTime = 0;
	m_stuckPosition.Clear();
	m_unk678 = 1.0f;
	m_unk688 = 0;
	m_unk67C = 1.0f;
}

// FUNCTION: FLATOUT 0x00407980
// name: inferred - counts the times and calls the update of the current mode
void AIDriver::Update(int time)
{
	m_modeTime += time;
	m_stuckTime += time;
	m_unk688 -= time;
	if (m_unk688 < 0)
		m_unk688 = 0;
	m_unk670 = 0;
	switch (m_mode)
	{
	case 0:
		UpdateMode0();
		break;
	case 2:
		UpdateMode2();
		break;
	case 3:
		UpdateMode3();
		break;
	case 4:
		UpdateMode4();
		break;
	case 5:
		UpdateMode5();
		break;
	case 6:
		UpdateMode6();
		break;
	}
	Unk408830();
	if (m_unk33C)
		m_unk340 += time;
	if (m_car->m_unk1F00 && !m_unk33C)
	{
		m_unk33C = 1;
		m_unk340 = 0;
	}
	if (!m_unk674 && m_unk340 > 8000)
		Unk34(1);
}

// FUNCTION: FLATOUT 0x00407a80
// name: inferred - also gives one half of the drivers a random value from 40 to 103
void AIDriver::ResetBehaviour()
{
	m_unk67C = 1.0f;
	m_unk688 = 0;
	m_behaviour.Clear();
	m_behaviour.m_unkC = 1.0f;
	m_behaviour.m_unk1C = 1.0f;
	m_unk678 = 1.0f;
	m_manoeuvre.Init(this);
	m_unk330 = 0;
	if ((int)(GetRandom() & 255) < 128)
		m_unk330 = (GetRandom() & 63) + 40;
}

// FUNCTION: FLATOUT 0x00407be0
// name: inferred - before the start, plays with the throttle and leaves the mode some time after the race has begun
void AIDriver::UpdateMode0()
{
	m_behaviour.m_unk8 *= 0.97f;
	const Car *car = m_car;
	if (car->m_performance.m_gearbox.m_unk98[1] * 1.25f > car->m_performance.m_engine.m_rpm)
	{
		if ((GetRandom() & 7) == 0 || car->m_performance.m_gearbox.m_unk98[1] - 1500.0f > car->m_performance.m_engine.m_rpm)
			m_behaviour.m_unk8 = 1.0f;
	}
	if (m_behaviour.m_unk8 < 0.2f)
		m_behaviour.m_unk8 = 0.2f;
	m_unk3D4 = 0;
	m_unk350 = 0;
	if (g_race->m_unk1E254 && g_race->m_unk1E24C > m_unk330)
	{
		if (m_unk674)
			SetMode(6);
		else
			SetMode(2);
	}
}

// FUNCTION: FLATOUT 0x00407d80
// name: inferred - follows the track, or another driver in the events of type 1
void AIDriver::StartDriving()
{
	m_stuckTime = 0;
	m_stuckPosition = m_motion.m_position;
	m_behaviour.m_unk8 = 1.0f;
	m_behaviour.m_unkC = 0.0f;
	if (m_unk674)
		m_manoeuvre.SetState(6);
	else
		m_manoeuvre.SetState(1);
}

// FUNCTION: FLATOUT 0x00407e00
// name: inferred - normal driving along the track
void AIDriver::UpdateMode2()
{
	if (m_trackPosition.m_section)
	{
		m_manoeuvre.Update(10);
		m_unk4D8 = m_manoeuvre.m_unk54;
		Unk408b80();
		Unk4092d0();
		Unk408eb0();
		Unk4099a0();
		Unk409750();
	}
	if (m_unk3D4 >= 8000 && Unk34(0))
		return;
	int found = 0;
	for (int i = 0; i < 4; i++)
	{
		if (m_car->m_wheels[i].m_unk170)
		{
			found = 1;
			break;
		}
	}
	int stuck = IsStuck(1500);
	if (!found)
		SetMode(3);
	else if (!m_trackPosition.m_section)
		SetMode(4);
	else if (stuck)
		SetMode(5);
}

// FUNCTION: FLATOUT 0x00407ff0
// name: inferred - waits until one of the wheels reports something or the driver is stuck
void AIDriver::UpdateMode3()
{
	m_behaviour.m_unk0 = 0;
	m_behaviour.m_unk4 = 0.0f;
	m_behaviour.m_unk8 = 0.8f;
	m_behaviour.m_unkC = 0.0f;
	m_behaviour.m_unk10 = 0.0f;
	int stuck = IsStuck(1500);
	if ((m_modeTime >= 5000 || stuck) && Unk34(0))
	{
		SetMode(2);
		return;
	}
	for (int i = 0; i < 4; i++)
	{
		if (m_car->m_wheels[i].m_unk170)
		{
			if (m_trackPosition.m_section)
				SetMode(2);
			else
				SetMode(4);
			return;
		}
	}
}

// FUNCTION: FLATOUT 0x00408160
// name: inferred - drives back to the track
void AIDriver::UpdateMode4()
{
	if (m_modeTime > 1500 && m_trackPosition.m_unk8)
	{
		m_unk4D4 = m_trackPosition.m_unk8->m_previous->m_previous;
		m_unk4D8 = m_unk4D4->m_unk44;
	}
	Unk408b80();
	Unk4092d0();
	Unk408eb0();
	Unk4099a0();
	if (m_behaviour.m_unk8 > 0.55f)
		m_behaviour.m_unk8 = 0.55f;
	int stuck = IsStuck(1500);
	if ((m_modeTime >= 10000 || stuck) && Unk34(0))
	{
		SetMode(2);
		return;
	}
	for (int i = 0; i < 4; i++)
	{
		if (m_car->m_wheels[i].m_unk170)
		{
			if (m_trackPosition.m_section)
				SetMode(2);
			return;
		}
	}
	SetMode(3);
}

// FUNCTION: FLATOUT 0x00408310
// name: inferred - straight steering for 4 seconds
void AIDriver::StartWaiting()
{
	m_unk688 = 4000;
	m_manoeuvre.SetState(2);
}

// FUNCTION: FLATOUT 0x00408360
// name: inferred - aims for the side of the track with more room
void AIDriver::StartTurn()
{
	m_unk4F4 = 0;
	float side = m_trackPosition.m_side;
	if (side < 0.2f || side > 0.8f)
		m_unk4F8 = 0.5f;
	else if (side < 0.5f)
		m_unk4F8 = 0.9f;
	else
		m_unk4F8 = 0.1f;
	m_manoeuvre.SetState(2);
	m_manoeuvre.SetSide(m_unk4F8);
	TrackSection *section = m_trackPosition.m_section;
	m_unk4FC = section->m_previous;
	m_unk4D8 = section->m_next->m_next->m_unk44;
	m_behaviour.m_unk0 = 1;
}

// FUNCTION: FLATOUT 0x00408760
// name: inferred - lets the manoeuvre choose the target, only used in the events of type 1
void AIDriver::UpdateMode6()
{
	m_manoeuvre.Update(10);
	m_unk4D8 = m_manoeuvre.m_unk54;
	Unk408b80();
	if (!m_behaviour.m_unk0)
	{
		m_behaviour.m_unkC = 0.0f;
		m_behaviour.m_unk8 = 1.0f;
		m_behaviour.m_unk10 = 0.0f;
	}
	Unk408eb0();
	Unk4099a0();
	if (m_unk33C)
	{
		SetMode(7);
		m_unk338 = 1;
	}
}

// FUNCTION: FLATOUT 0x00408830
// name: inferred - limits the four values of the driver and makes them change smoothly
void AIDriver::Unk408830()
{
	m_behaviour.m_unk4 = Clamp(m_behaviour.m_unk4, -1.0f, 1.0f);
	m_behaviour.m_unk8 = Clamp(m_behaviour.m_unk8, 0.0f, 1.0f);
	m_behaviour.m_unkC = Clamp(m_behaviour.m_unkC, 0.0f, 1.0f);
	m_behaviour.m_unk10 = Clamp(m_behaviour.m_unk10, 0.0f, 1.0f);
	if (m_unk688 > 0 && m_behaviour.m_unk8 > 0.55f)
		m_behaviour.m_unk8 = 0.55f;

	m_behaviour.m_unk24[m_behaviour.m_unk44] = m_behaviour.m_unk4;
	m_behaviour.m_unk44 = (m_behaviour.m_unk44 + 1) & 7;
	float mean = 0.0f;
	for (int i = 0; i < 8; i++)
		mean += m_behaviour.m_unk24[i] * 0.125f;
	float change = mean - m_behaviour.m_unk14;
	float t = (fabsf(change) - 0.1f) * (1.0f / 0.9f);
	if (t < 0.0f)
		t = 0.0f;
	else if (t > 1.0f)
		t = 1.0f;
	float limit = t * 0.04528f + 0.01f;
	if (change > limit)
		change = limit;
	if (change < -limit)
		change = -limit;
	m_behaviour.m_unk14 += change;
	m_behaviour.m_unk18 = m_behaviour.m_unk8 * 0.6f + m_behaviour.m_unk18 * 0.4f;
	m_behaviour.m_unk1C = m_behaviour.m_unkC * 0.75f + m_behaviour.m_unk1C * 0.25f;
	m_behaviour.m_unk20 = m_behaviour.m_unk20 * 0.25f + m_behaviour.m_unk10 * 0.75f;
}

// FUNCTION: FLATOUT 0x00408af0
// name: inferred - true when the car has stayed within one metre for longer than the given time in milliseconds
int AIDriver::IsStuck(int time)
{
	Vector3 d = m_stuckPosition - m_motion.m_position;
	if (d.Dot(d) > 1.0f)
	{
		m_stuckTime = 0;
		m_stuckPosition = m_motion.m_position;
	}
	return m_stuckTime > time;
}

// FUNCTION: FLATOUT 0x004099a0
// name: inferred - turns the car round when it is slow and points away from its target
void AIDriver::Unk4099a0()
{
	Vector3 d = m_unk4D8 - m_motion.m_position;
	d.y = 0.0f;
	d = d * (1.0f / sqrtf(d.Dot(d)));
	float front = d.Dot(m_motion.m_unkC);
	if (m_behaviour.m_unk0)
	{
		if (front > 0.766f)
		{
			m_behaviour.m_unk0 = 0;
			return;
		}
		m_behaviour.m_unk8 = 0.6f;
		m_behaviour.m_unkC = 0.0f;
		return;
	}
	if (front < 0.5f && m_motion.m_unk54 < 5.0f / 3.6f)
	{
		const TrackSection *section = m_trackPosition.m_section;
		if (section)
		{
			float distance;
			Vector3 normal;
			float side = section->m_unk8.Dot(m_motion.m_unkC);
			if (side > 0.0f)
			{
				distance = m_unk3C4;
				normal = section->m_unk8;
			}
			else
			{
				distance = m_unk3C8;
				normal = section->m_unk14;
			}
			const Matrix &matrix = m_car->m_unk150;
			float sizeX = fabsf((normal.x * matrix.m[0][0] + normal.y * matrix.m[0][1] + normal.z * matrix.m[0][2]) * m_car->m_unk214.x);
			float sizeZ = fabsf((normal.x * matrix.m[2][0] + normal.y * matrix.m[2][1] + normal.z * matrix.m[2][2]) * m_car->m_unk214.z);
			if (distance - sizeX - sizeZ < 1.5f)
				return;
		}
		m_behaviour.m_unk0 = 1;
		m_behaviour.m_unk8 = 0.6f;
		m_behaviour.m_unkC = 0.0f;
		if (d.Dot(m_motion.m_unk18) > 0.0f)
			m_behaviour.m_unk4 = -1.0f;
		else
			m_behaviour.m_unk4 = 1.0f;
	}
}
