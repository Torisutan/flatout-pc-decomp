// Sound samples, menu sounds and the sound banks of a car.
// File name: inferred (functions 0x410660..0x410950 and 0x411a30..0x4124c0 share the sample table).
#ifndef SOUND_H
#define SOUND_H

#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <string>
#include "Bfs.h"
#include "FMOD.h"
#include "GameString.h"
#include "SoundMath.h"
#include "VectorMath.h"

enum
{
	MAX_LISTENERS = 4	// name: inferred - 0x6c0158 to 0x6c0188, one per player on the screen
};

enum
{
	MAX_SAMPLES = 256,		// name: inferred - the table 0x6ab450 ends where its counter 0x6b0450 starts
	MAX_BANK_SOUNDS = 32,	// name: inferred - the entries of SoundBank end where its voices start
	MAX_BANK_VOICES = 8		// name: inferred - the voices of the bank at +0xE8 in the car sound end where its member +0x9B4 starts
};

// name: string - registered for scripts as MENUSFX_MOVE, MENUSFX_SELECT, MENUSFX_BACK and MENUSFX_ERROR in 0x411900
enum
{
	MENUSFX_MOVE,
	MENUSFX_SELECT,
	MENUSFX_BACK,
	MENUSFX_ERROR,
	NUM_MENUSFX
};

// name: inferred - a loaded FMOD sample, entry of the table that 0x411bc0 fills
struct Sample
{
	FSOUND_SAMPLE *m_sample;	// +0x00
	char m_name[48];			// +0x04
	int m_flags;				// +0x34
	int m_frequency;			// +0x38
	int m_unk3C;				// +0x3C
	int m_priority;				// +0x40
	int m_volume;				// +0x44
	float m_minDistance;		// +0x48
	int m_bankIndex;			// +0x4C
};

// name: inferred - entry of the list that 0x411570 reads when all samples are in one bank file
struct SampleBankEntry
{
	char m_name[48];			// +0x00
	int m_index;				// +0x30
};

typedef void (*SoundCallback)();	// name: inferred - type unknown, 0x411a90 stores a function that does nothing

extern const char *g_lowRateSoundPath;	// 0x0068b6ac, below 44000 Hz
extern const char *g_soundPath;	// 0x0068b6b0
extern const char *g_currentSoundPath;	// 0x006bff7c
extern SoundCallback g_unk6C007C;	// 0x006c007c
extern SoundCallback g_unk6C0080;	// 0x006c0080
extern int g_sfxMasterVolume;	// 0x0068b6a4
extern bool g_sfxMuted;	// 0x006bff70
extern int g_numListeners;	// 0x006bff74
extern Vector3 g_listenerPositions[MAX_LISTENERS];	// 0x006c0158
extern String g_menuSampleNames[NUM_MENUSFX];	// 0x006c0188
extern int g_menuSoundChannel;	// 0x006bff80
extern unsigned int g_menuSamples[NUM_MENUSFX];	// 0x006a8038
extern char g_sampleFile[MAX_PATH];	// 0x006a7f30
extern int g_useSampleBank;	// 0x006a8034
extern SampleBankEntry g_sampleBank[MAX_SAMPLES];	// 0x006a8048
extern int g_numSampleBankEntries;	// 0x006ab448
extern int g_useSoundVelocity;	// 0x0068b6a8
extern Sample g_samples[MAX_SAMPLES];	// 0x006ab450
extern unsigned int g_numSamples;	// 0x006b0450
extern const unsigned int g_sampleModes[4];	// 0x006597d8, selected by Sample::m_flags
extern FMUSIC_MODULE *g_sampleBankFile;	// 0x006bff78, all samples in one file

// name: inferred - expanded in 0x411d40: FMOD answers -2 while it reads the file and 0 when it is done
inline int WaitForSampleBank()
{
	int state;
	do
	{
		if (g_readCallback)
			g_readCallback();
		state = FMUSIC_GetOpenState(g_sampleBankFile);
	} while (state == -2);
	return state;
}

