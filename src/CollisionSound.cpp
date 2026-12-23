// File name: inferred (functions 0x40d1f0 and 0x40d270, see CollisionSound.h).
#include <string.h>
#include "CollisionSound.h"

SpecialSoundState g_specialSounds[NUM_SPECIAL_SOUNDS];
CollisionSoundState *g_collisionStates[NUM_COLLISION_PARTNERS];
CollisionSoundType *g_collisionTypes[NUM_COLLISION_PARTNERS];
int g_numCollisions;
unsigned int g_numCollisionTypes;
std::string *g_collisionTypeNames;

// FUNCTION: FLATOUT 0x0040d1f0
// name: inferred - number of a type counted from 1, called with "Male" and "Female"; 0 when there is no such type
int FindCollisionSoundType(const char *name)
{
	for (unsigned int i = 0; i < g_numCollisionTypes; i++)
	{
		if (strcmp(name, g_collisionTypeNames[i].c_str()) == 0)
			return i + 1;
	}
	return 0;
}

// FUNCTION: FLATOUT 0x0040d270
// name: inferred - forgets all collisions that wait for their sound
void ResetCollisionSounds()
{
	for (int partner = 0; partner < NUM_COLLISION_PARTNERS; partner++)
	{
		for (unsigned int i = 0; i < g_numCollisionTypes; i++)
		{
			g_collisionStates[partner][i].m_delay = 0;
			g_collisionStates[partner][i].m_level = -1;
		}
	}
	for (int i = 0; i < NUM_SPECIAL_SOUNDS; i++)
	{
		g_specialSounds[i].m_unk0 = 0;
		g_specialSounds[i].m_level = -1;
		g_specialSounds[i].m_unk8 = 0;
	}
}

// FUNCTION: FLATOUT 0x0040d930
// name: inferred - callback of the physics for every contact, remembers the loudest one of each type
void AddCollisionSound(const CollisionContact *contact)
{
	unsigned short material1 = contact->m_material1;
	if (material1 == 0)
		return;
	unsigned short material2 = contact->m_material2;
	if (material2 == 0)
		return;
	if (!IsNearListener(contact->m_position, contact->m_force, 6400.0f))
		return;
	g_numCollisions++;
	int type1 = material1 - 1;
	int type2 = material2 - 1;
	for (int partner = 0; partner < NUM_COLLISION_PARTNERS; partner++)
	{
		int other;
		if (type1 == partner)
			other = type2;
		else if (type2 == partner)
			other = type1;
		else
			continue;
		CollisionSoundType &type = g_collisionTypes[partner][other];
		CollisionSoundState &state = g_collisionStates[partner][other];
		if (state.m_delay > 0)
			return;
		float force = contact->m_force;
		int level = -1;
		for (int i = 0; i < type.m_numLevels; i++)
		{
			if (force >= type.m_minForce[i])
				level = i;
			else
				break;
		}
		if (level > state.m_level)
		{
			state.m_level = level;
			state.m_gain = force / type.m_minForce[level];
			state.m_position = contact->m_position;
		}
		return;
	}
}
