// File name: inferred (functions 0x40a2a0..0x40aa90 in address order).
#include <stdlib.h>
#include "AIDriver.h"
#include "Car.h"
#include "DriverList.h"
#include "Game.h"
#include "Race.h"
#include "Steering.h"
#include "VectorTools.h"

// FUNCTION: FLATOUT 0x0040a2a0
// name: inferred - clears the slots and all other members
Steering::Steering()
{
	Clear();
	m_unk38C = 0;
	m_unk390 = 0;
	m_unk384 = 0;
	m_unk380 = 0;
	m_unk388 = 0;
	m_unk394 = 0;
	m_unk3D0 = 0;
	m_unk3D4 = 0;
	m_unk3CC = 0;
	m_unk3D8 = 0;
	m_unk3E0 = 0;
	m_unk3A0 = 0;
	m_unk3A4 = 0;
	m_unk398 = 0;
	m_unk3A8 = 0;
	m_unk3AC = 0;
	m_unk3DC = 0;
	m_unk39C = 1.0f;
}

// FUNCTION: FLATOUT 0x0040a320
// name: inferred - sets every slot to its start values
void Steering::Clear()
{
	for (int i = 0; i < NUM_STEERING_SLOTS; i++)
	{
		m_distance[i] = 30.0f;
		m_unk180[i] = 2.0f;
		m_unk80[i] = 0.0f;
		m_unk100[i] = 0.0f;
		m_unk200[i] = 0.0f;
		m_unk280[i] = 0.0f;
	}
}

// FUNCTION: FLATOUT 0x0040a8e0
// name: inferred - 0 when a slot from first to last has something closer than the distance
int Steering::IsRangeFree(int first, int last, float distance)
{
	int isFree = 1;
	for (int i = first; i <= last; i++)
	{
		if ((m_distance[i] < distance && m_unk300[i] < 0.0f) || m_unk180[i] < 1.0f)
		{
			isFree = 0;
			break;
		}
	}
	return isFree;
}

// FUNCTION: FLATOUT 0x0040a360
// name: inferred - rates the slots by the cars ahead and behind, called by 0x406c40
void Steering::Unk40a360(const AIDriver *driver)
{
	Clear();
	if (!driver->m_trackPosition.m_section)
		return;
	float length = g_driverList->m_length;
	float halfLength = length * 0.5f;
	for (int i = 0, count = g_race->GetNumPlayers(); i < count; i++)
	{
		const Player *other = g_race->GetPlayer(i);
		if (other == driver || !other->m_trackPosition.m_section)
			continue;
		float distance = other->m_trackPosition.m_unk28 - driver->m_trackPosition.m_unk28;
		if (distance > halfLength)
			distance -= length;
		else if (distance < -halfLength)
			distance += length;
		float speed = other->m_unk3E0 - driver->m_unk3E0;
		float approach = speed - 1.0f;
		int isClose = 0;
		if (distance < 60.0f && distance > 3.0f && approach < 0.0f)
		{
			float time = (distance - 3.0f) / -approach;
			if (time < 2.0f)
			{
				isClose = 1;
				int last = (int)(other->m_trackPosition.m_unk18 * NUM_STEERING_SLOTS);
				int first = (int)(other->m_trackPosition.m_unk14 * NUM_STEERING_SLOTS);
				for (int slot = first; slot < last; slot++)
				{
					if (time < m_unk180[slot])
						m_unk180[slot] = time;
				}
			}
		}
		if (distance < 40.0f && distance > -20.0f)
		{
			int first = (int)(other->m_trackPosition.m_unk14 * NUM_STEERING_SLOTS);
			int last = (int)(other->m_trackPosition.m_unk18 * NUM_STEERING_SLOTS);
			if (distance > 0.0f)
			{
				speed -= 2.0f;
				if (speed > 0.0f)
					speed *= 0.125f;
				else
					speed *= 0.2f;
				LimitTo(speed, -1.0f, 1.0f);
				float weight = (40.0f - distance) * 0.025f;
				for (int slot = first; slot < last; slot++)
				{
					if (distance < m_distance[slot])
						m_distance[slot] = distance;
					float value;
					if (isClose)
						speed = value = -1.0f;
					else
						value = weight * speed;
					if (m_unk100[slot] * m_unk80[slot] == 0.0f || value < m_unk100[slot] * m_unk80[slot])
					{
						m_unk100[slot] = weight;
						m_unk80[slot] = speed;
					}
				}
			}
			else
			{
				speed += 1.0f;
				if (speed > 0.0f)
				{
					speed *= 0.2f;
					float weight = (-20.0f - distance) * -0.05f;
					for (int slot = first; slot < last; slot++)
					{
						if (weight > m_unk280[slot])
						{
							m_unk280[slot] = weight;
							m_unk200[slot] = speed;
						}
					}
				}
			}
		}
	}
	if (m_unk394)
	{
		for (int slot = 0; slot < NUM_STEERING_SLOTS; slot++)
		{
			float value = m_unk100[slot] * m_unk80[slot];
			if (value >= 0.0f)
				value += m_unk280[slot] * m_unk200[slot];
			m_unk300[slot] = value;
		}
	}
	else
	{
		for (int slot = 0; slot < NUM_STEERING_SLOTS; slot++)
			m_unk300[slot] = m_unk100[slot] * m_unk80[slot];
	}
}

