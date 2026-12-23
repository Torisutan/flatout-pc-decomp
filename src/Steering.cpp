// File name: inferred (functions 0x40a2a0..0x40aa90 in address order).
#include "Steering.h"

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
