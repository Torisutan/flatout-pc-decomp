// File name: inferred (functions 0x40d1f0 and 0x40d270, see CollisionSound.h).
#include <string.h>
#include "CollisionSound.h"
#include "LuaTable.h"
#include "Random.h"
#include "Settings.h"

SpecialSoundState g_specialSounds[NUM_SPECIAL_SOUNDS];
CollisionSoundType g_specialTypes[NUM_SPECIAL_SOUNDS];
CollisionSoundState *g_collisionStates[NUM_COLLISION_PARTNERS];
CollisionSoundType *g_collisionTypes[NUM_COLLISION_PARTNERS];
int g_numCollisions;
unsigned int g_numCollisionTypes;
String *g_collisionTypeNames;

// FUNCTION: FLATOUT 0x0040c2b0
// name: inferred - reads one of the six sounds that belong to no pair of materials
static void LoadSpecialSound(const LuaState &lua, const char *name, int index)
{
	LuaValue table = lua[name];
	if (!table.IsNil())
	{
		CollisionSoundType &type = g_specialTypes[index];
		type.m_numLevels = table.GetInt("Count");
		type.m_delay = table.GetInt("Delay");
		for (int level = 0; level < type.m_numLevels; level++)
		{
			LuaValue sound = table[level + 1];
			type.m_minForce[level] = sound.GetFloat("TriggerSpeed");
			float minDistance = sound.GetFloat("MinDistance");
			float gain = sound.GetFloat("Gain");
			int priority = sound.GetInt("Priority");
			type.m_volumes[level] = gain;
			unsigned int sample = LoadSample(sound.GetString("Wave"), 2);
			type.m_samples[level] = new CollisionSample(sample);
			SetSampleVolume(type.m_samples[level]->m_sample, (int)(gain * 255.0f));
			SetSampleMinDistance(type.m_samples[level]->m_sample, minDistance);
			SetSamplePriority(type.m_samples[level]->m_sample, priority);
			type.m_pitchRange = 0.0f;
			type.m_volumeRange = 0.0f;
		}
	}
}

// FUNCTION: FLATOUT 0x0040c560
// name: inferred - reads the sounds of all pairs of materials: "HitTo" and the name of a type is a table with an entry for each other type
void LoadCollisionSounds(const char *fileName)
{
	unsigned int i;
	LuaState lua("unnamed");
	lua.RunFile(fileName, 0);

	String path("");
	String sampleName;
	String tableName;

	int top = lua_gettop(lua.m_state);
	LuaValue types = lua["CollisionSoundTypes"];
	g_numCollisionTypes = types.GetCount();
	g_collisionTypeNames = new String[g_numCollisionTypes];
	g_collisionTypes[0] = new CollisionSoundType[g_numCollisionTypes];
	g_collisionTypes[1] = new CollisionSoundType[g_numCollisionTypes];
	g_collisionStates[0] = new CollisionSoundState[g_numCollisionTypes];
	g_collisionStates[1] = new CollisionSoundState[g_numCollisionTypes];
	for (i = 0; i < g_numCollisionTypes; i++)
		g_collisionTypeNames[i] = types[i + 1].ToString();
	lua_settop(lua.m_state, top);

	int partner;
	for (partner = 0; partner < NUM_COLLISION_PARTNERS; partner++)
	{
		for (i = 0; i < g_numCollisionTypes; i++)
		{
			g_collisionTypes[partner][i].ClearSamples();
		}
	}
	for (int special = 0; special < NUM_SPECIAL_SOUNDS; special++)
	{
		g_specialTypes[special].ClearSamples();
	}

	for (unsigned int other = 0; other < g_numCollisionTypes; other++)
	{
		int tableTop = lua_gettop(lua.m_state);
		tableName = "HitTo";
		tableName += g_collisionTypeNames[other];
		LuaValue table = lua[tableName.c_str()];
		if (!table.IsNil())
		{
			for (i = 0; i < g_numCollisionTypes; i++)
			{
				LuaValue entry = table[g_collisionTypeNames[i].c_str()];
				if (!entry.IsNil())
				{
					CollisionSoundType &type = g_collisionTypes[other][i];
					type.m_numLevels = entry.GetInt("Count");
					type.m_delay = entry.GetInt("Delay");
					for (int level = 0; level < type.m_numLevels; level++)
					{
						LuaValue sound = entry[level + 1];
						type.m_minForce[level] = sound.GetFloat("TriggerSpeed");
						float minDistance = sound.GetFloat("MinDistance");
						float gain = sound.GetFloat("Gain");
						int priority = sound.GetInt("Priority");
						sampleName = path + sound.GetString("Wave");
						type.m_volumes[level] = gain;
						unsigned int sample = LoadSample(sampleName.c_str(), 2);
						type.m_samples[level] = new CollisionSample(sample);
						SetSampleVolume(type.m_samples[level]->m_sample, (int)(gain * 255.0f));
						SetSampleMinDistance(type.m_samples[level]->m_sample, minDistance);
						SetSamplePriority(type.m_samples[level]->m_sample, priority);
						if (!sound["PitchRandom"].IsNil())
							type.m_pitchRange = sound.GetFloat("PitchRandom");
						else
							type.m_pitchRange = 0.15f;
						if (!sound["GainRandom"].IsNil())
							type.m_volumeRange = sound.GetFloat("GainRandom");
						else
							type.m_volumeRange = 0.1f;
					}

					LuaValue voices = entry["Voices"];
					if (!voices.IsNil())
					{
						int numVoices = voices.GetCount();
						type.m_unk40 = numVoices;
						type.m_unk44 = new unsigned int[numVoices];
						for (int voice = 0; voice < numVoices; voice++)
						{
							const char *voiceName = voices[voice + 1].ToString();
							unsigned int voiceSample = LoadSample(voiceName, 2);
							SetSampleMinDistance(voiceSample, 40.0f);
							SetSamplePriority(voiceSample, 101);
							SetSampleVolume(voiceSample, 255);
							type.m_unk44[voice] = voiceSample;
						}
						type.m_unk48 = 1.0f;
					}
				}
			}
		}
		lua_settop(lua.m_state, tableTop);
	}

	LoadSpecialSound(lua, "Headlights", 1);
	LoadSpecialSound(lua, "Windshields", 0);
	LoadSpecialSound(lua, "WaterCrash", 2);
	LoadSpecialSound(lua, "SuspensionBottomOut", 3);
	if (g_settings.m_productVersion != 2)
	{
		LoadSpecialSound(lua, "RagdollEjectMale", 4);
		LoadSpecialSound(lua, "RagdollEjectFemale", 5);
	}
}

