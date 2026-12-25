// Sounds of collisions between two materials.
// File name: string - "CollisionSoundTypes" 0x65d6f4 is the script table that 0x40c560 reads.
#ifndef COLLISIONSOUND_H
#define COLLISIONSOUND_H

#include "GameString.h"
#include "RefCounted.h"
#include "Sound.h"
#include "DynamicObject.h"
#include "VectorMath.h"

enum
{
	NUM_COLLISION_PARTNERS = 2,	// name: inferred - 0x40d270 and 0x40d930 run over the same two tables
	NUM_SPECIAL_SOUNDS = 6		// name: inferred - 0x40c560 loads six by name, Headlights to RagdollEjectFemale
};

// name: inferred - the loudest collision of one type since the last update, 0x40d930 fills it and 0x40d320 plays it
struct CollisionSoundState
{
	~CollisionSoundState() {}	// 0x40d050 frees the array with its counter in front

	Vector3 m_position;		// +0x00
	int m_delay;			// +0x0C
	int m_level;			// +0x10
	float m_gain;			// +0x14
};

// name: inferred - the same for the sounds that belong to no pair of materials
struct SpecialSoundState
{
	RigidBody *m_body;		// +0x00, the sound is where this body is
	int m_delay;			// +0x04
	int m_level;			// +0x08
	int m_wait;				// +0x0C, time until the sound starts
};

// name: inferred - what the physics passes to the callback 0x40d930
struct CollisionContact
{
	Vector3 m_position;				// +0x00
	float m_force;					// +0x0C
	unsigned short m_material1;		// +0x10
	unsigned short m_material2;		// +0x12
};

// name: inferred - a sample several types can share
// VTABLE: FLATOUT 0x0065d9b8
class CollisionSample : public RefCounted
{
public:
	explicit CollisionSample(unsigned int sample) : m_sample(sample) {}

	// name: inferred - expanded twice in 0x40d320, starts paused; 0 when there is no channel
	int Start()
	{
		if (m_sample <= g_numSamples)
		{
			FSOUND_SAMPLE *data = g_samples[m_sample].m_sample;
			if (data)
			{
				int channel = FSOUND_PlaySoundEx(FSOUND_FREE, data, 0, true);
				return channel == -1 ? 0 : channel;
			}
		}
		return 0;
	}
	// name: inferred - inlined in 0x40d050
	void Release()
	{
		if (--m_references <= 0)
			delete this;
	}

	unsigned int m_sample;	// +0x08
};

// name: inferred - expanded twice in 0x40d320, the sound waits for its position; 0 when there is no sample or no channel
inline int StartCollisionSample(CollisionSample *sample, int volume, int frequency)
{
	if (sample)
	{
		int channel = sample->Start();
		if (channel)
		{
			FSOUND_SetVolume(channel, volume);
			FSOUND_SetFrequency(channel, frequency);
		}
		return channel;
	}
	return 0;
}

// name: inferred - samples of one type, sorted by force. 0x40d050 releases them.
struct CollisionSoundType
{
	// name: inferred - expanded twice in 0x40c560, which takes the address of each entry once
	void ClearSamples()
	{
		m_numLevels = 0;
		m_unk40 = 0;
		m_unk44 = NULL;
	}
	// name: inferred - expanded twice in 0x40d050
	void ReleaseSample(int level)
	{
		if (m_samples[level])
		{
			m_samples[level]->Release();
			m_samples[level] = NULL;
		}
	}

	int m_numLevels;				// +0x00
	int m_delay;					// +0x04, time until the next sound of the type
	float m_volumes[4];				// +0x08
	CollisionSample *m_samples[4];	// +0x18
	float m_minForce[4];			// +0x28
	float m_pitchRange;				// +0x38, largest random change of the frequency
	float m_volumeRange;			// +0x3C, largest random loss of volume
	unsigned int m_unk40;			// +0x40, number of samples at m_unk44
	unsigned int *m_unk44;			// +0x44, samples played as well when the product version is 2
	float m_unk48;					// +0x48, their pitch
};

extern SpecialSoundState g_specialSounds[NUM_SPECIAL_SOUNDS];	// 0x006a7cf0
extern CollisionSoundType g_specialTypes[NUM_SPECIAL_SOUNDS];	// 0x006a7d50
extern CollisionSoundState *g_collisionStates[NUM_COLLISION_PARTNERS];	// 0x006a7f18
extern CollisionSoundType *g_collisionTypes[NUM_COLLISION_PARTNERS];	// 0x006a7f20
extern int g_numCollisions;	// 0x006bff48
extern unsigned int g_numCollisionTypes;	// 0x006a7f28
extern String *g_collisionTypeNames;	// 0x006a7f2c

int FindCollisionSoundType(const char *name);
void LoadCollisionSounds(const char *fileName);	// 0x0040c560
void ResetCollisionSounds();
void FreeCollisionSounds();
void PlayCollisionSounds(int time);
void AddSpecialSound(int sound, RigidBody *body, float force);
void AddCollisionSound(const CollisionContact *contact);

#endif
