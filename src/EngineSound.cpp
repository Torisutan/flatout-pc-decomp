// File name: inferred, see EngineSound.h.
#include "Curve.h"
#include "EngineSound.h"
#include "GameString.h"
#include "LuaTable.h"

// FUNCTION: FLATOUT 0x0040ddd0
// name: inferred - called by the constructor of Car
EngineSound::EngineSound()
{
	m_bank.Init(0, 0);
	m_position[0] = m_position[1] = m_position[2] = 0.0f;
	m_velocity[0] = m_velocity[1] = m_velocity[2] = 0.0f;
	m_gearSample = 0;
	m_unk9FC = 0;
	m_loopOn = false;
	m_unkA14 = 0;
	m_loopSample = 0;
	m_unkA18 = 0;
	m_loopChannel = 0;
	m_unkA2C = 1.0f;
	m_loopVolume = 1.0f;
	m_unkA3C = 0;
	m_unkA40 = 0;
	m_unkA44 = 0;
	m_unkA48 = 0;
	m_minRpm = 0.0f;
	Reset();
}

// FUNCTION: FLATOUT 0x0040de70
// name: inferred - reads the sounds of an engine from a script, 0x413f90 calls it with "data/sound/" and the value "Sound" of the engine
void EngineSound::Load(const char *fileName, bool isSimple, int charger, float chargerVolume)
{
	m_unk54 = isSimple;
	m_charger = charger;
	m_unkA38 = chargerVolume;
	LuaState lua("unnamed");
	lua.RunFile(fileName, 0);
	lua.RunFile("data/sound/equip_sounds.bed", 0);
	if (lua["Samples"].GetInt("RPM"))
		m_type = ENGINE_SOUND_ONE_RPM;
	else
		m_type = ENGINE_SOUND_SIX_RPM;
	if (!m_unk54)
	{
		switch (m_type)
		{
		case ENGINE_SOUND_ONE_RPM:
			m_bank.SetSize(4, 4);
			break;
		case ENGINE_SOUND_SIX_RPM:
			m_bank.SetSize(6, 6);
			break;
		}
	}
	else
		m_bank.SetSize(2, 2);
	m_bank.m_volume = m_unk54 ? 224 : 255;
	m_minDistance = lua.GetFloat("EngineMinDistance");
	m_gearMinDistance = lua.GetFloat("GearShiftMinDistance");
	m_minRpm = lua.GetFloat("MinRPM");
	m_maxRpm = lua.GetFloat("MaxRPM");
	m_throttleSmooth = lua.GetFloat("ThrottleSmooth");
	m_rpmSmooth = lua.GetFloat("RPMSmooth");
	m_steadyState = lua["LoadSystem"].GetFloat("SteadyState");
	m_throttleScale = lua["LoadSystem"].GetFloat("ThrottleScale");
	m_accelerationScale = lua["LoadSystem"].GetFloat("AccelerationScale");
	String name;
	m_gearVolume = lua["GearShiftSample"].GetFloat("Gain");
	name = lua["GearShiftSample"].GetString("Wave");
	if (!m_unk54)
		m_gearSample = LoadSample(name.c_str(), 2);
	else
		m_gearSample = 0;
	if (!m_unk54)
	{
		switch (m_charger)
		{
		case CHARGER_NONE:
			m_unkA44 = m_unkA3C = 0;
			break;
		case CHARGER_TURBO:
			m_unkA3C = LoadSample(lua["Turbo"].GetString("LoopSample"), 3);
			m_unkA44 = LoadSample(lua["Turbo"].GetString("ValveSample"), 2);
			SetSampleMinDistance(m_unkA3C, lua["Turbo"].GetFloat("MinDistance"));
			SetSampleMinDistance(m_unkA44, lua["Turbo"].GetFloat("MinDistance"));
			m_unkA54 = lua["Turbo"].GetInt("Delay");
			m_unkA58 = lua["Turbo"].GetFloat("LoopGain");
			m_unkA5C = lua["Turbo"].GetFloat("ValveGain");
			break;
		case CHARGER_SUPERCHARGER:
			m_unkA3C = LoadSample(lua["Supercharger"].GetString("LoopSample"), 3);
			m_unkA44 = 0;
			SetSampleMinDistance(m_unkA3C, lua["Supercharger"].GetFloat("MinDistance"));
			m_unkA54 = lua["Supercharger"].GetInt("Delay");
			m_unkA58 = lua["Supercharger"].GetFloat("LoopGain");
			break;
		}
	}
	else
		m_unkA44 = m_unkA3C = 0;
	m_idleRpm = lua["IdleSample"].GetFloat("RPM");
	name = lua["IdleSample"].GetString("Wave");
	if (!m_unk54)
		m_unk9B4 = LoadSample(name.c_str(), 3);
	else
		m_unk9B4 = 0;
	bool hasSimpleSamples = !lua["AI_Samples"].IsNil();
	switch (m_type)
	{
	case ENGINE_SOUND_ONE_RPM:
		m_sampleRpm[3] = m_sampleRpm[2] = m_sampleRpm[1] = m_sampleRpm[0] = lua["Samples"].GetFloat("RPM");
		if (!m_unk54)
		{
			name = lua["Samples"].GetString("OnLow");
			m_bank.SetSoundName(0, name.c_str());
			name = lua["Samples"].GetString("OnHigh");
			m_bank.SetSoundName(1, name.c_str());
			name = lua["Samples"].GetString("OffLow");
			m_bank.SetSoundName(2, name.c_str());
			name = lua["Samples"].GetString("OffHigh");
			m_bank.SetSoundName(3, name.c_str());
		}
		else if (hasSimpleSamples)
		{
			name = lua["AI_Samples"].GetString("On");
			m_bank.SetSoundName(0, name.c_str());
			name = lua["AI_Samples"].GetString("Off");
			m_bank.SetSoundName(1, name.c_str());
		}
		else
		{
			name = lua["Samples"].GetString("OnHigh");
			m_bank.SetSoundName(0, name.c_str());
			name = lua["Samples"].GetString("OffHigh");
			m_bank.SetSoundName(1, name.c_str());
		}
		break;
	case ENGINE_SOUND_SIX_RPM:
		m_sampleRpm[0] = lua["Samples"].GetFloat("OnLow_RPM");
		m_sampleRpm[1] = lua["Samples"].GetFloat("OnMid_RPM");
		m_sampleRpm[2] = lua["Samples"].GetFloat("OnHigh_RPM");
		m_sampleRpm[3] = lua["Samples"].GetFloat("OffLow_RPM");
		m_sampleRpm[4] = lua["Samples"].GetFloat("OffMid_RPM");
		m_sampleRpm[5] = lua["Samples"].GetFloat("OffHigh_RPM");
		if (!m_unk54)
		{
			name = lua["Samples"].GetString("OnLow");
			m_bank.SetSoundName(0, name.c_str());
			name = lua["Samples"].GetString("OnMid");
			m_bank.SetSoundName(1, name.c_str());
			name = lua["Samples"].GetString("OnHigh");
			m_bank.SetSoundName(2, name.c_str());
			name = lua["Samples"].GetString("OffLow");
			m_bank.SetSoundName(3, name.c_str());
			name = lua["Samples"].GetString("OffMid");
			m_bank.SetSoundName(4, name.c_str());
			name = lua["Samples"].GetString("OffHigh");
			m_bank.SetSoundName(5, name.c_str());
		}
		else if (hasSimpleSamples)
		{
			name = lua["AI_Samples"].GetString("On");
			m_bank.SetSoundName(0, name.c_str());
			name = lua["AI_Samples"].GetString("Off");
			m_bank.SetSoundName(1, name.c_str());
			m_sampleRpm[0] = lua["AI_Samples"].GetFloat("RPM");
			m_sampleRpm[1] = lua["AI_Samples"].GetFloat("RPM");
		}
		else
		{
			name = lua["Samples"].GetString("OnHigh");
			m_bank.SetSoundName(0, name.c_str());
			name = lua["Samples"].GetString("OffHigh");
			m_bank.SetSoundName(1, name.c_str());
			m_sampleRpm[0] = m_sampleRpm[2];
			m_sampleRpm[1] = m_sampleRpm[5];
		}
		break;
	}
	int numFaders = m_type == ENGINE_SOUND_SIX_RPM ? 4 : 3;
	{
		LuaStackGuard guard(lua.m_state);
		LuaValue faders = lua["RPMXFader"];
		int i;
		for (i = 0; i < numFaders; i++)
		{
			m_rpmFaders[i].m_gain = faders[i + 1].GetFloat("Gain");
			m_rpmFaders[i].m_fadeInStart = faders[i + 1].GetFloat("Min");
			m_rpmFaders[i].m_fadeOutEnd = faders[i + 1].GetFloat("Max");
		}
		for (i = 0; i < numFaders; i++)
		{
			if (i == 0)
				m_rpmFaders[i].m_fadeInEnd = m_rpmFaders[0].m_fadeInStart;
			else
				m_rpmFaders[i].m_fadeInEnd = m_rpmFaders[i - 1].m_fadeOutEnd;
			if (i == numFaders - 1)
				m_rpmFaders[i].m_fadeOutStart = m_rpmFaders[i].m_fadeOutEnd;
			else
				m_rpmFaders[i].m_fadeOutStart = m_rpmFaders[i + 1].m_fadeInStart;
		}
	}
	{
		LuaStackGuard guard(lua.m_state);
		LuaValue faders = lua["LoadXFader"];
		for (int i = 0; i < 2; i++)
		{
			m_loadFaders[i].m_gain = faders[i + 1].GetFloat("Gain");
			m_loadFaders[i].m_fadeInStart = faders[i + 1].GetFloat("Min");
			m_loadFaders[i].m_fadeOutEnd = faders[i + 1].GetFloat("Max");
		}
		m_loadFaders[0].m_fadeInEnd = m_loadFaders[0].m_fadeInStart;
		m_loadFaders[0].m_fadeOutStart = m_loadFaders[1].m_fadeInStart;
		m_loadFaders[1].m_fadeInEnd = m_loadFaders[0].m_fadeOutEnd;
		m_loadFaders[1].m_fadeOutStart = m_loadFaders[1].m_fadeOutEnd;
	}
	m_rpm = m_minRpm;
	m_targetRpm = m_minRpm;
	m_load = 0;
	m_targetThrottle = 0;
	if (!m_unk54)
	{
		m_unkA14 = LoadSample(lua["Nitro"].GetString("ShotSample"), 2);
		m_loopSample = LoadSample(lua["Nitro"].GetString("LoopSample"), 3);
		SetSampleMinDistance(m_unkA14, lua["Nitro"].GetFloat("ShotMinDistance"));
		SetSampleMinDistance(m_loopSample, lua["Nitro"].GetFloat("LoopMinDistance"));
		m_unkA28 = lua["Nitro"].GetInt("Delay");
		m_unkA2C = lua["Nitro"].GetFloat("ShotGain");
		m_loopVolume = lua["Nitro"].GetFloat("LoopGain");
	}
	else
	{
		m_unkA14 = 0;
		m_loopSample = 0;
	}
	m_bank.Load();
	m_bank.SetMinDistance(m_minDistance);
	if (!m_unk54)
	{
		SetSampleMinDistance(m_unk9B4, m_minDistance);
		SetSampleMinDistance(m_gearSample, m_gearMinDistance);
		SetSampleVolume(m_gearSample, (int)(m_gearVolume * 255.0f));
	}
}