// name: inferred - inlined in 0x410680 and 0x4106e0, standalone at 0x412220
void SetSampleMinDistance(unsigned int sample, float distance);
void SetListeners(const Vector3 *positions, int count);
bool IsNearListener(const Vector3 &position, float loudness, float range);
void InitSound(int output, int driver, int mixRate, int speakerMode, int hardware);
// two empty functions: 0x411a90 loads the address twice, the linker of the original merged them with other empty ones
void UnkCallback1();	// 0x0044b5a0
void UnkCallback2();	// 0x0044b5a0
void LoadSampleBank(const char *fileName);	// 0x00411570
void LoadMenuSampleNames(const char *fileName);	// 0x004116e0
void LoadMenuSounds();	// 0x00411d40, name: inferred - ends the music and all sounds, calls LoadMenuSamples and reads the files
void LoadMenuSamples();
unsigned int LoadSample(const char *name, int flags);
void StartMenuSound(int sound);
void UpdateSound();

void RegisterSoundScript();

// name: inferred - starts a sample paused on any free channel, 0 when that fails. Inlined in 0x412430.
inline int StartSample(unsigned int sample)
{
	if (sample > g_numSamples)
		return 0;
	FSOUND_SAMPLE *data = g_samples[sample].m_sample;
	if (!data)
		return 0;
	int channel = FSOUND_PlaySoundEx(FSOUND_FREE, data, 0, true);
	if (channel == -1)
		return 0;
	return channel;
}

// name: inferred - inlined in 0x40fdf0 and 0x4104a0. A volume of -1 keeps the defaults of the sample.
// evidence: 0x0040fdf0 and 0x004104a0 expand it, there is no copy of its own that is called. Only likely: a plain form that matches replaces it
__forceinline int PlaySample(unsigned int sample, int volume)
{
	if (sample <= g_numSamples)
	{
		FSOUND_SAMPLE *data = g_samples[sample].m_sample;
		if (data)
		{
			int channel;
			if (volume == -1)
			{
				channel = FSOUND_PlaySound(FSOUND_FREE, data);
				printf("** PlaySound: %s -> channel %d\n", g_samples[sample].m_name, channel);
			}
			else
			{
				channel = FSOUND_PlaySoundEx(FSOUND_FREE, data, 0, true);
				if (channel != -1)
				{
					FSOUND_SetVolume(channel, volume);
					FSOUND_SetPaused(channel, false);
				}
			}
			if (channel != -1)
				return channel;
		}
	}
	return 0;
}

// name: inferred - the same with a start position, inlined in 0x4107c0 with a random one
// evidence: 0x004107c0 and 0x004109b0 expand it, there is no copy of its own that is called. Only likely: a plain form that matches replaces it
__forceinline int PlaySample(unsigned int sample, int volume, int position)
{
	if (sample <= g_numSamples)
	{
		FSOUND_SAMPLE *data = g_samples[sample].m_sample;
		if (data)
		{
			int channel;
			if (volume == -1)
			{
				channel = FSOUND_PlaySound(FSOUND_FREE, data);
				printf("** PlaySound: %s -> channel %d\n", g_samples[sample].m_name, channel);
			}
			else
			{
				channel = FSOUND_PlaySoundEx(FSOUND_FREE, data, 0, true);
				if (channel != -1)
				{
					FSOUND_SetVolume(channel, volume);
					if (position != -1)
						FSOUND_SetCurrentPosition(channel, position);
					FSOUND_SetPaused(channel, false);
				}
			}
			if (channel != -1)
				return channel;
		}
	}
	return 0;
}

// name: inferred - inlined in 0x4106e0 and 0x4107c0
inline void SetSampleVolume(unsigned int sample, int volume)
{
	if (sample <= g_numSamples)
	{
		g_samples[sample].m_volume = volume;
		if (g_samples[sample].m_sample)
			FSOUND_Sample_SetDefaults(g_samples[sample].m_sample, -1, volume, -1, -1);
	}
}