// FUNCTION: FLATOUT 0x0040a940
// name: inferred - adds 0.25 to the slots the car would cover with its middle at the side
void Steering::Unk40a940(const AIDriver *driver, float side)
{
	float half = (driver->m_trackPosition.m_unk18 - driver->m_trackPosition.m_unk14) * 0.5f;
	int first = (int)((side - half) * 32.0f);
	int end = (int)((side + half) * 32.0f);
	if (first < 0)
		first = 0;
	if (end > NUM_STEERING_SLOTS)
		end = NUM_STEERING_SLOTS;
	for (int i = first; i < end; i++)
	{
		float value = m_unk300[i] + 0.25f;
		if (value > 1.0f)
			value = 1.0f;
		m_unk300[i] = value;
	}
}

// FUNCTION: FLATOUT 0x0040aa90
// name: inferred - sum of the values around a slot
float SumSlots(const float *values, int slot, int radius)
{
	int first = slot - radius;
	int end = slot + radius + 1;
	if (first < 0)
		first = 0;
	if (end >= NUM_STEERING_SLOTS)
		end = NUM_STEERING_SLOTS;
	float sum = 0.0f;
	for (int i = first; i < end; i++)
		sum += values[i];
	return sum;
}

// FUNCTION: FLATOUT 0x0040aaf0
// name: inferred - the side to steer to: the best one when its slots are free, else the slot with the highest sum around it
float Steering::Unk40aaf0(const AIDriver *driver, float low, float high, float side, float best, float width)
{
	if (m_unk394)
		Unk40a940(driver, best);
	float left = m_unk398;
	float right = m_unk39C;
	if (left > side)
		left = side;
	else if (m_unk3A0)
		left = side;
	if (right < side)
		right = side;
	else if (m_unk3A4)
		right = side;
	if (left > high)
		low = high;
	else if (right < low)
		high = low;
	else
	{
		if (left < low)
			left = low;
		if (right > high)
			right = high;
		high = right;
		low = left;
	}
	m_unk38C = low;
	m_unk390 = high;
	m_unk380 = best;
	m_unk388 = side;
	if (best > high)
		best = high;
	else if (best < low)
		best = low;
	float halfWidth = driver->m_car->m_body.m_box.m_halfSize.x / width;
	int first = (int)((best - halfWidth - 1.0f) * 32.0f);
	int last = (int)((best + halfWidth + 1.0f) * 32.0f);
	if (first < 0)
		first = 0;
	if (last > NUM_STEERING_SLOTS - 1)
		last = NUM_STEERING_SLOTS - 1;
	if (!m_unk394 && IsRangeFree(first, last, 15.0f))
	{
		m_unk384 = best;
		return best;
	}
	int radius = (int)(halfWidth + 1.0f);
	if (radius == 0)
		radius = 1;
	int lowSlot = (int)(low * 32.0f);
	int highSlot = (int)(high * 32.0f);
	int bestSlot = (int)(best * 32.0f);
	int sideSlot = (int)(side * 32.0f);
	if (sideSlot < lowSlot)
		sideSlot = lowSlot;
	else if (sideSlot > highSlot)
		sideSlot = highSlot;
	if (bestSlot < lowSlot)
		bestSlot = lowSlot;
	else if (bestSlot > highSlot)
		bestSlot = highSlot;
	float highest = -1000.0f;
	int smallest = NUM_STEERING_SLOTS + 1;
	int slot = lowSlot;
	int direction = driver->m_trackPosition.m_section->m_unk8C;
	int end;
	if (direction == 1)
		end = highSlot;
	else
		end = lowSlot - 1;
	int i;
	for (i = bestSlot; i != end; i += direction)
	{
		int distance = (abs(i - sideSlot) >> 1) + (abs(i - bestSlot) >> 1);
		float sum = SumSlots(m_unk300, i, radius);
		if (sum > highest || (sum == highest && distance < smallest))
		{
			highest = sum;
			slot = i;
			smallest = distance;
		}
	}
	direction = -direction;
	if (direction == 1)
		end = highSlot;
	else
		end = lowSlot - 1;
	for (i = bestSlot; i != end; i += direction)
	{
		int distance = (abs(i - sideSlot) >> 1) + (abs(i - bestSlot) >> 1);
		float sum = SumSlots(m_unk300, i, radius);
		if (sum > highest || (sum == highest && distance < smallest))
		{
			highest = sum;
			slot = i;
			smallest = distance;
		}
	}
	m_unk384 = (slot + 0.5f) * (1.0f / NUM_STEERING_SLOTS);
	return m_unk384;
}