// FUNCTION: FLATOUT 0x0040ff60
// name: inferred - revs and throttle follow the engine, the faders make volumes of revs and load, the pitch comes from the recorded revs
void EngineSound::Unk40ff60(float time)
{
	float rpmChange = (m_targetRpm - m_rpm) * m_rpmSmooth;
	float throttleChange = (m_targetThrottle - m_throttle) * m_throttleSmooth;
	float rpm = m_rpm + rpmChange;
	m_rpm = rpm;
	m_throttle += throttleChange;
	m_load = m_throttle * m_throttleScale + rpmChange / time * m_accelerationScale + m_steadyState;
	if (m_load < 0.0f)
		m_load = 0.0f;
	else if (m_load > 1.0f)
		m_load = 1.0f;

	int numFaders = m_type == ENGINE_SOUND_SIX_RPM ? 4 : 3;
	float idle = m_rpmFaders[0].m_volume = m_rpmFaders[0].GetVolume(rpm);
	float low = m_rpmFaders[1].m_volume = m_rpmFaders[1].GetVolume(rpm);
	m_rpmFaders[2].m_volume = m_rpmFaders[2].GetVolume(rpm);
	if (m_type == ENGINE_SOUND_SIX_RPM)
		m_rpmFaders[3].m_volume = m_rpmFaders[3].GetVolume(rpm);
	float off = m_loadFaders[0].m_volume = m_loadFaders[0].GetVolume(m_load);
	float on = m_loadFaders[1].m_volume = m_loadFaders[1].GetVolume(m_load);

	m_idleVolume = (int)((off + on) * idle * 255.0f);
	if (!m_unk54)
	{
		m_bank.m_sounds[0].m_targetVolume = on * low;
		m_bank.m_sounds[1].m_targetVolume = m_rpmFaders[2].m_volume * m_loadFaders[1].m_volume;
		if (m_type == ENGINE_SOUND_SIX_RPM)
		{
			m_bank.m_sounds[2].m_targetVolume = m_rpmFaders[3].m_volume * m_loadFaders[1].m_volume;
			m_bank.m_sounds[3].m_targetVolume = m_loadFaders[0].m_volume * m_rpmFaders[1].m_volume;
			m_bank.m_sounds[4].m_targetVolume = m_rpmFaders[2].m_volume * m_loadFaders[0].m_volume;
			m_bank.m_sounds[5].m_targetVolume = m_rpmFaders[3].m_volume * m_loadFaders[0].m_volume;
		}
		else
		{
			m_bank.m_sounds[2].m_targetVolume = m_loadFaders[0].m_volume * m_rpmFaders[1].m_volume;
			m_bank.m_sounds[3].m_targetVolume = m_rpmFaders[2].m_volume * m_loadFaders[0].m_volume;
		}
		if (m_unk9FC)
			FSOUND_SetVolume(m_unk9FC, m_idleVolume);
		float idleRpm = m_rpm;
		if (idleRpm > m_rpmFaders[0].m_fadeOutEnd)
			idleRpm = m_rpmFaders[0].m_fadeOutEnd;
		int frequency = GetSampleFrequency(m_unk9B4);
		if (m_unk9FC)
			FSOUND_SetFrequency(m_unk9FC, (int)(frequency / m_idleRpm * idleRpm));

		if (m_unkA40)
		{
			float load = m_load - 0.5f;
			float speed = (m_rpm - 2000.0f) * 0.0005f;
			ClampBits(speed, 0.0f, 1.0f);
			load *= 3.0f;
			if (load > 0.0f)
			{
				float change = time * 0.001f * speed * load;
				if (change > 0.05f)
					change = 0.05f;
				m_unkA4C += change;
			}
			else
				m_unkA4C *= (1.0f - m_load) * 0.96f + m_load * 0.99f;
			ClampBits(m_unkA4C, 0.0f, 1.0f);
			float pressure = m_unkA4C * m_unkA4C;
			float pitch = pressure + 1.0f;
			int chargerFrequency = GetSampleFrequency(m_unkA3C);
			int volume = (int)(m_unkA58 * m_unkA38 * pressure * 255.0f);
			if (m_unkA40)
				FSOUND_SetFrequency(m_unkA40, (int)(chargerFrequency * pitch));
			if (m_unkA40)
				FSOUND_SetVolume(m_unkA40, volume);
		}
	}
	else
	{
		m_bank.m_sounds[0].m_targetVolume = on;
		m_bank.m_sounds[1].m_targetVolume = m_loadFaders[0].m_volume;
	}

	float bankRpm = m_rpm;
	if (bankRpm > m_rpmFaders[numFaders - 1].m_fadeOutEnd)
		bankRpm = m_rpmFaders[numFaders - 1].m_fadeOutEnd;
	else if (bankRpm < m_rpmFaders[1].m_fadeInStart)
		bankRpm = m_rpmFaders[1].m_fadeInStart;
	int numSounds = m_type == ENGINE_SOUND_SIX_RPM ? 6 : 4;
	if (m_unk54)
		numSounds = 2;
	for (int i = 0; i < numSounds; i++)
		m_bank.m_sounds[i].m_targetPitch = bankRpm / m_sampleRpm[i];
}

