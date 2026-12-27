// File name: inferred, the functions 0x403750..0x406390 work on this class and lie before those of AIDriver.
#include "AIDriver.h"
#include "Car.h"
#include "Race.h"
#include "Random.h"
#include "VectorTools.h"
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
		m_unk60[i].m_driver = 0;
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
	case 5:
		SteerToSide();
		break;
	case 3:
		m_driver->m_steering.m_unk394 = 0;
		break;
	case 4:
		m_driver->m_steering.m_unk394 = 1;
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
	// evidence: in the exe the block of state 5 lies between those of 2 and 3, the jump table 0x40391c shows it
	case 5:
		UpdateState5();
		break;
	case 3:
		UpdateState3();
		break;
	case 4:
		UpdateState4();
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

// FUNCTION: FLATOUT 0x004039e0
// name: inferred - follows the track at the chosen side, state 2 begins on another part of the track or when the time is over
void AIManoeuvre::UpdateState1()
{
	const AIDriver *driver = m_driver;
	if (driver->m_trackPosition.m_section)
	{
		float speed = Maximum(driver->m_car->m_body.GetForwardSpeed(), 0.0f);
		const AIDriverEntry &entry = driver->m_unk500[driver->m_unk66C];
		float distance = speed * entry.m_lookAheadModifier + entry.m_lookAheadMin;
		if (m_unk40)
			distance += fabsf(driver->m_trackPosition.m_unk34);
		if (distance > entry.m_lookAheadMax)
			distance = entry.m_lookAheadMax;
		float width;
		const TrackSection *section = Unk403b60(distance, &width, &distance);
		m_unk54 = section->GetPoint(distance, m_unk48);
	}
	else
		driver->m_motion.GetPointInFront(m_unk54, 10.0f);

	int changed = 0;
	const TrackSection *section = driver->m_trackPosition.m_section;
	if (!section || (section->m_next->m_unk88 && section->m_next->m_unk88 != m_unk2C))
		changed = 1;
	if (m_unk20 >= m_unk24 || changed)
		SetState(2);
}