inline void SetSamplePriority(unsigned int sample, int priority)
{
	if (sample <= g_numSamples)
	{
		g_samples[sample].m_priority = priority;
		if (g_samples[sample].m_sample)
			FSOUND_Sample_SetDefaults(g_samples[sample].m_sample, -1, -1, -1, priority);
	}
}

inline int GetSampleFrequency(unsigned int sample)
{
	if (sample <= g_numSamples)
		return g_samples[sample].m_frequency;
	return 0;
}

// name: inferred - inlined in 0x40fcd0 and 0x410950, each with its own test for channel 0
inline void ReleaseChannel(int channel)
{
	if (channel)
		FSOUND_SetReserved(channel, false);
}

inline void StopChannel(int channel)
{
	if (channel)
		FSOUND_StopSound(channel);
}

inline void ReserveChannel(int channel)
{
	if (channel)
		FSOUND_SetReserved(channel, true);
}

inline void SetChannelFrequency(int channel, int frequency)
{
	if (channel)
		FSOUND_SetFrequency(channel, frequency);
}

inline void SetChannelPosition(int channel, const float *position, const float *velocity)
{
	if (channel)
		FSOUND_3D_SetAttributes(channel, position, g_useSoundVelocity ? velocity : 0);
}

// name: inferred - moves a sound that is still playing and tells whether it is, inlined three times in 0x40fa10
inline bool MovePlayingChannel(int channel, const float *position, const float *velocity)
{
	if (!channel)
		return false;
	bool playing = FSOUND_IsPlaying(channel) == 1;
	if (playing)
		FSOUND_3D_SetAttributes(channel, position, g_useSoundVelocity ? velocity : 0);
	return playing;
}

inline void SetChannelVolume(int channel, int volume)
{
	if (channel)
		FSOUND_SetVolume(channel, volume);
}

// name: inferred - a sound that a bank can play. 0x4109b0 moves volume and pitch to their targets and passes them on to the voice.
struct BankSound
{
	char m_name[32];		// +0x00
	float m_volume;			// +0x20
	float m_targetVolume;	// +0x24
	int m_channelVolume;	// +0x28
	int m_voice;			// +0x2C
	float m_pitch;			// +0x30
	float m_targetPitch;	// +0x34
	unsigned int m_sample;	// +0x38
	int m_frequency;		// +0x3C
};

// name: inferred - an FMOD channel reserved for a bank
struct BankVoice
{
	int m_channel;			// +0x00
	int m_volume;			// +0x04
	int m_sound;			// +0x08
	int m_frequency;		// +0x0C
	int m_updates;			// +0x10
};

// name: inferred - a set of sounds that share a few channels, two of them are in the sound objects of a car
class SoundBank
{
public:
	// name: inferred - inlined three times in 0x40de70
	void SetSize(int numSounds, int numVoices)
	{
		m_numVoices = numVoices;
		m_numSounds = numSounds;
		m_volume = 255;
		for (int i = 0; i < m_numSounds; i++)
			m_sounds[i].m_sample = 0;
	}
	// name: inferred - inlined in 0x40ddd0 and 0x4124c0
	void Init(int numSounds, int numVoices)
	{
		m_active = false;
		SetSize(numSounds, numVoices);
		m_minDistance = 5.0f;
	}
	// name: inferred - expanded ten times in 0x40ff60, which reads its members from memory again behind each of these stores
	void SetVolume(int sound, float volume) { m_sounds[sound].m_targetVolume = volume; }
	// name: inferred - inlined in 0x412dc0
	void SetPosition(const float *position)
	{
		m_position[0] = position[0];
		m_position[1] = position[1];
		m_position[2] = position[2];
	}
	// name: inferred - inlined in 0x412dc0
	void SetVelocity(const float *velocity)
	{
		m_velocity[0] = velocity[0];
		m_velocity[1] = velocity[1];
		m_velocity[2] = velocity[2];
	}
	// name: inferred - the same pitch for all sounds, inlined in 0x412dc0
	void SetPitch(float pitch)
	{
		for (int i = 0; i < m_numSounds; i++)
			m_sounds[i].m_targetPitch = pitch;
	}
	void SetSoundName(int sound, const char *name);
	void SetMinDistance(float distance);
	void Load();
	void Start();
	void Stop();
	void Update();

