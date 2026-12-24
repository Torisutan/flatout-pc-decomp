// File name: inferred (functions 0x411a30..0x4124c0 in address order).
#include <malloc.h>
#include <stdio.h>
#include <string.h>
#include "File.h"
#include "LuaScript.h"
#include "Music.h"
#include "ScriptHost.h"
#include "Settings.h"
#include "Sound.h"

int g_sfxMasterVolume = 255;
bool g_sfxMuted;
int g_menuSoundChannel;
int g_numListeners;
Vector3 g_listenerPositions[MAX_LISTENERS];
String g_menuSampleNames[NUM_MENUSFX];
unsigned int g_menuSamples[NUM_MENUSFX];
Sample g_samples[MAX_SAMPLES];
unsigned int g_numSamples;
const unsigned int g_sampleModes[4] = { FSOUND_2D, FSOUND_2D | FSOUND_LOOP_NORMAL, 0, FSOUND_LOOP_NORMAL };
FMUSIC_MODULE *g_sampleBankFile;
ScriptHost *g_scriptHost;

static int PlayMenuSound(lua_State *L);
static int PlayTitleMusic(lua_State *L);
static int StopMusic(lua_State *L);

// FUNCTION: FLATOUT 0x00411900
// name: inferred - creates the script table AUDIO
void RegisterSoundScript()
{
	lua_State *L = g_scriptHost->m_lua->m_state;
	int top = lua_gettop(L);
	lua_newtable(L);
	int table = lua_gettop(L);
	lua_pushstring(L, "AUDIO");
	lua_pushvalue(L, table);
	lua_settable(L, LUA_GLOBALSINDEX);
	SetFunction(L, table, "PlayMenuSound", PlayMenuSound);
	SetFunction(L, table, "PlayTitleMusic", PlayTitleMusic);
	SetFunction(L, table, "StopMusic", StopMusic);
	SetNumber(L, table, "MENUSFX_MOVE", MENUSFX_MOVE);
	SetNumber(L, table, "MENUSFX_SELECT", MENUSFX_SELECT);
	SetNumber(L, table, "MENUSFX_BACK", MENUSFX_BACK);
	SetNumber(L, table, "MENUSFX_ERROR", MENUSFX_ERROR);
	lua_settop(L, top);
}

// FUNCTION: FLATOUT 0x00411a30
// name: script - registered in 0x411900
static int PlayMenuSound(lua_State *L)
{
	unsigned int sound = (unsigned int)luaL_checknumber(L, 1);
	StartMenuSound(sound);
	return 0;
}

// FUNCTION: FLATOUT 0x00411a60
// name: script - registered in 0x411900
static int PlayTitleMusic(lua_State *L)
{
	StartTitleMusic();
	FSOUND_SetSFXMasterVolume(g_sfxMasterVolume);
	g_sfxMuted = false;
	return 0;
}

// FUNCTION: FLATOUT 0x00411a80
// name: script - registered in 0x411900
static int StopMusic(lua_State *L)
{
	CloseMusic();
	return 0;
}

// FUNCTION: FLATOUT 0x00411d40
// name: inferred - ends all sounds and reads the data of every sample in the table, from the bank file or from files of their own
void LoadMenuSounds()
{
	int i;
	FSOUND_SetReserved(FSOUND_ALL, false);
	FSOUND_StopSound(FSOUND_ALL);
	if (g_sampleBankFile)
	{
		FMUSIC_FreeSong(g_sampleBankFile);
		g_sampleBankFile = NULL;
	}
	LoadMenuSamples();

	int numSamples = g_numSamples;
	if (g_useSampleBank)
	{
		int *indices = (int *)_alloca(numSamples * sizeof(int));
		sprintf(g_sampleFile, "%s.fsb", g_currentSoundPath);
		if (!FileExists(g_sampleFile, FILE_NOT_IN_ARCHIVE))
			return;
		strcpy(g_sampleFile, GetFoundPath());
		if (g_readCallback)
			g_readCallback();
		for (i = 0; i < numSamples; i++)
			indices[i] = g_samples[i + 1].m_bankIndex;
		g_sampleBankFile = FMUSIC_LoadSongEx(g_sampleFile, 0, 0, FSOUND_NONBLOCKING, indices, numSamples);
		bool failed = g_sampleBankFile == NULL;
		if (!failed && WaitForSampleBank() != 0)
			failed = true;
		if (failed)
		{
			FatalError("Error while loading sample bank file '%s'", g_sampleFile);
			return;
		}
		for (i = 0; i < numSamples; i++)
			g_samples[i + 1].m_sample = FMUSIC_GetSample(g_sampleBankFile, g_samples[i + 1].m_bankIndex);
	}
	else
	{
		for (i = 0; i < numSamples; i++)
		{
			Sample &entry = g_samples[i + 1];
			sprintf(g_sampleFile, "%s%s", g_currentSoundPath, entry.m_name);
			File file(g_sampleFile, STREAM_READ | FILE_UNK8);
			int size = file.GetSize();
			char *data = (char *)malloc(size);
			file.Read(data, size);
			file.Close();
			entry.m_sample = FSOUND_Sample_Load(FSOUND_UNMANAGED, data, g_sampleModes[entry.m_flags] | FSOUND_LOADMEMORY, 0, size);
			free(data);
		}
	}

	for (i = 0; i < numSamples; i++)
	{
		Sample &entry = g_samples[i + 1];
		FSOUND_SAMPLE *sample = entry.m_sample;
		if (sample)
		{
			if (g_useSampleBank)
				FSOUND_Sample_SetMode(sample, g_sampleModes[entry.m_flags]);
			entry.m_unk3C = FSOUND_Sample_GetLength(sample);
			FSOUND_Sample_GetDefaults(sample, &entry.m_frequency, NULL, NULL, NULL);
			FSOUND_Sample_SetDefaults(sample, -1, entry.m_volume, -1, entry.m_priority);
			FSOUND_Sample_SetMinMaxDistance(sample, entry.m_minDistance, 1000000000.0f);
		}
	}
}