// FUNCTION: FLATOUT 0x00403b60
// name: inferred - walks along the track until the distance is used up or the next section cannot be seen between the borders any more, and
// keeps the free way between them. The cross products are the assembly helper
TrackSection *AIManoeuvre::Unk403b60(float distance, float *width, float *t)
{
	const AIDriver *driver = m_driver;
	const Vector3 &position = driver->m_motion.m_position;
	const Vector3 &lastRight = driver->m_trackPosition.m_section->m_next->m_right;
	Vector3 right;
	right.x = lastRight.x - position.x;
	right.y = lastRight.y - position.y;
	right.z = lastRight.z - position.z;
	const Vector3 &lastLeft = driver->m_trackPosition.m_section->m_next->m_left;
	Vector3 left;
	left.x = lastLeft.x - position.x;
	left.y = lastLeft.y - position.y;
	left.z = lastLeft.z - position.z;
	TrackSection *section = driver->m_trackPosition.m_section;
	float smallest = section->m_unk78;
	float rest = distance + driver->m_trackPosition.m_unk24;
	Vector3 speed = driver->m_motion.m_unk3C;
	speed.y = 0.0f;
	while (rest > section->m_length)
	{
		if (section->m_unk78 < smallest)
			smallest = section->m_unk78;
		const Vector3 &place = section->m_next->m_unk44;
		Vector3 point;
		point.x = place.x - position.x;
		point.y = place.y - position.y;
		point.z = place.z - position.z;
		Vector3 normal;
		Vector3 rightNormal;
		SetCross(normal, left, point);
		SetCross(rightNormal, point, right);
		if (normal.y < 0.0f || rightNormal.y < 0.0f)
		{
			Vector3 direction;
			if (normal.y < 0.0f)
				direction = left;
			else
				direction = right;
			Normalize(direction);
			// the place on the ground where this direction crosses the line of the track
			Vector3 edge = section->m_next->m_unk44 - section->m_unk44;
			Vector3 start = section->m_unk44;
			Vector3 origin = position;
			float square = edge.x * edge.x + edge.z * edge.z;
			float mixed = direction.x * edge.x + direction.z * edge.z;
			float determinant = mixed * mixed - square;
			rest = 0.0f;
			if (fabsf(determinant) > 1e-9f)
			{
				float x = start.x - origin.x;
				float z = start.z - origin.z;
				float part = ((x * edge.x + z * edge.z) * mixed - (x * direction.x + z * direction.z) * square) / determinant;
				if (part >= 0.0f && part <= 1000000.0f)
				{
					origin.x += direction.x * part;
					origin.z += direction.z * part;
					float along = (origin.x - start.x) * edge.x + (origin.z - start.z) * edge.z;
					if (along >= 0.0f && along <= square)
					{
						Vector3 crossing = position + direction * part;
						crossing -= section->m_unk44;
						rest = sqrtf(crossing.x * crossing.x + crossing.y * crossing.y + crossing.z * crossing.z);
					}
				}
			}
			break;
		}
		const Vector3 &leftPlace = section->m_next->m_left;
		point.x = leftPlace.x - position.x;
		point.y = leftPlace.y - position.y;
		point.z = leftPlace.z - position.z;
		SetCross(normal, left, point);
		if (normal.y > 0.0f)
		{
			Vector3 side;
			SetCross(side, point, speed);
			if (side.y < 0.0f || (section->m_unk88 == -1 && section->m_unk84 < 40.0f))
				left = point;
		}
		const Vector3 &rightPlace = section->m_next->m_right;
		point.x = rightPlace.x - position.x;
		point.y = rightPlace.y - position.y;
		point.z = rightPlace.z - position.z;
		SetCross(normal, point, right);
		if (normal.y > 0.0f)
		{
			Vector3 side;
			SetCross(side, point, speed);
			if (side.y > 0.0f || (section->m_unk88 == 1 && section->m_unk84 < 40.0f))
				right = point;
		}
		rest -= section->m_length;
		section = section->m_next;
	}
	*width = smallest;
	*t = rest / section->m_length;
	m_unk0.x = left.x + position.x;
	m_unk0.y = left.y + position.y;
	m_unk0.z = left.z + position.z;
	m_unkC.x = right.x + position.x;
	m_unkC.y = right.y + position.y;
	m_unkC.z = right.z + position.z;
	return section;
}

// FUNCTION: FLATOUT 0x004042c0
// name: inferred - takes the best side of the track, may begin state 3, 4 or 5
void AIManoeuvre::UpdateState2()
{
	AIDriver *driver = m_driver;
	Steering &steering = driver->m_steering;
	int state = m_state;
	if (driver->m_trackPosition.m_section)
	{
		float speed = Maximum(driver->m_car->m_body.GetForwardSpeed(), 0.0f);
		const AIDriverEntry &entry = driver->m_unk500[driver->m_unk66C];
		float distance = speed * entry.m_lookAheadModifier + entry.m_lookAheadMin;
		if (steering.m_unk3DC > 0.0f)
			distance *= 1.0f - steering.m_unk3DC * 0.2f;
		if (m_unk40)
			distance += fabsf(driver->m_trackPosition.m_unk34);
		if (distance > entry.m_lookAheadMax)
			distance = entry.m_lookAheadMax;
		if (distance > steering.m_unk3C8)
			distance = steering.m_unk3C8;
		if (distance < entry.m_lookAheadMin)
			distance = entry.m_lookAheadMin;
		float width;
		float t;
		const TrackSection *section = Unk403b60(distance, &width, &t);
		const TrackSection *next = section->m_next;
		const TrackSection *previous = section->m_previous;
		CurveTime time;
		time.m_time = t;
		time.m_square = t * t;
		time.m_cube = time.m_square * t;
		float best = CatmullRom(previous->m_unk6C, section->m_unk6C, next->m_unk6C, next->m_next->m_unk6C, time);
		float low = CatmullRom(previous->m_unk68, section->m_unk68, next->m_unk68, next->m_next->m_unk68, time);
		float high = CatmullRom(previous->m_unk70, section->m_unk70, next->m_unk70, next->m_next->m_unk70, time);
		m_unk44 = steering.Unk40aaf0(m_driver, low, high, driver->m_trackPosition.m_side, best, width);
		m_unk54 = section->GetPoint(t, m_unk48);
	}
	if (steering.m_unk3D0 > 0.5f)
		state = 3;
	else if (g_race->m_unk1E24C > 15000)
	{
		if (steering.m_unk3D8 > 0.5f)
		{
			float chance = GetRandomFloat();
			m_unk28 = 5000;
			if (chance < m_driver->m_unk500[m_driver->m_unk66C].m_blockAggression)
				state = 4;
		}
		if (m_unk28 == 0 && steering.m_unk3E0 && steering.m_unk3E0 != driver->m_trackPosition.m_section->m_unk88)
		{
			float chance = GetRandomFloat();
			m_unk28 = 5000;
			if (chance < m_driver->m_unk500[m_driver->m_unk66C].m_bumpAggression)
				state = 5;
		}
	}
	if (!m_unk40)
		FollowSide();
	SetState(state);
}

