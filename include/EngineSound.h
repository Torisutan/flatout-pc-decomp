// Sound of engine and gearbox of a car.
// File name: inferred (object at Car+0x37F8, 0x4339c0 Gearbox::ChangeToGear passes it to 0x40fdf0).
#ifndef ENGINESOUND_H
#define ENGINESOUND_H

#include "Sound.h"

// name: inferred
class EngineSound
{
public:
	EngineSound();
	void Reset();
	void Start();
	void Stop();
	void Update(int time);
	void Unk40ff60(float time);	// 0x0040ff60
	void PlayGearSound();
	void SetLoop(bool on);

	float m_position[3];		// +0x000
	float m_velocity[3];		// +0x00C
	int m_unk18;				// +0x018
	int m_unk1C;				// +0x01C
	int m_unk20[2];				// +0x020
	int m_unk28;				// +0x028
	int m_unk2C[6];				// +0x02C
	int m_unk44;				// +0x044
	int m_unk48;				// +0x048
	int m_unk4C;				// +0x04C
	int m_unk50;				// +0x050
	bool m_unk54;				// +0x054, no sound is played when it is set
	int m_unk58[36];			// +0x058
	SoundBank m_bank;			// +0x0E8
	unsigned int m_unk9B4;		// +0x9B4, sample
	int m_unk9B8[17];			// +0x9B8
	int m_unk9FC;				// +0x9FC, its channel
	unsigned int m_gearSample;	// +0xA00
	int m_gearChannel;			// +0xA04
	int m_timeSinceGear;		// +0xA08
	float m_gearVolume;			// +0xA0C
	bool m_loopOn;				// +0xA10
	unsigned int m_unkA14;		// +0xA14, sample
	int m_unkA18;				// +0xA18, its channel
	unsigned int m_loopSample;	// +0xA1C
	int m_loopChannel;			// +0xA20
	float m_unkA24;				// +0xA24
	int m_unkA28;				// +0xA28
	float m_unkA2C;				// +0xA2C, volume of the sample at +0xA14
	float m_loopVolume;		// +0xA30
	int m_unkA34;				// +0xA34
	float m_unkA38;				// +0xA38
	unsigned int m_unkA3C;		// +0xA3C, sample
	int m_unkA40;				// +0xA40, its channel
	unsigned int m_unkA44;		// +0xA44, sample
	int m_unkA48;				// +0xA48, its channel
	float m_unkA4C;				// +0xA4C
	float m_unkA50;				// +0xA50
	int m_unkA54;				// +0xA54
	int m_unkA58;				// +0xA58
	float m_unkA5C;				// +0xA5C
};

#endif
