// File name: inferred (functions 0x410660..0x410950 work on the same class).
#include <string.h>
#include "Sound.h"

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
			m_voices[i].m_unk10 = 0;
		}
		m_active = false;
	}
}