// FUNCTION: FLATOUT 0x0040d050
// name: inferred - releases everything 0x40c560 loads
void FreeCollisionSounds()
{
	for (int i = 0; i < NUM_SPECIAL_SOUNDS; i++)
	{
		CollisionSoundType &type = g_specialTypes[i];
		for (int level = 0; level < type.m_numLevels; level++)
			type.ReleaseSample(level);
	}
	for (int partner = 0; partner < NUM_COLLISION_PARTNERS; partner++)
	{
		for (unsigned int i = 0; i < g_numCollisionTypes; i++)
		{
			CollisionSoundType &type = g_collisionTypes[partner][i];
			for (int level = 0; level < type.m_numLevels; level++)
				type.ReleaseSample(level);
			if (type.m_unk44)
			{
				free(type.m_unk44);
				type.m_unk40 = 0;
				type.m_unk44 = NULL;
			}
		}
	}
	delete[] g_collisionStates[1];
	delete[] g_collisionStates[0];
	delete[] g_collisionTypes[1];
	delete[] g_collisionTypes[0];
	delete[] g_collisionTypeNames;
}

// FUNCTION: FLATOUT 0x0040d1f0
// name: inferred - number of a type counted from 1, called with "Male" and "Female"; 0 when there is no such type
int FindCollisionSoundType(const char *name)
{
	for (unsigned int i = 0; i < g_numCollisionTypes; i++)
	{
		if (strcmp(name, g_collisionTypeNames[i].c_str()) == 0)
			return i + 1;
	}
	return 0;
}

// FUNCTION: FLATOUT 0x0040d270
// name: inferred - forgets all collisions that wait for their sound
void ResetCollisionSounds()
{
	for (int partner = 0; partner < NUM_COLLISION_PARTNERS; partner++)
	{
		for (unsigned int i = 0; i < g_numCollisionTypes; i++)
		{
			g_collisionStates[partner][i].m_delay = 0;
			g_collisionStates[partner][i].m_level = -1;
		}
	}
	for (int i = 0; i < NUM_SPECIAL_SOUNDS; i++)
	{
		g_specialSounds[i].m_delay = 0;
		g_specialSounds[i].m_level = -1;
		g_specialSounds[i].m_wait = 0;
	}
}