// FUNCTION: FLATOUT 0x0040fa10
// name: inferred - called once per frame, moves all sounds to the place of the car and forgets the ones that ended
void EngineSound::Update(int time)
{
	float elapsed = (float)time;
	Unk40ff60(elapsed);
	m_bank.m_position[0] = m_position[0];
	m_bank.m_position[1] = m_position[1];
	m_bank.m_position[2] = m_position[2];
	m_bank.m_velocity[0] = m_velocity[0];
	m_bank.m_velocity[1] = m_velocity[1];
	m_bank.m_velocity[2] = m_velocity[2];
	if (!m_unk54)
		SetChannelPosition(m_unk9FC, m_position, m_velocity);
	if (!m_unk54 && MovePlayingChannel(m_gearChannel, m_position, m_velocity))
		m_timeSinceGear += time;
	else
		m_gearChannel = 0;
	if (!m_unk54 && m_loopOn)
	{
		SetChannelPosition(m_loopChannel, m_position, m_velocity);
		if (!MovePlayingChannel(m_unkA18, m_position, m_velocity))
			m_unkA18 = 0;
	}
	m_unkA24 += elapsed;
	SetChannelPosition(m_unkA40, m_position, m_velocity);
	if (MovePlayingChannel(m_unkA48, m_position, m_velocity))
		m_unkA50 += elapsed;
	else
		m_unkA48 = 0;
	m_bank.Update();
}

