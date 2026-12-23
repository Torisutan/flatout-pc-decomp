// File name: inferred (functions 0x410660..0x410950 work on the same class).
#include <string.h>
#include "Sound.h"

int g_useSoundVelocity;

// FUNCTION: FLATOUT 0x00410660
// name: inferred - copies the file name of a sound
void SoundBank::SetSoundName(int sound, const char *name)
{
	strcpy(m_sounds[sound].m_name, name);
}

// FUNCTION: FLATOUT 0x00410680
// name: inferred - called with the script value "MinDistance", passes it on to every loaded sample
void SoundBank::SetMinDistance(float distance)
{
	m_minDistance = distance;
	int count = m_numSounds;
	for (int i = 0; i < count; i++)
	{
		if (m_sounds[i].m_sample)
			SetSampleMinDistance(m_sounds[i].m_sample, distance);
	}
}

// FUNCTION: FLATOUT 0x004106e0
// name: inferred - enters all sounds of the bank in the sample table
void SoundBank::Load()
{
	for (int i = 0; i < m_numSounds; i++)
	{
		unsigned int sample = LoadSample(m_sounds[i].m_name, 3);
		m_sounds[i].m_sample = sample;
		SetSampleMinDistance(sample, m_minDistance);
		SetSampleVolume(sample, 0);
		SetSamplePriority(sample, 200);
	}
}

// FUNCTION: FLATOUT 0x004107c0
// name: inferred - gives every voice a channel and starts the first sounds silently at a random position
void SoundBank::Start()
{
	if (m_active)
		Stop();
	for (int i = 0; i < m_numSounds; i++)
	{
		m_sounds[i].m_voice = -1;
		m_sounds[i].m_volume = 0.0f;
		m_sounds[i].m_targetVolume = 0.0f;
		m_sounds[i].m_pitch = 1.0f;
		m_sounds[i].m_targetPitch = 1.0f;
		m_sounds[i].m_frequency = GetSampleFrequency(m_sounds[i].m_sample);
	}
	for (int i = 0; i < m_numVoices; i++)
	{
		if (i < m_numSounds)
		{
			m_voices[i].m_channel = PlaySample(m_sounds[i].m_sample, 0, rand() & 1023);
			m_voices[i].m_sound = i;
			m_sounds[i].m_voice = i;
		}
		else
		{
			m_voices[i].m_channel = PlaySample(m_sounds[0].m_sample, 0, -1);
			m_voices[i].m_sound = -1;
		}
		m_voices[i].m_volume = 0;
		ReserveChannel(m_voices[i].m_channel);
		m_voices[i].m_updates = 0;
	}
	m_active = true;
}

// FUNCTION: FLATOUT 0x00410950
// name: inferred - stops all voices and gives their channels back
void SoundBank::Stop()
{
	if (m_active)
	{
		for (int i = 0; i < m_numVoices; i++)
		{
			int channel = m_voices[i].m_channel;
			ReleaseChannel(channel);
			StopChannel(channel);
			m_voices[i].m_channel = -1;
			m_voices[i].m_sound = -1;
			m_voices[i].m_updates = 0;
		}
		m_active = false;
	}
}

// FUNCTION: FLATOUT 0x004109b0
// name: inferred - moves the volumes to their targets, gives voices to the sounds that need one and updates all channels
void SoundBank::Update()
{
	for (int i = 0; i < m_numSounds; i++)
	{
		BankSound &sound = m_sounds[i];
		sound.m_pitch = sound.m_targetPitch;
		int frequency = (unsigned int)(sound.m_frequency * sound.m_pitch);
		float change = sound.m_targetVolume - sound.m_volume;
		if (change > 0.05f)
			change = 0.05f;
		else if (change < -0.05f)
			change = -0.05f;
		sound.m_volume += change;
		sound.m_channelVolume = (unsigned int)(m_volume * sound.m_volume);
		if (sound.m_channelVolume > 255)
			sound.m_channelVolume = 255;
		if (sound.m_voice != -1)
		{
			m_voices[sound.m_voice].m_volume = sound.m_channelVolume;
			m_voices[sound.m_voice].m_frequency = frequency;
		}
	}
	for (int i = 0; i < m_numSounds; i++)
	{
		BankSound &sound = m_sounds[i];
		if (sound.m_voice == -1 && sound.m_volume > 0.0f)
		{
			for (int j = 0; j < m_numVoices; j++)
			{
				int oldSound = m_voices[j].m_sound;
				if (oldSound == -1 || m_voices[j].m_volume < sound.m_channelVolume)
				{
					int channel = m_voices[j].m_channel;
					ReleaseChannel(channel);
					StopChannel(channel);
					if (oldSound != -1)
						m_sounds[oldSound].m_voice = -1;
					m_voices[j].m_channel = PlaySample(sound.m_sample, sound.m_channelVolume, -1);
					ReserveChannel(m_voices[j].m_channel);
					m_voices[j].m_sound = i;
					m_voices[j].m_volume = sound.m_channelVolume;
					m_voices[j].m_frequency = (unsigned int)(sound.m_frequency * sound.m_pitch);
					sound.m_voice = j;
					m_voices[j].m_updates = 0;
					break;
				}
			}
		}
	}
	for (int i = 0; i < m_numVoices; i++)
	{
		if (m_voices[i].m_sound != -1)
		{
			int channel = m_voices[i].m_channel;
			int volume = m_voices[i].m_volume;
			SetChannelFrequency(channel, m_voices[i].m_frequency);
			SetChannelPosition(channel, m_position, m_velocity);
			SetChannelVolume(m_voices[i].m_channel, volume);
			m_voices[i].m_updates++;
		}
	}
}