// FUNCTION: FLATOUT 0x0040aef0
// name: inferred - looks at the cars around this one: which sides of the track they take, how soon this car reaches one ahead, and which direction it
// can keep beside them. The original has inline assembly for the cross products, written in C++, stays OPEN
void Steering::Unk40aef0(const AIDriver *driver)
{
	m_unk3A0 = 0;
	m_unk3A4 = 0;
	m_unk3A8 = 0.0f;
	m_unk3AC = 0.0f;
	m_unk398 = 0.0f;
	m_unk39C = 1.0f;
	m_unk3D4 = 0;
	m_unk3DC = 0.0f;
	m_unk3E0 = 0;
	m_unk3E4 = 0.0f;
	m_unk3C8 = 100.0f;
	m_unk3CC = 0.0f;
	const TrackPosition &position = driver->m_trackPosition;
	if (!position.m_section)
		return;

	const RigidBody *body = &driver->m_car->m_body;
	float front = body->m_box.m_halfSize.z + body->m_box.m_center.z;
	float back = body->m_box.m_center.z - body->m_box.m_halfSize.z;
	float length = g_driverList->m_length;
	float halfLength = length * 0.5f;
	Vector3 up(0.0f, 1.0f, 0.0f);
	Vector3 direction2;
	SetCross(direction2, up, driver->m_motion.m_unkC);
	Vector3 direction1(-direction2.x, -direction2.y, -direction2.z);
	float sideSpeed = driver->m_unk3E4 / position.m_section->m_unk78;
	int isCloseAhead = 0;
	int isAhead = 0;
	int isBehind = 0;
	float nearestSide = 1.0f;
	float shortestTime = 2.0f;
	for (int i = 0, count = g_race->GetNumPlayers(); i < count; i++)
	{
		const Player *other = g_race->GetPlayer(i);
		if (other == driver || !other->m_trackPosition.m_section)
			continue;
		const TrackPosition &otherPosition = other->m_trackPosition;
		float distance = otherPosition.m_unk28 - position.m_unk28;
		if (distance > halfLength)
			distance -= length;
		else if (distance < -halfLength)
			distance += length;
		float speed = other->m_unk3E0 - driver->m_unk3E0;
		if (distance > 0.0f && distance < 18.0f)
		{
			isAhead = 1;
			if (distance < 15.0f && speed < 0.0f)
				isCloseAhead = 1;
		}
		if (distance < -3.0f && distance > -15.0f && speed > -1.0f)
			isBehind = 1;

		// the car ahead is reached in less than two seconds and is then in the way
		float approach = speed - 1.0f;
		if (distance < 60.0f && distance > 3.0f && approach < 0.0f)
		{
			float time = -((distance - 3.0f) / approach);
			if (time < 2.0f)
			{
				float otherMove = other->m_unk3E4 / otherPosition.m_section->m_unk78 * time;
				float move = time * sideSpeed;
				if (move + position.m_unk18 >= otherMove + otherPosition.m_unk14 && move + position.m_unk14 <= otherMove + otherPosition.m_unk18)
				{
					if (otherPosition.m_side < position.m_side)
					{
						if (otherPosition.m_unk18 > m_unk398)
							m_unk398 = otherPosition.m_unk18;
					}
					else if (otherPosition.m_unk14 < m_unk39C)
						m_unk39C = otherPosition.m_unk14;
					if (time < shortestTime)
						shortestTime = time;
				}
			}
		}

		const RigidBody *otherBody = &other->m_car->m_body;
		float otherFront = otherBody->m_box.m_halfSize.z + otherBody->m_box.m_center.z;
		float otherBack = otherBody->m_box.m_center.z - otherBody->m_box.m_halfSize.z;
		float gap = distance - front + otherBack;
		if (gap < -0.1f && distance > -2.0f)
		{
			if (otherPosition.m_side < position.m_side)
			{
				if (otherPosition.m_unk18 > m_unk398)
					m_unk398 = otherPosition.m_unk18;
			}
			else if (otherPosition.m_unk14 < m_unk39C)
				m_unk39C = otherPosition.m_unk14;
		}

		// the nearest car right beside this one
		if (distance > -1.5f && distance < 1.5f)
		{
			float side = otherPosition.m_side - position.m_side;
			if (fabsf(otherPosition.m_section->m_unk78 * otherPosition.m_side - position.m_section->m_unk78 * position.m_side) < 6.0f)
			{
				side = fabsf(side);
				if (side < nearestSide)
				{
					nearestSide = side;
					m_unk3E4 = otherPosition.m_side;
					if (otherPosition.m_side < position.m_side)
						m_unk3E0 = -1;
					else
						m_unk3E0 = 1;
				}
			}
		}

		if (position.m_unk14 - otherPosition.m_unk18 > 0.07f || otherPosition.m_unk14 - position.m_unk18 > 0.07f)
			continue;
		if (gap < 1.0f && gap >= -0.3f)
		{
			float value = 1.0f;
			if (gap >= 0.0f)
				value -= gap;
			if (value > m_unk3DC)
				m_unk3DC = value;
		}
		if (speed > 0.0f && gap > 0.2f)
			continue;
		float range = front - otherBack;
		if (range + 1.0f <= distance || distance <= -3.5f)
			continue;
		if (distance > 0.0f)
		{
			float limit = front;
			if (other->m_unk328 == 1)
				limit = front * 0.0f;
			if (distance <= limit)
			{
				int curve = otherPosition.m_section->m_unk88;
				if (curve < 0)
				{
					if (otherPosition.m_side >= position.m_side)
						continue;
				}
				else if (curve > 0)
				{
					if (otherPosition.m_side <= position.m_side)
						continue;
				}
			}
		}
		else
		{
			int curve = position.m_section->m_unk88;
			if (!curve)
				continue;
			float limit = otherFront;
			if (other->m_unk328 == 1)
				limit = otherFront - back * 0.0f;
			if (-limit >= distance)
				continue;
			if (curve < 0)
			{
				if (otherPosition.m_side >= position.m_side)
					continue;
			}
			else if (otherPosition.m_side <= position.m_side)
				continue;
		}

		const Vector3 &otherDirection = other->m_motion.m_unk24;
		float sameWay = driver->m_motion.m_unk24.Dot(otherDirection);
		float closeness = 1.0f - fabsf(distance) / range;
		if (closeness > 1.0f)
			closeness = 1.0f;
		if (sameWay < 0.0f)
			continue;
		float otherSideSpeed = other->m_unk3E4 - driver->m_unk3E4;
		Vector3 cross;
		if (otherPosition.m_side < position.m_side)
		{
			SetCross(cross, direction1, otherDirection);
			if (closeness > m_unk3A8)
				m_unk3A8 = closeness;
			if (cross.y > 0.0f && otherSideSpeed > -1.0f)
			{
				direction1 = otherDirection;
				m_unk3A0 = 1;
			}
		}
		else
		{
			SetCross(cross, direction2, otherDirection);
			if (closeness > m_unk3AC)
				m_unk3AC = closeness;
			if (cross.y < 0.0f && otherSideSpeed < 0.5f)
			{
				direction2 = otherDirection;
				m_unk3A4 = 1;
			}
		}
	}

	m_unk3B0 = direction1;
	m_unk3BC = direction2;
	if (isCloseAhead)
	{
		m_unk3D0 += 0.01f;
		if (m_unk3D0 > 1.0f)
			m_unk3D0 = 1.0f;
	}
	else
	{
		m_unk3D0 += isAhead ? -0.0025f : -0.01f;
		if (m_unk3D0 < 0.0f)
			m_unk3D0 = 0.0f;
	}
	if (isBehind)
	{
		m_unk3D8 += 0.04f;
		if (m_unk3D8 > 1.0f)
			m_unk3D8 = 1.0f;
	}
	else
	{
		m_unk3D8 -= 0.005f;
		if (m_unk3D8 < 0.0f)
			m_unk3D8 = 0.0f;
	}
	if (shortestTime < 2.0f)
	{
		m_unk3C8 = shortestTime * driver->m_unk3E0;
		m_unk3CC = 1.0f - shortestTime * 0.5f;
	}
}
