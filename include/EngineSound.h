// Sound of engine and gearbox of a car.
// File name: inferred (object at Car+0x37F8, 0x4339c0 Gearbox::ChangeToGear passes it to 0x40fdf0).
#ifndef ENGINESOUND_H
#define ENGINESOUND_H

#include "Sound.h"

// name: inferred - which samples the file of an engine has, 0x40de70 looks whether "Samples" has one value "RPM" for all
enum EngineSoundType
{
	ENGINE_SOUND_ONE_RPM,		// four sounds
	ENGINE_SOUND_SIX_RPM		// six sounds: low, middle and high revs, with and without throttle
};

// name: string - "Turbo" and "Supercharger" are the tables 0x40de70 reads
enum ChargerType
{
	CHARGER_NONE,
	CHARGER_TURBO,
	CHARGER_SUPERCHARGER
};

// name: inferred
class EngineSound
{
public:
	EngineSound();
	void Load(const char *fileName, bool isSimple, int charger, float chargerVolume);
	void Reset();
	void Start();
	void Stop();
	void Update(int time);
	// name: inferred - expanded in 0x40fa10 and 0x40fd60
	bool IsLoopPlaying() const { return !m_unk54 && m_loopOn; }
	void Unk40ff60(float time);	// 0x0040ff60
	void PlayGearSound();
	void SetLoop(bool on);

	// name: inferred - expanded in 0x414220
	void SetTargetRpm(float rpm)
	{
		if (rpm < m_minRpm)
			rpm = m_minRpm;
		else if (rpm > m_maxRpm)
			rpm = m_maxRpm;
		m_targetRpm = rpm;
	}

	Vector3 m_position;			// +0x000
	Vector3 m_velocity;			// +0x00C
	float m_targetRpm;			// +0x018, name: inferred - m_rpm follows it, see "RPMSmooth"
	float m_targetThrottle;		// +0x01C, name: inferred - m_throttle follows it, see "ThrottleSmooth"
	float m_minDistance;		// +0x020, name: string - "EngineMinDistance", from here to +0x040 read in 0x40de70
	float m_gearMinDistance;	// +0x024, name: string - "GearShiftMinDistance"
	float m_minRpm;				// +0x028, name: string - "MinRPM"
	float m_maxRpm;				// +0x02C, name: string - "MaxRPM"
	float m_throttleSmooth;		// +0x030, name: string - "ThrottleSmooth"
	float m_rpmSmooth;			// +0x034, name: string - "RPMSmooth"
	float m_steadyState;		// +0x038, name: string - "SteadyState" of "LoadSystem"
	float m_throttleScale;		// +0x03C, name: string - "ThrottleScale" of "LoadSystem"
	float m_accelerationScale;	// +0x040, name: string - "AccelerationScale" of "LoadSystem"
	float m_rpm;				// +0x044
	float m_throttle;			// +0x048
	float m_load;				// +0x04C, name: inferred - result of the "LoadSystem", 0 to 1, given to m_loadFaders
	int m_type;					// +0x050, an EngineSoundType
	bool m_unk54;				// +0x054, no sound is played when it is set
	SoundFader m_rpmFaders[4];	// +0x058, name: string - "RPMXFader"
	SoundFader m_loadFaders[2];	// +0x0B8, name: string - "LoadXFader"
	SoundBank m_bank;			// +0x0E8
	unsigned int m_unk9B4;		// +0x9B4, sample
	int m_unk9B8;				// +0x9B8
	int m_idleVolume;			// +0x9BC, volume of the channel at +0x9FC
	int m_unk9C0[8];			// +0x9C0
	float m_idleRpm;			// +0x9E0, name: string - "RPM" of "IdleSample"
	float m_sampleRpm[6];		// +0x9E4, revs at which each sound of the bank was recorded
	int m_unk9FC;				// +0x9FC, channel of the sample at +0x9B4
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
	int m_charger;				// +0xA34, a ChargerType
	float m_unkA38;				// +0xA38
	unsigned int m_unkA3C;		// +0xA3C, sample
	int m_unkA40;				// +0xA40, its channel
	unsigned int m_unkA44;		// +0xA44, sample
	int m_unkA48;				// +0xA48, its channel
	float m_unkA4C;				// +0xA4C
	float m_unkA50;				// +0xA50
	int m_unkA54;				// +0xA54
	float m_unkA58;				// +0xA58, name: string - "LoopGain" of the charger
	float m_unkA5C;				// +0xA5C
};

#endif