	bool m_active;						// +0x00
	float m_position[3];				// +0x04
	float m_velocity[3];				// +0x10
	int m_numSounds;					// +0x1C
	int m_numVoices;					// +0x20
	int m_volume;						// +0x24
	float m_minDistance;				// +0x28
	BankSound m_sounds[MAX_BANK_SOUNDS];	// +0x2C
	BankVoice m_voices[MAX_BANK_VOICES];	// +0x82C
};

// name: inferred - volume that fades in and out over the range of an input value, five of them are in the engine sound at Car+0x37F8
class SoundFader
{
public:
	float GetVolume(float value);

	float m_gain;			// +0x00
	float m_fadeInStart;	// +0x04
	float m_fadeOutEnd;		// +0x08
	float m_fadeInEnd;		// +0x0C
	float m_fadeOutStart;	// +0x10
	float m_volume;			// +0x14
};

enum
{
	MAX_SURFACES = 13,			// name: inferred - number of entries that fit in each array of CarSoundEffects
	SOUNDS_PER_SURFACE = 2		// name: string - "Roll" and "Slide", 0x412530 loads both for every surface
};

// name: inferred - a wheel on the ground, 0x4143cb fills one per tyre
struct SurfaceContact
{
	int m_surface;			// +0x00
	float m_load;			// +0x04
	float m_unk8;			// +0x08
	float m_unkC;			// +0x0C
	float m_unk10;			// +0x10
};

// name: inferred - contacts of all wheels on one surface, weighted by load in 0x412dc0
struct SurfaceInput
{
	float m_slide;			// +0x00
	float m_speed;			// +0x04
	float m_load;			// +0x08
};

// name: string - members from +0x14 on are named after the values "Smooth", "VolumeFader" and "SlideXFader" that 0x412530 reads
struct SurfaceSound
{
	SurfaceInput m_input;		// +0x00
	float m_rollVolume;			// +0x0C
	float m_slideVolume;		// +0x10
	float m_smooth;				// +0x14
	SlideXFader m_slideFader;	// +0x18
	VolumeFader m_volumeFader;	// +0x28
	int m_unk30;				// +0x30
	int m_unk34;				// +0x34
};

// name: inferred - object at Car+0x4258 with a bank of 26 sounds, 0x412530 loads it
class CarSoundEffects
{
public:
	CarSoundEffects();
	void Load(int numContacts, const char *fileName);
	void Reset();
	// name: inferred - inlined in 0x4141a0
	void Start()
	{
		Reset();
		m_bank.Start();
	}
	void Update();				// 0x00412dc0
	void UpdateVolumes();

	// name: inferred - expanded twice in 0x414220
	void SetContact(int index, int surface, float load, float radius, float angularVelocity, float c, float d)
	{
		m_contacts[index].m_surface = surface;
		m_contacts[index].m_load = load;
		m_contacts[index].m_unk8 = radius * angularVelocity;
		m_contacts[index].m_unkC = c;
		m_contacts[index].m_unk10 = d;
	}

	int m_numContacts;						// +0x000
	int m_numSurfaces;						// +0x004
	SurfaceContact m_contacts[MAX_SURFACES];	// +0x008
	SurfaceInput m_inputs[MAX_SURFACES];	// +0x10C
	SurfaceSound m_surfaces[MAX_SURFACES];	// +0x1A8
	float m_pitch;							// +0x480
	SoundBank m_bank;						// +0x484
	Vector3 m_position;						// +0xD50
	Vector3 m_velocity;						// +0xD5C
	float m_minDistance;					// +0xD68
	float m_nominalPitch;					// +0xD6C
	float m_minPitch;						// +0xD70
	float m_maxPitch;						// +0xD74
	float m_pitchScale;						// +0xD78
};

#endif
