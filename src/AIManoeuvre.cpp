// File name: inferred, the functions 0x403750..0x406390 work on this class and lie before those of AIDriver.
#include "AIDriver.h"
#include "Random.h"
#include <math.h>

// FUNCTION: FLATOUT 0x00403750
// name: inferred - sets the defaults, called by the constructor of the driver
void AIManoeuvre::Init(AIDriver *driver)
{
	m_driver = driver;
	m_state = 0;
	m_unk20 = 0;
	m_unk2C = 0;
	m_unk28 = 0;
	m_unk30 = 0.5f;
	m_unk34 = 0.5f;
	m_unk38 = 0.5f;
	m_unk3C = 0.5f;
	for (int i = 0; i < 9; i++)
		m_unk60[i].m_unkC = 0;
	m_unk50 = 0;
	m_unk4C = 0;
}

// FUNCTION: FLATOUT 0x004037b0
// name: inferred - what has to be done when a state begins
void AIManoeuvre::Start(int state)
{
	m_unk20 = 0;
	switch (state)
	{
	case 1:
		FollowTrack();
		break;
	case 2:
		m_unk38 = 0.5f;
		m_unk3C = 0.5f;
		m_driver->m_steering.m_unk394 = 0;
		break;
	case 3:
		m_driver->m_steering.m_unk394 = 0;
		break;
	case 4:
		m_driver->m_steering.m_unk394 = 1;
		break;
	case 5:
		SteerToSide();
		break;
	case 6:
		FollowDriver();
		break;
	case 8:
		Unk406200();
		break;
	}
}

// FUNCTION: FLATOUT 0x00403830
// name: inferred - counts the times, updates the current state and lets two values follow their targets slowly
void AIManoeuvre::Update(int time)
{
	m_unk28 -= time;
	if (m_unk28 < 0)
		m_unk28 = 0;
	m_unk20 += time;
	switch (m_state)
	{
	case 1:
		UpdateState1();
		break;
	case 2:
		UpdateState2();
		break;
	case 3:
		UpdateState3();
		break;
	case 4:
		UpdateState4();
		break;
	case 5:
		UpdateState5();
		break;
	case 6:
		UpdateState6();
		break;
	case 7:
		UpdateState7();
		break;
	case 8:
		UpdateState8();
		break;
	}
	float change = m_unk38 - m_unk30;
	if (change > 0.005f)
		change = 0.005f;
	else if (-change < -0.005f)
		change = -0.005f;
	m_unk30 += change;
	change = m_unk3C - m_unk34;
	if (change > 0.005f)
		change = 0.005f;
	else if (-change < -0.005f)
		change = -0.005f;
	m_unk34 += change;
}

// FUNCTION: FLATOUT 0x00403940
// name: inferred - keeps the side of the track the driver is on, for 2 to 3 seconds
void AIManoeuvre::FollowTrack()
{
	m_unk30 = 0.5f;
	m_unk34 = 0.5f;
	m_unk38 = 0.5f;
	m_unk3C = 0.5f;
	m_unk40 = 0;
	m_unk24 = (GetRandom() & 1023) + 2000;
	const TrackPosition &position = m_driver->m_trackPosition;
	if (position.m_section)
	{
		m_unk48 = position.m_side;
		m_unk2C = position.m_section->m_unk88;
		m_unk44 = m_unk48;
	}
}

// FUNCTION: FLATOUT 0x00404bb0
// name: inferred - full speed and a target that lies 0.25 to one side, limited to 0..1
void AIManoeuvre::SteerToSide()
{
	float position = m_driver->m_unkBB8;
	Steering &steering = m_driver->m_steering;
	m_unk28 = 5000;
	steering.m_unk394 = 0;
	if (steering.m_unk3E0 < 0)
	{
		m_unk48 = position - 0.25f;
		if (m_unk48 < 0.0f)
			m_unk48 = 0.0f;
	}
	else
	{
		m_unk48 = position + 0.25f;
		if (m_unk48 > 1.0f)
			m_unk48 = 1.0f;
	}
	m_unk44 = m_unk48;
	m_unk38 = 1.0f;
	m_unk3C = 1.0f;
}

// FUNCTION: FLATOUT 0x00405c10
// name: inferred - the nearest driver that is 2 to 30 metres ahead and not too far to one side
Player *AIManoeuvre::FindDriverAhead()
{
	Player *best = 0;
	float nearest = 30.0f;
	for (Player **p = g_driverList->m_first; p != g_driverList->m_end; p++)
	{
		Player *driver = *p;
		if (driver == m_driver)
			continue;
		Vector3 d = driver->m_motion.m_position - m_driver->m_motion.m_position;
		float ahead = d.Dot(m_driver->m_motion.m_unkC);
		if (ahead <= 2.0f || ahead > nearest)
			continue;
		if (fabsf(d.Dot(m_driver->m_motion.m_unk18) * 2.5f) > ahead)
			continue;
		best = driver;
		nearest = ahead;
	}
	return best;
}

