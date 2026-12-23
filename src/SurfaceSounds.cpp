// File name: inferred (functions 0x412d20..0x413080 handle the roll and slide sounds of the surfaces).
#include "GameString.h"
#include "LuaTable.h"
#include "Sound.h"
#include "SoundMath.h"

// FUNCTION: FLATOUT 0x00412530
// name: inferred - reads the sounds of the surfaces from a script, 0x413f90 calls it with "data/sound/surface_sounds.bed"
void CarSoundEffects::Load(int numContacts, const char *fileName)
{
	m_numContacts = numContacts;
	m_numSurfaces = MAX_SURFACES;
	LuaState lua("unnamed");
	lua.RunFile(fileName, 0);
	m_minDistance = lua.GetFloat("MinDistance");
	m_nominalPitch = lua.GetFloat("NominalPitch");
	m_minPitch = lua.GetFloat("MinPitch");
	m_maxPitch = lua.GetFloat("MaxPitch");
	m_pitchScale = lua.GetFloat("PitchScale");
	LuaValue samples = lua["Samples"];
	String directory("");
	String name;
	for (int i = 0; i < m_numSurfaces; i++)
	{
		LuaStackGuard guard(lua.m_state);
		m_surfaces[i].m_smooth = samples[i + 1].GetFloat("Smooth");
		name = directory + samples[i + 1].GetString("Roll");
		m_bank.SetSoundName(i * SOUNDS_PER_SURFACE, name.c_str());
		name = directory + samples[i + 1].GetString("Slide");
		m_bank.SetSoundName(i * SOUNDS_PER_SURFACE + 1, name.c_str());
		m_surfaces[i].m_volumeFader.m_fadeStart = samples[i + 1]["VolumeFader"].GetFloat("FadeStart");
		m_surfaces[i].m_volumeFader.m_fadeEnd = samples[i + 1]["VolumeFader"].GetFloat("FadeEnd");
		m_surfaces[i].m_slideFader.m_fadeStart = samples[i + 1]["SlideXFader"].GetFloat("FadeStart");
		m_surfaces[i].m_slideFader.m_fadeEnd = samples[i + 1]["SlideXFader"].GetFloat("FadeEnd");
		m_surfaces[i].m_slideFader.m_gainRoll = samples[i + 1]["SlideXFader"].GetFloat("GainRoll");
		m_surfaces[i].m_slideFader.m_gainSlide = samples[i + 1]["SlideXFader"].GetFloat("GainSlide");
	}
	m_bank.Load();
	m_bank.SetMinDistance(m_minDistance);
	m_bank.m_volume = 255;
}

// FUNCTION: FLATOUT 0x00412d20
// name: inferred - silences all surfaces, called before the bank is started
void CarSoundEffects::Reset()
{
	int i;
	for (i = 0; i < m_numContacts; i++)
	{
		m_contacts[i].m_surface = 0;
		m_contacts[i].m_load = 0.0f;
		m_contacts[i].m_unk8 = 0.0f;
		m_contacts[i].m_unkC = 0.0f;
		m_contacts[i].m_unk10 = 0.0f;
	}
	for (i = 0; i < m_numSurfaces; i++)
	{
		m_inputs[i].m_slide = 0.0f;
		m_inputs[i].m_speed = 0.0f;
		m_inputs[i].m_load = 0.0f;
		m_surfaces[i].m_input.m_slide = 0.0f;
		m_surfaces[i].m_input.m_speed = 0.0f;
		m_surfaces[i].m_input.m_load = 0.0f;
		m_surfaces[i].m_rollVolume = 0.0f;
		m_surfaces[i].m_slideVolume = 0.0f;
		m_surfaces[i].m_unk30 = 0;
		m_surfaces[i].m_unk34 = 0;
	}
	m_position.x = m_position.y = m_position.z = 0.0f;
	m_velocity.x = m_velocity.y = m_velocity.z = 0.0f;
	m_pitch = 1.0f;
}