// FUNCTION: FLATOUT 0x0040d320
// name: inferred - plays the sounds that 0x40d930 has remembered since the last call, volume and pitch are a little random
void PlayCollisionSounds(int time)
{
	g_numCollisions = 0;
	for (int partner = 0; partner < NUM_COLLISION_PARTNERS; partner++)
	{
		for (unsigned int i = 0; i < g_numCollisionTypes; i++)
		{
			CollisionSoundState &state = g_collisionStates[partner][i];
			if (state.m_level >= 0)
			{
				CollisionSoundType &type = g_collisionTypes[partner][i];
				float volume = type.m_volumes[state.m_level] * state.m_gain;
				volume *= 1.0f - GetRandomFloat() * type.m_volumeRange;
				if (volume > 1.0f)
					volume = 1.0f;
				volume *= 255.0f;
				float pitch = 2.0f * GetRandomFloat() * type.m_pitchRange + (1.0f - type.m_pitchRange);
				CollisionSample *sample = type.m_samples[state.m_level];
				int frequency = (int)(GetSampleFrequency(sample->m_sample) * pitch);
				int channel = 0;
				if (sample)
				{
					channel = sample->Start();
					if (channel)
					{
						FSOUND_SetVolume(channel, (int)volume);
						FSOUND_SetFrequency(channel, frequency);
					}
				}
				Vector3 speed(0.0f, 0.0f, 0.0f);
				if (channel)
				{
					FSOUND_3D_SetAttributes(channel, &state.m_position.x, g_useSoundVelocity ? &speed.x : 0);
					FSOUND_SetPaused(channel, false);
				}
				state.m_delay = type.m_delay;
				state.m_level = -1;
				if (g_settings.m_productVersion != 2 && type.m_unk44)
				{
					unsigned int extra = type.m_unk44[GetRandom() % type.m_unk40];
					int extraChannel = PlaySample(extra, 255);
					float extraPitch = GetRandomFloat() * 0.2f + (type.m_unk48 - 0.1f);
					SetChannelFrequency(extraChannel, (int)(GetSampleFrequency(extra) * extraPitch));
					Vector3 extraSpeed(0.0f, 0.0f, 0.0f);
					SetChannelPosition(extraChannel, &state.m_position.x, &extraSpeed.x);
				}
			}
			else if (state.m_delay > 0)
				state.m_delay -= time;
		}
	}
	for (int i = 0; i < NUM_SPECIAL_SOUNDS; i++)
	{
		SpecialSoundState &state = g_specialSounds[i];
		CollisionSoundType &type = g_specialTypes[i];
		if (state.m_level >= 0)
		{
			if (state.m_level < type.m_numLevels)
			{
				if (state.m_wait <= time)
				{
					CollisionSample *sample = type.m_samples[state.m_level];
					int volume = (int)(type.m_volumes[state.m_level] * 255.0f);
					state.m_wait = 0;
					float pitch = 2.0f * GetRandomFloat() * type.m_pitchRange + (1.0f - type.m_pitchRange);
					int frequency = (int)(GetSampleFrequency(type.m_samples[state.m_level]->m_sample) * pitch);
					int channel = 0;
					if (sample)
					{
						channel = sample->Start();
						if (channel)
						{
							FSOUND_SetVolume(channel, volume);
							FSOUND_SetFrequency(channel, frequency);
						}
					}
					const float *position = state.m_body->m_matrix.m[3];
					const float *speed = &state.m_body->m_speed.x;
					if (channel)
					{
						FSOUND_3D_SetAttributes(channel, position, g_useSoundVelocity ? speed : 0);
						FSOUND_SetPaused(channel, false);
					}
					state.m_delay = type.m_delay;
					state.m_level = -1;
				}
				else
					state.m_wait -= time;
			}
		}
		else if (state.m_delay > 0)
			state.m_delay -= time;
	}
}

// FUNCTION: FLATOUT 0x0040d930
// name: inferred - callback of the physics for every contact, remembers the loudest one of each type
void AddCollisionSound(const CollisionContact *contact)
{
	unsigned short material1 = contact->m_material1;
	if (material1 == 0)
		return;
	unsigned short material2 = contact->m_material2;
	if (material2 == 0)
		return;
	if (!IsNearListener(contact->m_position, contact->m_force, 6400.0f))
		return;
	g_numCollisions++;
	int type1 = material1 - 1;
	int type2 = material2 - 1;
	for (int partner = 0; partner < NUM_COLLISION_PARTNERS; partner++)
	{
		int other;
		if (type1 == partner)
			other = type2;
		else if (type2 == partner)
			other = type1;
		else
			continue;
		CollisionSoundType &type = g_collisionTypes[partner][other];
		CollisionSoundState &state = g_collisionStates[partner][other];
		if (state.m_delay > 0)
			return;
		float force = contact->m_force;
		int level = -1;
		for (int i = 0; i < type.m_numLevels; i++)
		{
			if (force >= type.m_minForce[i])
				level = i;
			else
				break;
		}
		if (level > state.m_level)
		{
			state.m_level = level;
			state.m_gain = force / type.m_minForce[level];
			state.m_position = contact->m_position;
		}
		return;
	}
}

// FUNCTION: FLATOUT 0x0040da80
// name: inferred - remembers a special sound for the next update; the sounds 4 and 5 are chosen at random, the others by force
void AddSpecialSound(int sound, RigidBody *body, float force)
{
	SpecialSoundState &state = g_specialSounds[sound];
	CollisionSoundType &type = g_specialTypes[sound];
	if (state.m_delay > 0)
		return;
	if (sound != 4 && sound != 5)
	{
		state.m_wait = 0;
		if (force < 0.0f)
		{
			state.m_body = body;
			state.m_level = type.m_numLevels - 1;
			return;
		}
		int level = -1;
		for (int i = 0; i < type.m_numLevels; i++)
		{
			if (force >= type.m_minForce[i])
				level = i;
			else
				break;
		}
		if (level > state.m_level)
		{
			state.m_body = body;
			state.m_level = level;
		}
	}
	else if (g_settings.m_productVersion != 2)
	{
		state.m_body = body;
		state.m_level = GetRandomInt() % (type.m_numLevels - 1);
		state.m_wait = 200;
	}
}