// FUNCTION: FLATOUT 0x00405d10
// name: inferred - of the drivers further away than the distance, the best one in front that is also slower
Player *AIManoeuvre::FindDriver(float distance)
{
	Player *best = 0;
	float bestValue = 0.0f;
	float limit = distance * distance;
	for (Player **p = g_driverList->m_first; p != g_driverList->m_end; p++)
	{
		Player *driver = *p;
		if (driver == m_driver)
			continue;
		Vector3 d = driver->m_motion.m_position - m_driver->m_motion.m_position;
		float square = d.Dot(d);
		if (square > limit)
		{
			d = d * (1.0f / sqrtf(square));
			float front = d.Dot(m_driver->m_motion.m_unk24);
			if (0.0f > front)
				front = 0.0f;
			float slower = (m_driver->m_motion.m_unk54 - driver->m_motion.m_unk54) * 0.1f;
			if (0.0f > slower)
				slower = 0.0f;
			else if (1.0f < slower)
				slower = 1.0f;
			float value = front * slower;
			if (driver->m_unk328 == 1)
				value *= 1.5f;
			if (value > bestValue)
			{
				bestValue = value;
				best = driver;
			}
		}
	}
	return best;
}

// FUNCTION: FLATOUT 0x00405e80
// name: inferred - any driver but the own one, 0 when there is no other
Player *AIManoeuvre::GetRandomDriver()
{
	int count = g_driverList->GetCount();
	if (count <= 1)
		return 0;
	int index = GetRandom() % count;
	Player *driver = g_driverList->m_first[index];
	if (driver == m_driver)
		driver = g_driverList->m_first[(index + 1) % count];
	return driver;
}

// FUNCTION: FLATOUT 0x00405f10
// name: inferred - aims at the followed driver, further ahead of it the longer the distance is
void AIManoeuvre::UpdateTarget()
{
	const Player *driver = m_unk50;
	Vector3 d = driver->m_motion.m_position - m_driver->m_motion.m_position;
	float distance = sqrtf(d.Dot(d));
	float time;
	if (distance < 5.0f)
		time = 0.0f;
	else if (distance > 50.0f)
		time = 1.0f;
	else
		time = (distance - 5.0f) * (1.0f / 45.0f);
	driver->m_motion.GetPositionAhead(m_unk60[0].m_position, time);
	m_unk60[0].m_position.y = 0.0f;
}

// FUNCTION: FLATOUT 0x00405fd0
// name: inferred - looks for a driver nearby, else takes any
void AIManoeuvre::FollowDriver()
{
	UpdateFollow();
	const DriverMotion &motion = m_driver->m_motion;
	float distance = 20.0f;
	if (motion.m_unk54 >= 20.0f)
		distance = 10.0f;
	m_unk50 = FindDriver(distance);
	if (!m_unk50)
		m_unk50 = GetRandomDriver();
	m_unk24 = 8000;
}

// FUNCTION: FLATOUT 0x00406030
// name: inferred - follows another driver and chooses a new one when the time is over
void AIManoeuvre::UpdateState6()
{
	if (!m_unk50)
	{
		SetState(9);
		return;
	}
	int flags = UpdateFollow();
	if (m_unk20 > m_unk24 || m_unk50->m_unk33C
		|| sqrtf(m_unk50->m_motion.m_position.Dot(m_unk50->m_motion.m_position)) > g_driverList->m_unk9C14 - 2.0f)
	{
		float distance = 30.0f;
		if (m_driver->m_motion.m_unk54 >= 20.0f)
			distance = 10.0f;
		m_unk50 = FindDriver(distance);
		if (!m_unk50)
			m_unk50 = GetRandomDriver();
		m_unk24 = m_unk20 + 8000;
		if (!m_unk50)
		{
			SetState(9);
			return;
		}
	}
	if (m_driver->m_motion.m_unk54 < 4.0f && flags)
		SetState(8);
	UpdateTarget();
	Unk405400();
	if (m_driver->m_motion.m_unk54 >= 25.0f)
	{
		Player *driver = FindDriverAhead();
		if (driver)
		{
			m_unk50 = driver;
			SetState(7);
		}
	}
}

// FUNCTION: FLATOUT 0x00406190
// name: inferred - returns to state 6 when the driver moves again or the other one is out
void AIManoeuvre::UpdateState7()
{
	int state = m_state;
	UpdateFollow();
	UpdateTarget();
	m_unk54 = m_unk60[0].m_position;
	if (m_driver->m_motion.m_unk54 < 7.0f || m_unk50->m_unk33C)
		state = 6;
	SetState(state);
}

// FUNCTION: FLATOUT 0x00406390
// name: inferred - returns to state 6 when the driver is fast again, near the target or after 10 seconds
void AIManoeuvre::UpdateState8()
{
	int state = m_state;
	Unk405400();
	const DriverMotion &motion = m_driver->m_motion;
	if (motion.m_unk54 > 20.0f || m_unk20 > 10000)
		state = 6;
	else
	{
		Vector3 d = motion.m_position - m_unk60[0].m_position;
		if (d.Dot(d) < 25.0f)
			state = 6;
	}
	SetState(state);
}
