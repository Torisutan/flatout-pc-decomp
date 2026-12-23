// Sound samples, menu sounds and the sound banks of a car.
// File name: inferred (functions 0x410660..0x410950 and 0x411a30..0x4124c0 share the sample table).
#ifndef SOUND_H
#define SOUND_H

#include <windows.h>
#include <string.h>
#include "FMOD.h"
#include "SoundMath.h"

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

extern int g_interfaceMusicVolume;	// 0x006c02e0
extern int g_interfaceSfxVolume;	// 0x006c02e4
extern int g_ingameMusicVolume;	// 0x006c02e8
extern int g_ingameSfxVolume;	// 0x006c02f0
extern int g_sfxMasterVolume;	// 0x0068b6a4
extern bool g_sfxMuted;	// 0x006bff70
extern int g_menuSoundChannel;	// 0x006bff80
extern unsigned int g_menuSamples[NUM_MENUSFX];	// 0x006a8038
extern char g_sampleFile[MAX_PATH];	// 0x006a7f30
extern int g_useSampleBank;	// 0x006a8034
extern SampleBankEntry g_sampleBank[MAX_SAMPLES];	// 0x006a8048
extern int g_numSampleBankEntries;	// 0x006ab448
extern Sample g_samples[MAX_SAMPLES];	// 0x006ab450
extern unsigned int g_numSamples;	// 0x006b0450

// name: inferred - inlined in 0x410680 and 0x4106e0, standalone at 0x412220
void SetSampleMinDistance(unsigned int sample, float distance);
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
	int m_unk4;				// +0x04
	int m_sound;			// +0x08
	int m_unkC;				// +0x0C
	int m_unk10;			// +0x10
};

// name: inferred - a set of sounds that share a few channels, two of them are in the sound objects of a car
class SoundBank
{
public:
	void SetSoundName(int sound, const char *name);
	void SetMinDistance(float distance);
	void Stop();

	bool m_active;						// +0x00
	int m_unk4[6];						// +0x04
	int m_numSounds;					// +0x1C
	int m_numVoices;					// +0x20
	int m_unk24;						// +0x24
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
	void Reset();
	void UpdateVolumes();

	int m_unk0;								// +0x000
	int m_unk4;								// +0x004
	SurfaceContact m_contacts[MAX_SURFACES];	// +0x008
	SurfaceInput m_inputs[MAX_SURFACES];	// +0x10C
	SurfaceSound m_surfaces[MAX_SURFACES];	// +0x1A8
	float m_pitch;							// +0x480
	SoundBank m_bank;						// +0x484
	float m_unkD50[3];						// +0xD50
	float m_unkD5C[3];						// +0xD5C
	float m_minDistance;					// +0xD68
	float m_nominalPitch;					// +0xD6C
	float m_minPitch;						// +0xD70
	float m_maxPitch;						// +0xD74
	float m_pitchScale;						// +0xD78
};

#endif
