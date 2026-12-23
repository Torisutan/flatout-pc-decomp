// File name: inferred (0x411bc0 is the only function that adds to the sample table).
#include "Sound.h"

char g_sampleFile[MAX_PATH];
int g_useSampleBank;
SampleBankEntry g_sampleBank[MAX_SAMPLES];
int g_numSampleBankEntries;

// FUNCTION: FLATOUT 0x00411bc0
// name: inferred - number of a sample in the table, a new entry when the file is not there yet. 0x411d40 loads the data later.
unsigned int LoadSample(const char *name, int flags)
{
	int index = -1;
	strcpy(g_sampleFile, name);
	strlwr(g_sampleFile);
	if (g_useSampleBank)
	{
		for (int i = 0; i < g_numSampleBankEntries; i++)
		{
			const SampleBankEntry &entry = g_sampleBank[i];
			if (strcmp(g_sampleFile, entry.m_name) == 0)
			{
				index = entry.m_index;
				break;
			}
		}
		if (index == -1)
			return 0;
		for (int i = 1; i <= (int)g_numSamples; i++)
		{
			if (index == g_samples[i].m_bankIndex)
				return i;
		}
	}
	else
	{
		for (int i = 1; i <= (int)g_numSamples; i++)
		{
			if (strcmp(g_sampleFile, g_samples[i].m_name) == 0)
				return i;
		}
	}
	g_numSamples++;
	Sample &sample = g_samples[g_numSamples];
	strcpy(sample.m_name, g_sampleFile);
	sample.m_sample = 0;
	sample.m_flags = flags;
	sample.m_frequency = 0;
	sample.m_unk3C = 0;
	sample.m_volume = 0;
	sample.m_minDistance = 0.0f;
	sample.m_priority = 255;
	sample.m_bankIndex = index;
	return g_numSamples;
}