// FUNCTION: FLATOUT 0x00412220
// name: inferred - stores the distance and sets it in FMOD
void SetSampleMinDistance(unsigned int sample, float distance)
{
	if (sample <= g_numSamples)
	{
		g_samples[sample].m_minDistance = distance;
		if (g_samples[sample].m_sample)
			FSOUND_Sample_SetMinMaxDistance(g_samples[sample].m_sample, distance, 1000000000.0f);
	}
}

// FUNCTION: FLATOUT 0x00412340
// name: inferred - applies a changed volume setting, then updates the music and FMOD
void UpdateSound()
{
	int volume = g_settings.m_ingameSfxVolume * 255 / 100;
	if (g_sfxMasterVolume != volume)
	{
		g_sfxMasterVolume = volume;
		if (!g_sfxMuted)
			FSOUND_SetSFXMasterVolume(volume);
	}
	UpdateMusic();
	FSOUND_Update();
}

// FUNCTION: FLATOUT 0x00412260
// name: inferred - places one listener per player for the 3D sound
void SetListeners(const Vector3 *positions, int count)
{
	g_numListeners = count;
	for (int i = 0; i < count; i++)
	{
		FSOUND_3D_Listener_SetCurrent(i, count);
		FSOUND_3D_Listener_SetAttributes(&positions[i].x, 0, 0.0f, 0.0f, 1.0f, 0.0f, 1.0f, 0.0f);
		g_listenerPositions[i] = positions[i];
	}
}

// FUNCTION: FLATOUT 0x004122d0
// name: inferred - true when a sound of this loudness can be heard by one of the listeners
bool IsNearListener(const Vector3 &position, float loudness, float range)
{
	bool found = false;
	float limit = loudness * range;
	for (int i = 0; i < g_numListeners; i++)
	{
		Vector3 d = position - g_listenerPositions[i];
		if (d.Dot(d) < limit)
		{
			found = true;
			break;
		}
	}
	return found;
}

// FUNCTION: FLATOUT 0x00412390
// name: inferred - enters the four menu sounds in the sample table
void LoadMenuSamples()
{
	g_menuSamples[0] = LoadSample(g_menuSampleNames[0].c_str(), 0);
	g_menuSamples[1] = LoadSample(g_menuSampleNames[1].c_str(), 0);
	g_menuSamples[2] = LoadSample(g_menuSampleNames[2].c_str(), 0);
	g_menuSamples[3] = LoadSample(g_menuSampleNames[3].c_str(), 0);
	g_menuSoundChannel = 0;
}

// FUNCTION: FLATOUT 0x00412430
// name: inferred - plays one of the four menu sounds, the script function PlayMenuSound only passes its argument on
void StartMenuSound(int sound)
{
	int volume = g_settings.m_interfaceSfxVolume * 255 / 100;
	int channel = StartSample(g_menuSamples[sound]);
	if (channel)
	{
		FSOUND_SetVolumeAbsolute(channel, volume);
		FSOUND_SetPaused(channel, false);
	}
	g_menuSoundChannel = channel;
}

// FUNCTION: FLATOUT 0x004124c0
// name: inferred - called by the constructor of Car, sets the defaults
CarSoundEffects::CarSoundEffects()
{
	m_bank.Init(26, 2);
	m_numContacts = 0;
	m_numSurfaces = 0;
	m_minDistance = 10.0f;
}