// FUNCTION: FLATOUT 0x00412dc0
// name: inferred - averages the contacts of each surface, sets the volumes and moves the bank to the car
void CarSoundEffects::Update()
{
	SurfaceInput inputs[MAX_SURFACES];
	for (int i = 0; i < m_numSurfaces; i++)
	{
		inputs[i].m_slide = 0.0f;
		inputs[i].m_speed = 0.0f;
		inputs[i].m_load = 0.0f;
	}
	float totalLoad = 0.0f;
	for (int i = 0; i < m_numContacts; i++)
	{
		SurfaceContact &contact = m_contacts[i];
		float load = contact.m_load;
		if (load > 0.01f)
		{
			if (i >= 2)
				contact.m_unkC *= 4.0f;
			totalLoad += load;
			float x = contact.m_unkC;
			float y = contact.m_unk10;
			float ySquared = y * y;
			float slide = sqrtf(x * x + ySquared);
			float side = fabsf(contact.m_unk8);
			float forward = fabsf(contact.m_unkC);
			float speed = side > forward ? side : forward;
			speed = sqrtf(speed * speed + ySquared);
			inputs[contact.m_surface].m_speed += speed * load;
			inputs[contact.m_surface].m_slide += slide * load;
			inputs[contact.m_surface].m_load += load;
		}
	}
	for (int i = 0; i < m_numSurfaces; i++)
	{
		if (inputs[i].m_load > 0.01f)
		{
			float scale = 1.0f / inputs[i].m_load;
			inputs[i].m_slide *= scale;
			inputs[i].m_speed *= scale;
			inputs[i].m_load /= totalLoad;
		}
	}
	for (int i = 0; i < m_numSurfaces; i++)
	{
		m_inputs[i].m_slide = inputs[i].m_slide;
		m_inputs[i].m_speed = inputs[i].m_speed;
		m_inputs[i].m_load = inputs[i].m_load;
	}
	UpdateVolumes();
	m_bank.SetPosition(&m_position.x);
	m_bank.SetVelocity(&m_velocity.x);
	m_bank.SetPitch(m_pitch);
	m_bank.Update();
}

// FUNCTION: FLATOUT 0x00413080
// name: inferred - smooths the inputs, sets the roll and slide volume of every surface and the common pitch
void CarSoundEffects::UpdateVolumes()
{
	float speed = 0.0f;
	float load = 0.0f;
	for (int i = 0; i < m_numSurfaces; i++)
	{
		SurfaceInput &input = m_inputs[i];
		SurfaceSound &surface = m_surfaces[i];
		surface.m_input.m_slide += (input.m_slide - surface.m_input.m_slide) * surface.m_smooth;
		surface.m_input.m_speed += (input.m_speed - surface.m_input.m_speed) * surface.m_smooth;
		surface.m_input.m_load += (input.m_load - surface.m_input.m_load) * surface.m_smooth;
		speed += surface.m_input.m_speed;
		load += surface.m_input.m_load;

		float volume;
		if (surface.m_input.m_speed < surface.m_volumeFader.m_fadeStart)
			volume = 0.0f;
		else if (surface.m_input.m_speed > surface.m_volumeFader.m_fadeEnd)
			volume = 1.0f;
		else
			volume = (surface.m_input.m_speed - surface.m_volumeFader.m_fadeStart) / (surface.m_volumeFader.m_fadeEnd - surface.m_volumeFader.m_fadeStart);
		volume *= surface.m_input.m_load;
		float slide = surface.m_input.m_slide;
		float roll;
		float slideVolume;
		if (slide < surface.m_slideFader.m_fadeStart)
		{
			roll = surface.m_slideFader.m_gainRoll;
			slideVolume = 0.0f;
		}
		else if (slide > surface.m_slideFader.m_fadeEnd)
		{
			roll = 0.0f;
			slideVolume = surface.m_slideFader.m_gainSlide;
		}
		else
		{
			float angle = (slide - surface.m_slideFader.m_fadeStart) / (surface.m_slideFader.m_fadeEnd - surface.m_slideFader.m_fadeStart) * PI;
			roll = (Sin(angle + HALF_PI) + 1.0f) * surface.m_slideFader.m_gainRoll * 0.5f;
			slideVolume = (Sin(angle - HALF_PI) + 1.0f) * surface.m_slideFader.m_gainSlide * 0.5f;
		}
		surface.m_rollVolume = roll * volume;
		surface.m_slideVolume = slideVolume * volume;
		m_bank.m_sounds[i * SOUNDS_PER_SURFACE].m_targetVolume = surface.m_rollVolume;
		m_bank.m_sounds[i * SOUNDS_PER_SURFACE + 1].m_targetVolume = surface.m_slideVolume;
	}
	if (load > 0.01f)
	{
		float averageSpeed = speed / load;
		float pitch = (averageSpeed / m_nominalPitch - 1.0f) * m_pitchScale + 1.0f;
		if (pitch < m_minPitch)
			pitch = m_minPitch;
		else if (pitch > m_maxPitch)
			pitch = m_maxPitch;
		m_pitch = pitch;
	}
}
