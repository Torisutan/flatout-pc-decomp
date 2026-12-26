// File name: inferred (0x411bc0 is the only function that adds to the sample table).
#include "Controller.h"
#include "File.h"
#include "LuaTable.h"
#include "Music.h"
#include "Sound.h"
#include "VectorMath.h"

const char *g_lowRateSoundPath = "data/sound/";
const char *g_soundPath = "data/sound/";
const char *g_currentSoundPath;
SoundCallback g_unk6C007C;
SoundCallback g_unk6C0080;

char g_sampleFile[MAX_PATH];
int g_useSampleBank;
SampleBankEntry g_sampleBank[MAX_SAMPLES];
int g_numSampleBankEntries;

// FUNCTION: FLATOUT 0x00411570
// name: inferred - reads the numbers of the samples in the bank file from the table "SampleMap"
void LoadSampleBank(const char *fileName)
{
	LuaState lua("soundmap");
	lua.RunFile(fileName, 0);
	LuaValue map = lua.GetGlobal("SampleMap");
	for (int i = 0; i < map.GetCount(); i++)
	{
		LuaStackGuard guard(lua.m_state);
		LuaValue sample = map[i + 1];
		const char *name = sample.GetString("Name");
		int index = sample.GetInt("Index");
		SampleBankEntry &entry = g_sampleBank[g_numSampleBankEntries++];
		strcpy(entry.m_name, name);
		strlwr(entry.m_name);
		entry.m_index = index;
	}
}

// FUNCTION: FLATOUT 0x004116e0
// name: inferred - reads the file names of the menu sounds from the table "MenuSfx"
void LoadMenuSampleNames(const char *fileName)
{
	LuaState lua("unnamed");
	lua.RunFile(fileName, 0);
	g_menuSampleNames[MENUSFX_MOVE] = lua.GetGlobal("MenuSfx").GetString("Move");
	g_menuSampleNames[MENUSFX_SELECT] = lua.GetGlobal("MenuSfx").GetString("Select");
	g_menuSampleNames[MENUSFX_BACK] = lua.GetGlobal("MenuSfx").GetString("Back");
	g_menuSampleNames[MENUSFX_ERROR] = lua.GetGlobal("MenuSfx").GetString("Error");
}

// FUNCTION: FLATOUT 0x00411a90
// name: inferred - starts FMOD with the settings of the start dialog and loads the lists of samples
void InitSound(int output, int driver, int mixRate, int speakerMode, int hardware)
{
	g_samples[0].m_name[0] = 0;
	g_samples[0].m_sample = 0;
	g_samples[0].m_flags = 0;
	g_samples[0].m_frequency = 0;
	g_samples[0].m_unk3C = 0;
	g_samples[0].m_priority = 0;
	g_samples[0].m_volume = 0;
	g_samples[0].m_minDistance = 0.0f;
	g_samples[0].m_bankIndex = 0;
	g_numSamples = 0;
	g_useSampleBank = 0;
	if (mixRate < 44000)
		g_currentSoundPath = g_lowRateSoundPath;
	else
		g_currentSoundPath = g_soundPath;
	FSOUND_SetOutput(output);
	FSOUND_SetDriver(driver);
	FSOUND_SetSpeakerMode(speakerMode);
	FSOUND_SetMinHardwareChannels(16);
	FSOUND_SetMaxHardwareChannels(hardware ? 64 : 0);
	FSOUND_SetHWND(g_window);
	FSOUND_Init(mixRate, 64, 0);
	FSOUND_Stream_SetBufferSize(1000);
	g_unk6BFF4C = FileExists(g_playlistFile, 0);
	g_musicState = MUSIC_STOPPED;
	SetFloatingPointMode();
	g_numSampleBankEntries = 0;
	if (g_useSampleBank)
	{
		sprintf(g_sampleFile, "%s.ini", g_currentSoundPath);
		LoadSampleBank(g_sampleFile);
	}
	LoadMenuSampleNames("data/sound/sounds.bed");
	g_unk6C007C = UnkCallback1;
	g_unk6C0080 = UnkCallback2;
	RegisterSoundScript();
}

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

// FOLDED: FLATOUT 0x0044b5a0 ?UnkCallback1@@YAXXZ
// name: inferred - does nothing, its address is stored in 0x006c007c
void UnkCallback1()
{
}

// FOLDED: FLATOUT 0x0044b5a0 ?UnkCallback2@@YAXXZ
// name: inferred - does nothing, its address is stored in 0x006c0080
void UnkCallback2()
{
}
