// File name: inferred (functions 0x40d1f0 and 0x40d270, see CollisionSound.h).
#include <string.h>
#include "CollisionSound.h"

SpecialSoundState g_specialSounds[NUM_SPECIAL_SOUNDS];
CollisionSoundState *g_collisionStates[NUM_COLLISION_PARTNERS];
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