// FUNCTION: FLATOUT 0x004047c0
// name: inferred - like state 2, but closer to the border the section prefers, ends when nothing is in the way
void AIManoeuvre::UpdateState3()
{
	const TrackPosition &position = m_driver->m_trackPosition;
	int state = m_state;
	if (position.m_section->m_unk90 < 40.0f)
	{
		m_unk38 = 0.6f;
		m_unk3C = 0.6f;
	}
	else
	{
		m_unk38 = 1.0f;
		m_unk3C = 1.0f;
	}
	Steering &steering = m_driver->m_steering;
	if (position.m_section)
	{
		float speed = Maximum(m_driver->m_car->m_body.GetForwardSpeed(), 0.0f);
		const AIDriverEntry &entry = m_driver->m_unk500[m_driver->m_unk66C];
		float distance = speed * entry.m_lookAheadModifier * 0.66f + entry.m_lookAheadMin;
		if (steering.m_unk3DC > 0.0f)
			distance *= 1.0f - steering.m_unk3DC * 0.2f;
		if (m_unk40)
			distance += fabsf(position.m_unk34);
		if (distance > entry.m_lookAheadMax)
			distance = entry.m_lookAheadMax;
		if (distance > steering.m_unk3C8)
			distance = steering.m_unk3C8;
		if (distance < entry.m_lookAheadMin)
			distance = entry.m_lookAheadMin;
		float width;
		float t;
		const TrackSection *section = Unk403b60(distance, &width, &t);
		const TrackSection *next = section->m_next;
		const TrackSection *previous = section->m_previous;
		CurveTime time;
		time.m_time = t;
		time.m_square = t * t;
		time.m_cube = time.m_square * t;
		float best = CatmullRom(previous->m_unk6C, section->m_unk6C, next->m_unk6C, next->m_next->m_unk6C, time);
		float low = CatmullRom(previous->m_unk68, section->m_unk68, next->m_unk68, next->m_next->m_unk68, time);
		float high = CatmullRom(previous->m_unk70, section->m_unk70, next->m_unk70, next->m_next->m_unk70, time);
		float offset = m_driver->m_car->m_body.m_box.m_halfSize.x / section->m_unk78 * 3.0f;
		if (position.m_section->m_unk8C < 0)
		{
			best -= offset;
			if (best < low)
				best = low;
		}
		else
		{
			best += offset;
			if (best > high)
				best = high;
		}
		m_unk44 = steering.Unk40aaf0(m_driver, low, high, position.m_side, best, width);
		m_unk54 = section->GetPoint(t, m_unk48);
	}
	if (steering.m_unk3D0 < 0.001f)
		state = 2;
	FollowSide();
	SetState(state);
}