// FUNCTION: FLATOUT 0x0040fbf0
// name: inferred - starts the bank and the two lasting samples silently
void EngineSound::Start()
{
	Reset();
	m_bank.Start();
	if (!m_unk54)
	{
		int channel = PlaySample(m_unk9B4, 0, -1);
		m_unk9FC = channel;
		ReserveChannel(channel);
		if (m_unkA3C)
			m_unkA40 = PlaySample(m_unkA3C, 0, -1);
		else
			m_unkA40 = 0;
	}
}

// FUNCTION: FLATOUT 0x0040fcd0
// name: inferred - stops everything that 0x40fbf0 started
void EngineSound::Stop()
{
	if (!m_unk54)
	{
		if (m_unkA3C && m_unkA40)
		{
			FSOUND_StopSound(m_unkA40);
			m_unkA40 = 0;
		}
		int channel = m_unk9FC;
		ReleaseChannel(channel);
		StopChannel(channel);
		m_unk9FC = 0;
		m_gearChannel = 0;
		channel = m_loopChannel;
		if (channel)
		{
			FSOUND_SetReserved(channel, false);
			FSOUND_StopSound(channel);
			m_loopChannel = 0;
		}
		m_unkA18 = 0;
	}
	m_bank.Stop();
}

// FUNCTION: FLATOUT 0x0040fd60
// name: inferred - stops the lasting sound and sets the members back
void EngineSound::Reset()
{
	m_targetThrottle = 0;
	m_targetRpm = m_minRpm;
	m_rpm = m_minRpm;
	m_load = 0;
	m_gearChannel = 0;
	m_timeSinceGear = 1000;
	if (!m_unk54 && m_loopOn)
	{
		int channel = m_loopChannel;
		ReleaseChannel(channel);
		StopChannel(channel);
		m_loopChannel = 0;
		m_loopOn = false;
	}
	m_unkA18 = 0;
	m_unkA4C = 0.0f;
	m_unkA48 = 0;
	m_unkA24 = (float)m_unkA28;
	m_unkA50 = (float)m_unkA54;
}

