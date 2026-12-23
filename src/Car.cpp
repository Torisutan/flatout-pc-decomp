// File name: inferred, see Car.h.
#include <stdio.h>
#include "Car.h"
#include "CollisionSound.h"
#include "Game.h"
#include "Inventory.h"
#include "LuaTable.h"
#include "Race.h"
#include "ScriptHost.h"
#include "Settings.h"

// FUNCTION: FLATOUT 0x00413f90
// name: inferred - the engine in the inventory of the player tells the file of its sounds. All sounds only for up to two players at this machine.
void Car::LoadSounds()
{
	bool allSounds;
	if (m_player && m_player->m_unk320 && m_flags & 1)
		allSounds = true;
	else
		allSounds = false;
	int numPlayers = g_race->GetNumLocalPlayers();
	if (g_game->IsTakingTurns())
		numPlayers = g_game->m_unk2C;
	if (numPlayers > 2)
		allSounds = false;
	LuaState &lua = *g_scriptHost->m_lua;
	LuaStackGuard guard(lua.m_state);
	Equipment *engine = FindEquipment(g_playerInventory->GetEquipmentList(m_player->m_index), "Car", "Engine");
	char fileName[256];
	sprintf(fileName, "data/sound/%s", lua[engine->GetRootTable()][engine->GetTypeTable()][engine->GetName()].GetString("Sound"));
	m_engineSound.Load(fileName, !allSounds, CHARGER_NONE, 0.0f);
	m_soundEffects.Load(4, "data/sound/surface_sounds.bed");
}

// FUNCTION: FLATOUT 0x004141a0
// name: inferred - starts all sounds and gives the body of the driver the voice of a man or a woman
void Car::StartSounds()
{
	m_engineSound.Start();
	m_soundEffects.Start();
	if (m_player)
	{
		int sound = 0;
		switch (m_player->m_unk2D0)
		{
		case 0:
			sound = FindCollisionSoundType("Male");
			break;
		case 1:
			sound = FindCollisionSoundType("Female");
			break;
		}
		for (int i = 0; i < m_numDriverBodies; i++)
			m_driverBodies[i].m_collisionSound = sound;
	}
}

// FUNCTION: FLATOUT 0x00415b00
// name: inferred - appends the contacts of this update to the second list until it holds 64
void Car::CollectContacts()
{
	if (m_contacts.m_end == m_contacts.m_begin)
		return;
	int count = m_contacts.GetCount();
	int used = m_allContacts.GetCount();
	int space = 64 - used;
	count = count <= space ? count : space;
	if (count)
	{
		m_allContacts.Resize(used + count);
		memcpy(m_allContacts.m_begin + used, m_contacts.m_begin, count * sizeof(Contact));
	}
}

// FUNCTION: FLATOUT 0x00418120
// name: inferred - before each update: limits the inputs, takes over the time step and keeps the old speed
void Car::Unk418120(int a, int timeStep)
{
	if (m_throttle < 0.0f)
		m_throttle = 0.0f;
	if (m_throttle > 1.0f)
		m_throttle = 1.0f;
	if (m_brake < 0.0f)
		m_brake = 0.0f;
	if (m_brake > 1.0f)
		m_brake = 1.0f;
	if (m_unk12B4 < 0.0f)
		m_unk12B4 = 0.0f;
	if (m_unk12B4 > 1.0f)
		m_unk12B4 = 1.0f;
	if (m_steering < -1.0f)
		m_steering = -1.0f;
	if (m_steering > 1.0f)
		m_steering = 1.0f;
	if (m_unk3790)
		m_unk3794 += timeStep;
	if (m_unk3798)
	{
		m_unk379C += timeStep;
		m_unk37A0 = g_settings.m_unk38;
	}
	m_unk37BC = a;
	m_unk37C8 = a;
	m_timeStep = timeStep;
	m_timeStepSeconds = timeStep * 0.001f;
	m_previousSpeed = m_body.m_speed;
	m_contacts.Clear();
}

// FUNCTION: FLATOUT 0x0041b9d0
// name: inferred - callback that 0x41d6a0 stores at Car+0x2F8, counts the objects by their number at +0x174
void CountCarContact(const CarContactObject *object, Car *car)
{
	unsigned int type = object->m_unk174;
	if (type < 10 && car->m_player->m_unk328 == 1)
		car->m_unk0[type]++;
}

// FUNCTION: FLATOUT 0x0041ed30
// name: inferred - gives the materials of the list another texture, in the second place when the first one is taken
void Car::SetReflection(int a, Texture *texture)
{
	for (unsigned int i = 0; i < m_reflecting.GetCount(); i++)
	{
		Material *material = m_reflecting[i];
		material->m_unk4 = a;
		if (!material->m_unk8)
		{
			material->m_flags |= 0x30000;
			material->m_unk8 = texture;
		}
		else
		{
			material->m_flags |= 0xC0000;
			material->m_unkC = texture;
		}
	}
}

// FUNCTION: FLATOUT 0x00428e30
// name: inferred - ends the recording or playing and starts another one, with the driver when the car has one
void Car::SetRecorderState(int state)
{
	if (m_recorderState)
	{
		m_recorder.Stop();
		if (m_flags & 1)
			m_driverRecorder.Stop();
	}
	m_recorderState = state;
	if (state)
	{
		m_recorder.Start(state);
		if (m_flags & 1)
			m_driverRecorder.Start(state);
	}
}