// FUNCTION: FLATOUT 0x00404bb0
// name: inferred - full speed and a target that lies 0.25 to one side, limited to 0..1
void AIManoeuvre::SteerToSide()
{
	float position = m_driver->m_steering.m_unk3E4;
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

// FUNCTION: FLATOUT 0x00404c30
// name: inferred - drives 0.25 to one side of the position the state began at, for up to 5 seconds
void AIManoeuvre::UpdateState5()
{
	AIDriver *driver = m_driver;
	m_unk28 = 5000;
	int state = m_state;
	if (driver->m_trackPosition.m_section->m_unk90 < 40.0f)
	{
		m_unk38 = 0.6f;
		m_unk3C = 0.6f;
	}
	else
	{
		m_unk38 = 1.0f;
		m_unk3C = 1.0f;
	}
	if (driver->m_trackPosition.m_section)
	{
		float speed = Maximum(driver->m_car->m_body.GetForwardSpeed(), 0.0f);
		const AIDriverEntry &entry = driver->m_unk500[driver->m_unk66C];
		float distance = (speed * entry.m_lookAheadModifier * 0.3f + entry.m_lookAheadMin) * 0.7f;
		if (m_unk40)
			distance += fabsf(driver->m_trackPosition.m_unk34);
		if (distance > entry.m_lookAheadMax)
			distance = entry.m_lookAheadMax;
		const TrackSection *section = driver->m_trackPosition.m_section;
		distance += driver->m_trackPosition.m_unk24;
		float width = section->m_unk78;	// worked out as in 0x403b60, but not used here
		for (; distance > section->m_length; section = section->m_next)
		{
			distance -= section->m_length;
			if (width > section->m_unk78)
				width = section->m_unk78;
		}
		float t = distance / section->m_length;
		CurveTime time;
		time.m_time = t;
		time.m_square = t * t;
		time.m_cube = time.m_square * t;
		const TrackSection *next = section->m_next;
		const TrackSection *previous = section->m_previous;
		const TrackSection *afterNext = next->m_next;
		float side = driver->m_trackPosition.m_side;
		if (driver->m_steering.m_unk3E0)
		{
			side = driver->m_steering.m_unk3E4;
			if (driver->m_steering.m_unk3E0 < 0)
				side -= 0.25f;
			else if (driver->m_steering.m_unk3E0 > 0)
				side += 0.25f;
		}
		float low = CatmullRom(previous->m_unk68, section->m_unk68, next->m_unk68, afterNext->m_unk68, time);
		float high = CatmullRom(previous->m_unk70, section->m_unk70, next->m_unk70, afterNext->m_unk70, time);
		if (side < low)
			side = low;
		else if (side > high)
			side = high;
		m_unk44 = side;
		m_unk54 = section->GetPoint(t, m_unk48);
	}
	FollowSide();
	if (m_unk20 > 5000 || !driver->m_steering.m_unk3E0)
		state = 2;
	SetState(state);
}

// FUNCTION: FLATOUT 0x00404f30
// name: inferred - like state 3 with other speeds, may begin state 2, 3 or 5
void AIManoeuvre::UpdateState4()
{
	const TrackPosition &position = m_driver->m_trackPosition;
	int state = m_state;
	m_unk28 = 5000;
	if (position.m_section->m_unk90 < 40.0f)
	{
		m_unk38 = 0.6f;
		m_unk3C = 0.6f;
	}
	else
	{
		m_unk38 = 0.75f;
		m_unk3C = 0.8f;
	}
	Steering &steering = m_driver->m_steering;
	if (position.m_section)
	{
		float speed = Maximum(m_driver->m_car->m_body.GetForwardSpeed(), 0.0f);
		const AIDriverEntry &entry = m_driver->m_unk500[m_driver->m_unk66C];
		float distance = speed * entry.m_lookAheadModifier + entry.m_lookAheadMin;
		if (steering.m_unk3DC > 0.0f)
			distance *= 1.0f - steering.m_unk3DC * 0.2f;
		if (m_unk40)
			distance += fabsf(position.m_unk34);
		if (distance > entry.m_lookAheadMax)
			distance = entry.m_lookAheadMax;
		if (distance > steering.m_unk3C8)
			distance = steering.m_unk3C8;
		if (distance < entry.m_lookAheadMin)
			distance = entry.m_lookAheadMin;
		float width;
		float t;
		const TrackSection *section = Unk403b60(distance, &width, &t);
		const TrackSection *next = section->m_next;
		const TrackSection *previous = section->m_previous;
		CurveTime time;
		time.m_time = t;
		time.m_square = t * t;
		time.m_cube = time.m_square * t;
		float best = CatmullRom(previous->m_unk6C, section->m_unk6C, next->m_unk6C, next->m_next->m_unk6C, time);
		float low = CatmullRom(previous->m_unk68, section->m_unk68, next->m_unk68, next->m_next->m_unk68, time);
		float high = CatmullRom(previous->m_unk70, section->m_unk70, next->m_unk70, next->m_next->m_unk70, time);
		float offset = m_driver->m_car->m_body.m_box.m_halfSize.x / section->m_unk78 * 2.0f;
		if (position.m_section->m_unk8C < 0)
		{
			best -= offset;
			if (best < low)
				best = low;
		}
		else
		{
			best += offset;
			if (best > high)
				best = high;
		}
		m_unk44 = steering.Unk40aaf0(m_driver, low, high, position.m_side, best, width);
		m_unk54 = section->GetPoint(t, m_unk48);
	}
	if (steering.m_unk3D8 < 0.001f || steering.m_unk3A0 || steering.m_unk3A4)
		state = 2;
	else if (steering.m_unk3D0 >= 1.0f)
		state = 3;
	if (m_unk28 == 0 && steering.m_unk3E0 && steering.m_unk3E0 != position.m_section->m_unk88)
	{
		m_unk28 = 5000;
		if (GetRandomFloat() < m_driver->m_unk500[m_driver->m_unk66C].m_bumpAggression)
			state = 5;
	}
	FollowSide();
	SetState(state);
}

// FUNCTION: FLATOUT 0x00405400
// name: inferred - aims 5 metres ahead at the point of the manoeuvre and leads around the other cars on the way
void AIManoeuvre::Unk405400()
{
	const Vector3 &position = m_driver->m_motion.m_position;
	Vector3 direction;
	direction.SetDifference(m_unk60[0].m_position, position);
	float distance = direction.Length();
	if (distance < 1.0f)
		return;
	direction *= 1.0f / distance;
	Vector3 away;
	away.Clear();
	Vector3 around;
	around.Clear();
	float range = Minimum(distance, 20.0f);
	Race *race = g_race;
	int count = race->GetNumPlayers();
	for (int i = 0; i < count; i++)
	{
		const Player *other = race->GetPlayer(i);
		if (other == m_driver || other == m_unk50)
			continue;
		Vector3 d;
		d.SetDifference(position, other->m_motion.m_position);
		if (d.Dot(direction) >= 1.0f)
			continue;
		float length = d.Length();
		if (length < 1.0f || length > range)
			continue;
		d *= 1.0f / length;
		Vector3 side;
		side.Clear();
		length -= 2.5f;
		if (0.1f > length)
			length = 0.1f;
		float cosine = d.Dot(direction);
		if (-cosine >= 0.95f)
			length *= 0.5f;
		if (d.Dot(other->m_motion.m_unk24) >= 0.95f)
			length *= 0.5f;
		if (cosine <= -0.86f)
		{
			Vector3 normal;
			SetCross(normal, d, direction);
			if (normal.y <= 0.0f)
				SetCross(side, d, Vector3(0.0f, 1.0f, 0.0f));
			else
				SetCross(side, Vector3(0.0f, 1.0f, 0.0f), d);
		}
		float weight = Minimum(1.0f / length - 1.0f / range, 1.0f);
		away.SetScaledSum(d, weight, away);
		around.SetScaledSum(side, weight, around);
	}
	direction.SetSum(direction, away);
	direction.SetSum(direction, around);
	m_unk54.SetScaledSum(direction, 5.0f, position);
}

// FUNCTION: FLATOUT 0x00405930
// name: inferred - enters the drivers within 6 metres into the 3 x 3 grid around the car, one bit for every used field
int AIManoeuvre::UpdateFollow()
{
	for (int i = 0; i < 9; i++)
		m_unk60[i].m_driver = 0;

	int count = g_race->GetNumPlayers();
	const DriverMotion &motion = m_driver->m_motion;
	for (int i = 0; i < count; i++)
	{
		Player *driver = g_race->GetPlayer(i);
		if (driver == m_driver)
			continue;
		Vector3 d = driver->m_motion.m_position - motion.m_position;
		float side = d.Dot(motion.m_unk18);
		float front = d.Dot(motion.m_unkC);
		if (fabsf(side) <= 6.0f && fabsf(front) <= 6.0f)
		{
			int right = (int)((side + 6.0f + 1.5f) * 0.25f);
			int back = (int)((front + 6.0f - 1.5f) * 0.25f);
			int ahead = (int)((front + 6.0f + 1.5f) * 0.25f);
			int left = (int)((side + 6.0f - 1.5f) * 0.25f);
			int minColumn = ClampInt(left, 0, 2);
			int maxColumn = ClampInt(right, 0, 2);
			int minRow = ClampInt(back, 0, 2);
			int maxRow = ClampInt(ahead, 0, 2);
			for (int row = 2 - maxRow; row <= 2 - minRow; row++)
			{
				for (int column = minColumn; column <= maxColumn; column++)
					m_unk60[row * 3 + column].m_driver = driver;
			}
		}
	}

	int flags = 0;
	for (int i = 0; i < 9; i++)
	{
		if (m_unk60[i].m_driver)
			flags |= 1 << i;
	}
	return flags;
}

// FUNCTION: FLATOUT 0x00405c10
// name: inferred - the nearest driver that is 2 to 30 metres ahead and not too far to one side
Player *AIManoeuvre::FindDriverAhead()
{
	const Player *own = m_driver;
	Player *best = 0;
	float nearest = 30.0f;
	for (Player **p = g_driverList->m_drivers.Begin(); p != g_driverList->m_drivers.End(); p++)
	{
		Player *driver = *p;
		if (driver == own)
			continue;
		Vector3 d = driver->m_motion.m_position - own->m_motion.m_position;
		float ahead = d.Dot(own->m_motion.m_unkC);
		if (ahead <= 2.0f || ahead > nearest)
			continue;
		if (fabsf(d.Dot(own->m_motion.m_unk18) * 2.5f) > ahead)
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
	const Player *own = m_driver;
	Player *best = 0;
	float bestValue = 0.0f;
	float limit = distance * distance;
	for (Player **p = g_driverList->m_drivers.Begin(); p != g_driverList->m_drivers.End(); p++)
	{
		Player *driver = *p;
		if (driver == own)
			continue;
		Vector3 d = driver->m_motion.m_position - own->m_motion.m_position;
		float square = d.Dot(d);
		if (square > limit)
		{
			d *= 1.0f / sqrtf(square);
			float front = Maximum(0.0f, d.Dot(own->m_motion.m_unk24));
			float slower = Minimum(1.0f, Maximum(0.0f, (own->m_motion.m_unk54 - driver->m_motion.m_unk54) * 0.1f));
			float value;
			if (driver->m_unk328 == 1)
				value = front * slower * 1.5f;
			else
				value = front * slower;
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
	PointerList<Player *> &drivers = g_driverList->m_drivers;
	int count = drivers.GetCount();
	if (count <= 1)
		return 0;
	int index = GetRandom() % count;
	Player *driver = drivers[index];
	if (driver == m_driver)
		driver = drivers[(index + 1) % count];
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
	Player *driver = FindDriver(distance);
	if (!driver)
		driver = GetRandomDriver();
	m_unk50 = driver;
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
		|| m_unk50->m_motion.m_position.Length() > g_driverList->m_unk9C14 - 2.0f)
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

// FUNCTION: FLATOUT 0x00406200
// name: inferred - chooses a target up to 30 metres away in a direction without other drivers
void AIManoeuvre::Unk406200()
{
	int flags = UpdateFollow();
	const Player *driver = m_driver;
	float distance = g_driverList->m_unk9C14 - driver->m_motion.m_position.Length();
	if (distance < 20.0f)
	{
		m_unk60[0].m_position.Clear();
		return;
	}
	float length = Minimum(distance, 30.0f);
	Vector3 position = driver->m_motion.m_position;
	Vector3 front = driver->m_motion.m_unkC * length;
	Vector3 side = driver->m_motion.m_unk18 * length;
	if (!(flags & 0xAA))
		position += front;
	else
	{
		if (flags & 2)
			position -= front;
		if (flags & 0x80)
			position += front;
		if (flags & 8)
			position += side;
		if (flags & 0x20)
			position -= side;
	}
	m_unk60[0].m_position = position;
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
		if (d.x * d.x + d.y * d.y + d.z * d.z < 25.0f)
			state = 6;
	}
	SetState(state);
}
