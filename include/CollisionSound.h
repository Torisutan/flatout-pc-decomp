// Sounds of collisions between two materials.
// File name: string - "CollisionSoundTypes" 0x65d6f4 is the script table that 0x40c560 reads.
#ifndef COLLISIONSOUND_H
#define COLLISIONSOUND_H

#include <string>

enum
{
	NUM_COLLISION_PARTNERS = 2,	// name: inferred - 0x40d270 and 0x40d930 run over the same two tables
	NUM_SPECIAL_SOUNDS = 6		// name: inferred - 0x40c560 loads six by name, Headlights to RagdollEjectFemale
};

// name: inferred - the loudest collision of one type since the last update, 0x40d930 fills it and 0x40d320 plays it
struct CollisionSoundState
{
	float m_position[3];	// +0x00
	int m_delay;			// +0x0C
	int m_level;			// +0x10
	float m_gain;			// +0x14
};

// name: inferred - the same for the sounds that belong to no pair of materials
struct SpecialSoundState
{
	int m_unk0;				// +0x00
	int m_level;			// +0x04
	int m_unk8;				// +0x08
	int m_unkC;				// +0x0C
};

extern SpecialSoundState g_specialSounds[NUM_SPECIAL_SOUNDS];	// 0x006a7cf4
extern CollisionSoundState *g_collisionStates[NUM_COLLISION_PARTNERS];	// 0x006a7f18
extern unsigned int g_numCollisionTypes;	// 0x006a7f28
extern std::string *g_collisionTypeNames;	// 0x006a7f2c

int FindCollisionSoundType(const char *name);
void ResetCollisionSounds();

#endif