// FUNCTION: FLATOUT 0x0040fdf0
// name: inferred - called for every change of the gear, at most once in 100 milliseconds
void EngineSound::PlayGearSound()
{
	if (!m_unk54 && m_timeSinceGear > 100)
	{
		m_gearChannel = PlaySample(m_gearSample, (unsigned int)(m_gearVolume * 255.0f));
		m_timeSinceGear = 0;
		if (m_unkA44)
		{
			m_unkA48 = PlaySample(m_unkA44, (unsigned int)(m_unkA5C * m_unkA4C * m_unkA38 * 255.0f));
			m_unkA50 = 0.0f;
			m_unkA4C = 0.0f;
		}
	}
}

// FUNCTION: FLATOUT 0x004104a0
// name: inferred - starts and stops a lasting sound with an own sample for its start
void EngineSound::SetLoop(bool on)
{
	if (!m_unk54)
	{
		if (on)
		{
			if (!m_loopOn)
			{
				m_loopChannel = PlaySample(m_loopSample, (unsigned int)(m_loopVolume * 255.0f));
				ReserveChannel(m_loopChannel);
				m_loopOn = true;
				if (m_unkA28 <= m_unkA24)
					m_unkA18 = PlaySample(m_unkA14, (unsigned int)(m_unkA2C * 255.0f));
				m_unkA24 = 0.0f;
			}
		}
		else if (m_loopOn)
		{
			int channel = m_loopChannel;
			ReleaseChannel(channel);
			StopChannel(channel);
			m_loopChannel = 0;
			m_loopOn = false;
		}
	}
}
