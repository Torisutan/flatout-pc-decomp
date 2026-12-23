// File name: inferred, see Car.h.
#include <stdio.h>
#include "Car.h"
#include "CarLights.h"
#include "CollisionSound.h"
#include "DebrisParticles.h"
#include "FloatToInt.h"
#include "Game.h"
#include "Inventory.h"
#include "LoadingScreen.h"
#include "LuaTable.h"
#include "Network.h"
#include "NetworkMessage.h"
#include "Race.h"
#include "Random.h"
#include "RenderDevice.h"
#include "ScriptHost.h"
#include "Settings.h"
#include "Scoring.h"
#include "Texture.h"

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
		for (int i = 0; i < m_ragdoll.m_numBodies; i++)
			m_ragdoll.m_bodies[i].m_collisionSound = sound;
	}
}

// name: inferred - 0x415580 multiplies the speed of the parts of the driver with these
static const float s_ragdollSpeeds[11] = { 1.0f, 0.9f, 0.7f, 0.7f, 0.3f, 0.7f, 0.3f };	// 0x0065dbec

// FUNCTION: FLATOUT 0x00414220
// name: inferred - gives place, speed and wheels of the car to its sounds and updates them, 0x44ba20 calls it for each car
void Car::Unk414220(int time)
{
	const Vector3 &place = *(const Vector3 *)m_body.m_matrix.m[3];
	const Vector3 &forward = *(const Vector3 *)m_body.m_matrix.m[2];
	Vector3 position(place.x, place.y, place.z);
	position += forward * 2.0f;
	m_engineSound.m_targetThrottle = m_throttle;
	m_engineSound.SetTargetRpm(m_performance.m_engine.m_rpm);
	m_engineSound.m_position = position;
	m_engineSound.m_velocity = m_body.m_speed;
	m_soundEffects.m_position = place;
	m_soundEffects.m_velocity = m_body.m_speed;
	for (int i = 0; i < 4; i++)
	{
		const CarWheel &wheel = m_wheels[i];
		if (wheel.m_unk170)
		{
			const GroundKind &ground = g_scene->m_groundKinds[m_wheelSurfaces[i]];
			if (ground.m_unk8[1])
			{
				m_soundEffects.SetContact(i, ground.m_unk8[1] - 1, wheel.m_unk180, wheel.m_radius, wheel.m_angularVelocity, wheel.m_unk1C4, wheel.m_unk1C8);
				continue;
			}
		}
		m_soundEffects.SetContact(i, 0, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
	}
	m_soundEffects.Update();
	if (m_unk12B0 > 0.01f && m_performance.m_engine.m_nitro > 0.01f)
		m_engineSound.SetLoop(true);
	else
		m_engineSound.SetLoop(false);
	m_engineSound.Update(time);
}

// FUNCTION: FLATOUT 0x00414460
// name: inferred - looks at the strength of the contacts and forgets them; in a stunt event a contact can end the turn
void Car::Unk414460()
{
	if (m_ragdoll.m_isSimulated && m_ragdoll.m_collisionGroup)
	{
		if (!m_ragdoll.Touches(&m_body))
			m_ragdoll.SetCollisionGroup(0);
	}
	if (g_game->m_eventType == EVENTTYPE_STUNT && !m_unk1E3C)
	{
		for (Contact *contact = m_unk4FEC.m_begin; contact != m_unk4FEC.m_end; contact++)
		{
			float strength = contact->m_strength * 0.02f;
			if (strength > m_unk37E8)
				m_unk37E8 = strength;
			if (!contact->m_otherBody)
			{
				m_unk1E3C = 1;
				break;
			}
		}
	}
	else
	{
		for (Contact *contact = m_unk4FEC.m_begin; contact != m_unk4FEC.m_end; contact++)
		{
			float strength = contact->m_strength * 0.02f;
			if (strength > m_unk37E8)
				m_unk37E8 = strength;
		}
	}
	m_unk4FEC.Clear();
}

// FUNCTION: FLATOUT 0x00415580
// name: inferred - the driver leaves the car as on the machine that controls it.
// Missing: two members of the world at +0x48 and +0x4C get addresses inside the body of the car
void Car::ReleaseRagdoll(const RagdollMessage *message)
{
	float time = (m_unk37BC - message->m_time) * 0.001f;
	Vector3 position(GetBits<0, 24>(message->m_position) * (1.0f / 16777215.0f) * 20000.0f - 10000.0f,
		GetBits<24, 16>(message->m_position) * (1.0f / 65535.0f) * 200.0f - 100.0f,
		GetBits<40, 24>(message->m_position) * (1.0f / 16777215.0f) * 20000.0f - 10000.0f);
	Vector3 speed(GetBits<0, 14>(message->m_speed) * (1.0f / 16383.0f) * 200.0f - 100.0f,
		GetBits<14, 12>(message->m_speed) * (1.0f / 4095.0f) * 200.0f - 100.0f,
		GetBits<26, 14>(message->m_speed) * (1.0f / 16383.0f) * 200.0f - 100.0f);
	position += speed * time;
	Vector3 direction;
	((const PackedDirection *)message->m_rotation)->Unpack(direction);
	float w = GetBits<24, 16>(message->m_rotation) * (1.0f / 65535.0f) * 2.0f - 1.0f;
	float scale = sqrtf(1.0f - w * w);
	Quaternion rotation;
	rotation.x = direction.x * scale;
	rotation.y = direction.y * scale;
	rotation.z = direction.z * scale;
	rotation.w = w;
	Matrix matrix;
	matrix.SetFromQuaternion(rotation);
	matrix.m[3][0] = position.x;
	matrix.m[3][1] = position.y;
	matrix.m[3][2] = position.z;
	matrix.m[3][3] = 1.0f;
	m_ragdoll.SetSimulated(0);
	m_ragdoll.SetCollisionGroup(m_body.m_shape.m_group);
	m_ragdoll.SetRandomPose(matrix);
	m_ragdoll.SetSimulated(1);
	for (int i = 0; i < m_ragdoll.m_numBodies; i++)
	{
		RigidBody &body = m_ragdoll.m_bodies[i];
		Vector3 bodySpeed = speed;
		bodySpeed.x += (GetRandomFloat() - 0.5f) * 4.0f;
		bodySpeed.y += (GetRandomFloat() - 0.5f) * 4.0f;
		bodySpeed.z += (GetRandomFloat() - 0.5f) * 4.0f;
		float up = (GetRandomFloat() * 3.0f + 1.0f) * s_ragdollSpeeds[i];
		bodySpeed.x += m_body.m_matrix.m[2][0] * up;
		bodySpeed.y += m_body.m_matrix.m[2][1] * up;
		bodySpeed.z += m_body.m_matrix.m[2][2] * up;
		body.m_speed = bodySpeed;
	}
	BreakWindow(0, 1);
}

// FUNCTION: FLATOUT 0x00416990
// name: inferred - other texture, sound and splinters, 0 when it was broken already
int Car::BreakWindow(int index, int playSound)
{
	int broken = 0;
	if (!m_windows[index].m_isBroken)
	{
		m_windows[index].m_isBroken = true;
		Material *material = m_windows[index].m_material;
		if (material)
		{
			material->m_texture = m_windows[index].m_brokenTexture;
			material->m_shader = g_renderDevice->GetShader(32);
		}
		if (playSound)
			AddSpecialSound(0, &m_body, -1.0f);
		broken = 1;
		m_debris->AddGlass(index, this);
	}
	return broken;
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

// FUNCTION: FLATOUT 0x00416a10
// name: inferred - a damaged suspension loses up to nine tenths of its damping, 0x416a60 and 0x416b60 call it for all wheels
void Car::UpdateDamping(int wheel)
{
	float factor = 1.0f - (1.0f - m_wheelSuspension[wheel].m_health) * 0.9f;
	float reboundDamp = m_axleSuspension[wheel >> 1].m_reboundDamp * factor;
	float bumpDamp = m_axleSuspension[wheel >> 1].m_bumpDamp * factor;
	m_wheelSuspension[wheel].m_bumpDamp = bumpDamp;
	m_wheelSuspension[wheel].m_reboundDamp = reboundDamp;
}

// FUNCTION: FLATOUT 0x00416a60
// name: inferred - repairs everything and empties the nitro, 0x41d6a0 calls it for a new car and 0x451ba0 for the cars of a race
void Car::RepairAll()
{
	int i;
	CarWindow *window;
	Repair(REPAIR_BODY);
	m_performance.m_engine.m_health = 1.0f;
	m_performance.m_engine.m_unk124 = 1.0f;
	m_performance.m_engine.m_unk128 = 1.0f;
	for (i = 0; i < 4; i++)
		m_wheels[i].m_unk178 = 1.0f;
	for (i = 0; i < 4; i++)
	{
		m_wheelSuspension[i].m_health = 1.0f;
		UpdateDamping(i);
	}
	for (i = 0; i < 4; i++)
		m_wheels[i].m_brakeHealth = 1.0f;
	window = m_windows;
	for (i = 0; i < 4; i++, window++)
	{
		Material *material = window->m_material;
		if (material)
		{
			material->m_texture = window->m_texture;
			material->m_shader = g_renderDevice->GetShader(6);
			window->m_isBroken = false;
		}
	}
	for (i = 0; i < m_lights.GetCount(); i++)
		m_lights[i]->m_isWorking = 1;
	m_performance.m_engine.m_nitro = 0.0f;
}

// FUNCTION: FLATOUT 0x00416b60
// name: inferred - repairs one kind of damage, the loading screen goes on in between
void Car::Repair(int what)
{
	int i;
	CarWindow *window;
	switch (what)
	{
	case REPAIR_BODY:
		m_unk377C = 0.0f;
		for (DynamicObject **p = m_parts.Begin(); p != m_parts.End(); p++)
		{
			(*p)->Unk14(&m_state);
			if (g_loadingScreen)
				g_loadingScreen->Update();
		}
		if (m_unk10D8)
			m_unk10D8->Reset();
		m_box = m_startBox;
		m_body.SetBox(m_startBox.m_center, m_startBox.m_halfSize);
		for (i = 0; i < 4; i++)
			m_unk114[i] = m_unkCC[i];
		m_unk10DC = 0;
		break;
	case REPAIR_ENGINE:
		m_performance.m_engine.m_health = 1.0f;
		break;
	case REPAIR_UNK2:
		m_performance.m_engine.m_unk124 = 1.0f;
		break;
	case REPAIR_UNK3:
		m_performance.m_engine.m_unk128 = 1.0f;
		break;
	case REPAIR_WHEELS:
		for (i = 0; i < 4; i++)
			m_wheels[i].m_unk178 = 1.0f;
		break;
	case REPAIR_SUSPENSION:
		for (i = 0; i < 4; i++)
		{
			m_wheelSuspension[i].m_health = 1.0f;
			UpdateDamping(i);
		}
		break;
	case REPAIR_BRAKES:
		for (i = 0; i < 4; i++)
			m_wheels[i].m_brakeHealth = 1.0f;
		break;
	case REPAIR_WINDOWS:
		window = m_windows;
		for (i = 0; i < 4; i++, window++)
		{
			Material *material = window->m_material;
			if (material)
			{
				material->m_texture = window->m_texture;
				material->m_shader = g_renderDevice->GetShader(6);
				window->m_isBroken = false;
			}
		}
		break;
	case REPAIR_LIGHTS:
		for (i = 0; i < (int)m_lights.GetCount(); i++)
			m_lights[i]->m_isWorking = 1;
		break;
	}
}

// FUNCTION: FLATOUT 0x00416e40
// name: inferred - from 0 to 1, made of the engine, the body and the parts that hang loose or are lost; 0x416000 compares it with 0.75
float Car::Unk416e40() const
{
	float damage = (1.0f - m_performance.m_engine.m_health) * 0.5f + m_unk377C * 1.25f;
	float part = 1.0f / m_parts.GetCount();
	for (DynamicObject **p = m_parts.Begin(); p != m_parts.End(); p++)
	{
		int state = (*p)->m_unk10;
		if (state == 2 || state == 3)
			damage += part * 0.5f;
		else if (state == 1)
			damage += part * 0.25f;
	}
	return damage > 1.0f ? 1.0f : damage;
}

// FUNCTION: FLATOUT 0x00419700
// name: inferred - takes the matrix of the body over for the model and updates the wheels and the engine
void Car::Unk419700()
{
	float time = m_unk12BC;
	m_rootNode->m_matrix = m_body.m_matrix;
	m_rootNode->m_worldMatrix = m_rootNode->m_matrix;
	Unk41a040();
	for (int i = 0; i < 4; i++)
	{
		CarWheel &wheel = m_wheels[i];
		wheel.Process(time);
	}
	m_performance.Process(time);
}

// FUNCTION: FLATOUT 0x00419780
// name: inferred - divides the change of the speed by the time step
void Car::Unk419780()
{
	m_acceleration = m_body.m_speed - m_acceleration;
	m_acceleration *= m_unk12C0;
	Unk4133b0();
	Unk414460();
}

// FUNCTION: FLATOUT 0x00419810
// name: inferred - moves the clock of the car on and tells the result of the driver, 0x44bc20 calls it
void Car::Unk419810(PhysicsWorld *world)
{
	float time = m_unk12BC;
	m_unk37BC += world->m_milliseconds;
	if (m_recorderState != RECORDER_PLAY)
	{
		if (m_player->m_unk328 == 4 || m_player->m_unk328 == 1 || m_player->m_unk328 == 2)
		{
			if (m_track)
				g_scoringManager->m_scoring->GetResult(m_player->m_index)->Update(m_player, m_track, m_unk37BC);
		}
	}
	Unk417bd0(time);
}

// FUNCTION: FLATOUT 0x0042f100
// name: inferred - smoke of the exhausts and the burning engine, stronger the more the car is damaged
void Car::Unk42f100()
{
	m_exhaustSmoke.AddSmoke(this, m_engineSound.m_load);
	float strength;
	if (g_game->m_eventType == EVENTTYPE_DERBY)
	{
		if (m_player->m_unk338)
			strength = 1.0f;
		else
			strength = Unk416e40() * 0.5f + 0.3f;
	}
	else
		strength = 1.0f - m_performance.m_engine.m_health;
	m_exhaustSmoke.AddFire(this, m_smokePosition, m_firePosition, strength, -1.0f);
}

// FUNCTION: FLATOUT 0x0042efe0
// name: inferred - particles at the contacts of this update
void Car::Unk42efe0()
{
	const Contact *strongest = NULL;
	const Contact *strongestWater = NULL;
	float strength = 0.0f;
	float waterStrength = 0.0f;
	for (const Contact *contact = m_body.m_contacts->m_begin; contact != m_body.m_contacts->m_end; contact++)
	{
		if (contact->m_strength > strength)
		{
			strength = contact->m_strength;
			strongest = contact;
		}
		if (g_scene->m_groundKinds[contact->m_unk2C].m_unk34[0] && contact->m_strength > waterStrength)
		{
			waterStrength = contact->m_strength;
			strongestWater = contact;
		}
		if (contact->m_unk18.LengthSquared() > 2.0f)
		{
			if ((contact->m_otherBody && contact->m_otherBody->m_shape.m_category & 4) || g_scene->m_groundKinds[contact->m_unk2C].m_unk40)
				m_debris->AddSplinters(this, *contact);
		}
	}
	if (strongest)
		m_debris->AddImpact(this, *strongest);
	if (strongestWater)
		m_unk1D34->AddSplash(this, 0, *strongestWater);
}

// FUNCTION: FLATOUT 0x00419920
// name: inferred - whole update of a car, 0x448f70 calls it; with the second argument only the movement
void Car::Unk419920(PhysicsWorld *world, bool a)
{
	float time = m_unk12BC;
	int milliseconds = world->m_milliseconds;
	m_rootNode->m_worldMatrix = m_rootNode->m_matrix = m_body.m_matrix;
	Unk41a040();
	for (int i = 0; i < 4; i++)
	{
		CarWheel &wheel = m_wheels[i];
		wheel.Process(time);
	}
	m_performance.Process(time);
	if (a)
	{
		m_acceleration = m_body.m_speed - m_acceleration;
		m_acceleration *= m_unk12C0;
		Unk417bd0(time);
		return;
	}
	m_acceleration = m_body.m_speed - m_acceleration;
	m_acceleration *= m_unk12C0;
	Unk4133b0();
	if (m_recorderState != RECORDER_PLAY && (m_player->m_unk328 == 4 || m_player->m_unk328 == 1))
	{
		if (m_track)
			g_scoringManager->m_scoring->GetResult(m_player->m_index)->Update(m_player, m_track, m_unk37BC);
	}
	m_unk37BC += milliseconds;
	Unk417bd0(time);
	if (!m_unk37CC)
	{
		Unk42ed00();
		Unk42f190();
		Unk42efe0();
		Unk42f100();
	}
	if (m_player->m_unk320 && m_recorderState != RECORDER_PLAY)
		CheckReset(time);
	PhysicsWorld *ownWorld = m_world;
	for (int k = 0; k < m_parts.GetCount(); k++)
		m_parts[k]->Unk20(ownWorld, ownWorld->m_seconds);
	if (m_body.m_contacts->m_end != m_body.m_contacts->m_begin)
		m_unk505C = m_unk37BC;
}

// FUNCTION: FLATOUT 0x00419890
// name: inferred - updates the parts of the car and remembers the time of the last contact, 0x44bc20 calls it for each car
void Car::Unk419890()
{
	if (m_player->m_unk320 && m_recorderState != RECORDER_PLAY)
		CheckReset(m_unk12BC);
	int count = m_parts.GetCount();
	for (int i = 0; i < count; i++)
		m_parts[i]->Unk20(m_world, m_world->m_seconds);
	if (m_body.m_contacts->m_end != m_body.m_contacts->m_begin)
		m_unk505C = m_unk37BC;
}

// FUNCTION: FLATOUT 0x0041aad0
// name: inferred - shares the torque of the brakes between the wheels, damaged ones brake less
void Car::UpdateBrakes()
{
	float torque = m_brake * m_unk11B4 * 0.5f;
	float front = torque * m_unk70;
	m_wheels[0].m_brakeTorque = (1.0f - (1.0f - m_wheels[0].m_brakeHealth) * 0.5f) * front;
	m_wheels[1].m_brakeTorque = (1.0f - (1.0f - m_wheels[1].m_brakeHealth) * 0.5f) * front;
	float rear = (1.0f - m_unk70) * torque;
	float handBrake = m_unk12B4 * m_unk11B8 * 0.5f;
	m_wheels[2].m_brakeTorque = (1.0f - (1.0f - m_wheels[2].m_brakeHealth) * 0.5f) * rear + handBrake;
	m_wheels[3].m_brakeTorque = (1.0f - (1.0f - m_wheels[3].m_brakeHealth) * 0.5f) * rear + handBrake;
}

// FUNCTION: FLATOUT 0x0041e400
// name: inferred - loads the textures of the damaged car, of the lights and of the shadow; computer drivers have skins of their own
void Car::LoadTextures(const String &directory)
{
	if (m_flags & 2)
		return;

	char name[32];
	TextureManager *textures = g_textureManager;
	TextureManager::SetDirectory("data/cars/shared/");
	TextureManager::SetSharedDirectory(directory.c_str());
	if (m_player->m_unk328 == 4)
		sprintf(name, "skinai%i_damaged.tga", m_player->m_unk2C8);
	else
		sprintf(name, "skin%i_damaged.tga", m_player->m_unk2C8);
	m_damagedSkin = textures->Load(name, 2, 0x41);
	m_damagedLights = textures->Load("data/cars/shared/lights_damaged.tga", 2, 0);
	m_lightTexture = textures->Load("lights_glow.tga", 2, 0x100);
	m_litTexture = textures->Load("lights_glowlit.tga", 2, 0x100);
	Texture *damagedWindows = textures->Load("windows_damaged.tga", 2, 0x41);
	CarWindow *window = m_windows;
	for (int i = 0; i < 4; i++, window++)
		window->m_brokenTexture = damagedWindows;
	m_shadowMaterial.m_texture = textures->Load("shadow.tga", 2, 0x46);
	m_shadowMaterial.m_unk14 = 6;
	m_shadowMaterial.m_flags = 0x4E;
	m_shadowMaterial.m_unk18 = 1;
	m_shadowMaterial.m_shader = g_renderDevice->GetShader(15);
}

// FUNCTION: FLATOUT 0x0041ed90
// name: inferred - part whose node has the name, 0 when there is none
DynamicObject *Car::FindPart(const char *name) const
{
	for (int i = 0; i < m_parts.GetCount(); i++)
	{
		if (strcmp(m_parts.Begin()[i]->m_node->m_name.c_str(), name) == 0)
			return m_parts.Begin()[i];
	}
	return NULL;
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

// FUNCTION: FLATOUT 0x00428ee0
// name: inferred - place, movement and controls of the car for the recorder and the other machines.
// While the driver has just left the car the place and speed of the driver stand in it instead.
void Car::WriteState(CarState *state)
{
	if (m_unk1C70)
	{
		state->m_unk2DBit5 = m_unk1E34;
		if (m_unk1E34 && g_game->m_eventType == EVENTTYPE_STUNT)
			state->m_throttle = (unsigned char)LIMIT_TO_BITS(m_unk1E44 * 255.0f, 255.0f);
		else
			state->m_throttle = (unsigned char)LIMIT_TO_BITS(m_throttle * 255.0f, 255.0f);
		if (m_unk1E34)
		{
			Quaternion rotation;
			m_releaseMatrix.GetRotation(rotation);
			unsigned char *bytes = state->m_rotation;
			Vector3 axis(rotation.x, rotation.y, rotation.z);
			axis *= 1.0f / sqrtf(axis.x * axis.x + (axis.y * axis.y + axis.z * axis.z));
			((PackedDirection *)bytes)->Pack(axis);
			SET_BITS(bytes, 24, 16, LIMIT_TO_BITS(RANGE_TO_UNIT(rotation.w, -1.0f, 1.0f) * 65535.0f, 65535.0f))
			state->m_brake = (unsigned char)LIMIT_TO_BITS(m_releaseStrength * 255.0f, 255.0f);
			SET_BITS(state->m_speed, 0, 14, LIMIT_TO_BITS(RANGE_TO_UNIT(m_releaseSpeed.x, -100.0f, 100.0f) * 16383.0f, 16383.0f))
			SET_BITS(state->m_speed, 14, 12, LIMIT_TO_BITS(RANGE_TO_UNIT(m_releaseSpeed.y, -100.0f, 100.0f) * 4095.0f, 4095.0f))
			SET_BITS(state->m_speed, 26, 14, LIMIT_TO_BITS(RANGE_TO_UNIT(m_releaseSpeed.z, -100.0f, 100.0f) * 16383.0f, 16383.0f))
			SET_BITS(state->m_angularSpeed, 0, 14, LIMIT_TO_BITS(RANGE_TO_UNIT(m_releaseAngularSpeed.x, -20.0f, 20.0f) * 16383.0f, 16383.0f))
			SET_BITS(state->m_angularSpeed, 14, 12, LIMIT_TO_BITS(RANGE_TO_UNIT(m_releaseAngularSpeed.y, -20.0f, 20.0f) * 4095.0f, 4095.0f))
			SET_BITS(state->m_angularSpeed, 26, 14, LIMIT_TO_BITS(RANGE_TO_UNIT(m_releaseAngularSpeed.z, -20.0f, 20.0f) * 16383.0f, 16383.0f))
			SET_BITS(state->m_position, 0, 24, LIMIT_TO_BITS(RANGE_TO_UNIT(m_releasePosition.x, -1000.0f, 1000.0f) * 16777215.0f, 16777215.0f))
			SET_BITS(state->m_position, 24, 16, LIMIT_TO_BITS(RANGE_TO_UNIT(m_releasePosition.y, -100.0f, 100.0f) * 65535.0f, 65535.0f))
			SET_BITS(state->m_position, 40, 24, LIMIT_TO_BITS(RANGE_TO_UNIT(m_releasePosition.z, -1000.0f, 1000.0f) * 16777215.0f, 16777215.0f))
		}
		else
		{
			SET_BITS(state->m_speed, 0, 14, LIMIT_TO_BITS(RANGE_TO_UNIT(m_body.m_speed.x, -100.0f, 100.0f) * 16383.0f, 16383.0f))
			SET_BITS(state->m_speed, 14, 12, LIMIT_TO_BITS(RANGE_TO_UNIT(m_body.m_speed.y, -100.0f, 100.0f) * 4095.0f, 4095.0f))
			SET_BITS(state->m_speed, 26, 14, LIMIT_TO_BITS(RANGE_TO_UNIT(m_body.m_speed.z, -100.0f, 100.0f) * 16383.0f, 16383.0f))
			SET_BITS(state->m_angularSpeed, 0, 14, LIMIT_TO_BITS(RANGE_TO_UNIT(m_body.m_unk120.x, -20.0f, 20.0f) * 16383.0f, 16383.0f))
			SET_BITS(state->m_angularSpeed, 14, 12, LIMIT_TO_BITS(RANGE_TO_UNIT(m_body.m_unk120.y, -20.0f, 20.0f) * 4095.0f, 4095.0f))
			SET_BITS(state->m_angularSpeed, 26, 14, LIMIT_TO_BITS(RANGE_TO_UNIT(m_body.m_unk120.z, -20.0f, 20.0f) * 16383.0f, 16383.0f))
			unsigned char *bytes = state->m_rotation;
			Vector3 axis(m_body.m_rotation.x, m_body.m_rotation.y, m_body.m_rotation.z);
			axis *= 1.0f / sqrtf(axis.x * axis.x + (axis.y * axis.y + axis.z * axis.z));
			((PackedDirection *)bytes)->Pack(axis);
			SET_BITS(bytes, 24, 16, LIMIT_TO_BITS(RANGE_TO_UNIT(m_body.m_rotation.w, -1.0f, 1.0f) * 65535.0f, 65535.0f))
			SET_BITS(state->m_position, 0, 24, LIMIT_TO_BITS(RANGE_TO_UNIT(m_body.m_matrix.m[3][0], -1000.0f, 1000.0f) * 16777215.0f, 16777215.0f))
			SET_BITS(state->m_position, 24, 16, LIMIT_TO_BITS(RANGE_TO_UNIT(m_body.m_matrix.m[3][1], -100.0f, 100.0f) * 65535.0f, 65535.0f))
			SET_BITS(state->m_position, 40, 24, LIMIT_TO_BITS(RANGE_TO_UNIT(m_body.m_matrix.m[3][2], -1000.0f, 1000.0f) * 16777215.0f, 16777215.0f))
			state->m_brake = (unsigned char)LIMIT_TO_BITS(m_brake * 255.0f, 255.0f);
		}
		state->m_isDriving = m_unk1E38;
		m_unk1E34 = 0;
		m_unk1E38 = 0;
		state->m_isInWorld = 1;
		state->m_unk6 = (unsigned char)LIMIT_TO_BITS(m_unk12B4 * 255.0f, 255.0f);
		float steering = m_steering * 127.0f;
		if (steering < -127.0f)
			steering = -127.0f;
		else if (steering > 127.0f)
			steering = 127.0f;
		state->m_steering = (signed char)steering;
		state->m_rpm = (unsigned short)m_performance.m_engine.m_rpm;
		state->m_gear = m_performance.m_gearbox.m_gear + 1;
		state->m_isReversing = m_player->m_unk4AC;
		for (int i = 0; i < 4; i++)
		{
			state->m_springs[i] = (unsigned char)LIMIT_TO_BITS((m_wheels[i].m_unk130.y - m_wheels[i].m_matrix.m[3][1]) / m_wheelSuspension[i].m_maxLength * 255.0f, 255.0f);
			if (i < 2)
				SET_BITS(&state->m_wheelSpeeds[i], 0, 8, LIMIT_TO_BITS(RANGE_TO_UNIT(m_wheels[i].m_angularVelocity, -256.0f, 256.0f) * 255.0f, 255.0f))
			SET_BITS(&state->m_springSpeeds[i], 0, 8, LIMIT_TO_BITS(RANGE_TO_UNIT(m_wheelSuspension[i].m_springSpeed, -10.0f, 10.0f) * 255.0f, 255.0f))
		}
		SET_BITS(state->m_differentialSpeed, 0, 16, LIMIT_TO_BITS(RANGE_TO_UNIT(m_performance.m_differential.m_angularVelocity, -450.0f, 450.0f) * 65535.0f, 65535.0f))
	}
	else
		state->m_isInWorld = 0;
}

// FUNCTION: FLATOUT 0x00429d90
// name: inferred - the opposite of WriteState; the lids keep their place in the car
void Car::ReadState(const CarState *state)
{
	Matrix matrix = m_body.m_matrix;
	Matrix lidMatrices[2];
	if (m_lids[0])
		lidMatrices[0] = m_lids[0]->m_body.m_matrix;
	if (m_lids[1])
		lidMatrices[1] = m_lids[1]->m_body.m_matrix;
	bool isReleased = state->m_unk2DBit5;
	if (isReleased)
	{
		Quaternion rotation;
		Vector3 axis;
		((const PackedDirection *)state->m_rotation)->Unpack(axis);
		float w = UnitToRange(BitsToUnit<16>(GetBits<24, 16>(state->m_rotation)), -1.0f, 1.0f);
		float scale = sqrtf(1.0f - w * w);
		rotation.x = axis.x * scale;
		rotation.y = axis.y * scale;
		rotation.z = axis.z * scale;
		rotation.w = w;
		m_releaseMatrix.SetFromQuaternion(rotation);
		m_releaseStrength = UnpackUnit(state->m_brake);
		m_releaseSpeed = Vector3(UnitToRange(BitsToUnit<14>(GetBits<0, 14>(state->m_speed)), -100.0f, 100.0f),
			UnitToRange(BitsToUnit<12>(GetBits<14, 12>(state->m_speed)), -100.0f, 100.0f),
			UnitToRange(BitsToUnit<14>(GetBits<26, 14>(state->m_speed)), -100.0f, 100.0f));
		m_releaseAngularSpeed = Vector3(UnitToRange(BitsToUnit<14>(GetBits<0, 14>(state->m_angularSpeed)), -20.0f, 20.0f),
			UnitToRange(BitsToUnit<12>(GetBits<14, 12>(state->m_angularSpeed)), -20.0f, 20.0f),
			UnitToRange(BitsToUnit<14>(GetBits<26, 14>(state->m_angularSpeed)), -20.0f, 20.0f));
		m_releasePosition = Vector3(UnitToRange(BitsToUnit<24>(GetBits<0, 24>(state->m_position)), -1000.0f, 1000.0f),
			UnitToRange(BitsToUnit<16>(GetBits<24, 16>(state->m_position)), -100.0f, 100.0f),
			UnitToRange(BitsToUnit<24>(GetBits<40, 24>(state->m_position)), -1000.0f, 1000.0f));
		if (g_game->m_eventType == EVENTTYPE_STUNT)
		{
			m_unk1E44 = UnpackUnit(state->m_throttle);
			m_throttle = 0.0f;
		}
		else
			m_throttle = UnpackUnit(state->m_throttle);
	}
	else
	{
		m_body.m_unk120 = Vector3(UnitToRange(BitsToUnit<14>(GetBits<0, 14>(state->m_angularSpeed)), -20.0f, 20.0f),
			UnitToRange(BitsToUnit<12>(GetBits<14, 12>(state->m_angularSpeed)), -20.0f, 20.0f),
			UnitToRange(BitsToUnit<14>(GetBits<26, 14>(state->m_angularSpeed)), -20.0f, 20.0f));
		m_body.m_speed = Vector3(UnitToRange(BitsToUnit<14>(GetBits<0, 14>(state->m_speed)), -100.0f, 100.0f),
			UnitToRange(BitsToUnit<12>(GetBits<14, 12>(state->m_speed)), -100.0f, 100.0f),
			UnitToRange(BitsToUnit<14>(GetBits<26, 14>(state->m_speed)), -100.0f, 100.0f));
		Quaternion rotation;
		Vector3 axis;
		((const PackedDirection *)state->m_rotation)->Unpack(axis);
		float w = UnitToRange(BitsToUnit<16>(GetBits<24, 16>(state->m_rotation)), -1.0f, 1.0f);
		float scale = sqrtf(1.0f - w * w);
		rotation.x = axis.x * scale;
		rotation.y = axis.y * scale;
		rotation.z = axis.z * scale;
		rotation.w = w;
		m_body.SetRotation(rotation);
		m_body.SetPosition(Vector3(UnitToRange(BitsToUnit<24>(GetBits<0, 24>(state->m_position)), -1000.0f, 1000.0f),
			UnitToRange(BitsToUnit<16>(GetBits<24, 16>(state->m_position)), -100.0f, 100.0f),
			UnitToRange(BitsToUnit<24>(GetBits<40, 24>(state->m_position)), -1000.0f, 1000.0f)));
		m_throttle = UnpackUnit(state->m_throttle);
		SetBrake(UnpackUnit(state->m_brake));
	}
	m_unk12B4 = UnpackUnit(state->m_unk6);
	m_steering = state->m_steering * (1.0f / 127.0f);
	m_performance.m_gearbox.ChangeToGear(state->m_gear - 1);
	m_performance.m_engine.m_rpm = state->m_rpm;
	m_performance.m_engine.m_angularVelocity = m_performance.m_engine.m_rpm * (3.1415927f / 30.0f);
	for (int i = 0; i < 4; i++)
	{
		m_wheels[i].m_matrix.m[3][1] = m_wheels[i].m_unk130.y - UnpackUnit(state->m_springs[i]) * m_wheelSuspension[i].m_maxLength;
		if (i < 2)
			m_wheels[i].m_angularVelocity = UnitToRange(BitsToUnit<8>(GetBits<0, 8>(&state->m_wheelSpeeds[i])), -256.0f, 256.0f);
		m_wheelSuspension[i].m_springSpeed = UnitToRange(BitsToUnit<8>(GetBits<0, 8>(&state->m_springSpeeds[i])), -10.0f, 10.0f);
		m_wheelSuspension[i].m_length = m_wheels[i].m_unk130.y - m_wheels[i].m_matrix.m[3][1];
	}
	m_performance.m_differential.m_angularVelocity = UnitToRange(BitsToUnit<16>(GetBits<0, 16>(state->m_differentialSpeed)), -450.0f, 450.0f);
	m_wheels[3].m_angularVelocity = UnitToRange(BitsToUnit<16>(GetBits<0, 16>(state->m_differentialSpeed)), -450.0f, 450.0f);
	m_wheels[2].m_angularVelocity = UnitToRange(BitsToUnit<16>(GetBits<0, 16>(state->m_differentialSpeed)), -450.0f, 450.0f);
	Unk41a7a0();
	Matrix newMatrix = m_body.m_matrix;
	for (int j = 0; j < 2; j++)
	{
		DynamicObject *lid = m_lids[j];
		if (lid && lid->m_unk10 == 1)
		{
			Matrix inverse;
			inverse.SetInverseColumn(0, matrix);
			inverse.SetInverseColumn(1, matrix);
			inverse.SetInverseColumn(2, matrix);
			inverse.SetLastColumn();
			Matrix relative;
			relative.SetProduct(lidMatrices[j], inverse);
			Matrix lidMatrix;
			lidMatrix.SetProduct(relative, newMatrix);
			lid->m_body.SetMatrix(lidMatrix);
		}
	}
	if (isReleased)
	{
		if (g_game->m_eventType == EVENTTYPE_STUNT)
			Unk4150f0(m_releaseStrength, m_unk1E44);
		else
			Unk414580(m_releaseStrength);
	}
	if (state->m_isDriving)
		m_ragdoll.SetSimulated(0);
}

// FUNCTION: FLATOUT 0x0042c280
// name: inferred - asks the race to put the car back when it touches ground of kind 2 or was in the air for too long
void Car::CheckReset(float time)
{
	int numContacts = m_contacts.GetCount();
	int numWheels = 0;
	int numForbidden = 0;
	for (int i = 0; i < 4; i++)
	{
		if (m_wheels[i].m_unk170)
		{
			numWheels++;
			switch (g_scene->m_groundKinds[m_wheelSurfaces[i]].m_kind)
			{
			case 0:
				continue;
			case 1:
				continue;
			case 2:
				numForbidden++;
				continue;
			}
		}
	}
	int reset = 0;
	if (numForbidden > 0)
	{
		reset = 1;
		m_resetReason = RESETREASON_NONE;
		m_resetTime = 0.0f;
	}
	else if (numWheels || numContacts)
	{
		m_resetReason = RESETREASON_NONE;
		m_resetTime = 0.0f;
	}
	else
	{
		if (m_resetReason != RESETREASON_AIR)
			m_resetTime = 0.0f;
		m_resetReason = RESETREASON_AIR;
		m_resetTime += time;
		if (m_resetTime > g_resetTimeAir)
			reset = 1;
	}
	switch (m_resetReason)
	{
	case RESETREASON_AIR:
		if (g_game->m_eventType != EVENTTYPE_DERBY && g_game->m_eventType != EVENTTYPE_STUNT && m_resetTime > g_resetTimeAir)
			reset = 1;
		break;
	case RESETREASON_JAM:
		if (m_resetTime > g_resetTimeJam)
			reset = 1;
		break;
	case RESETREASON_OUT_OF_TRACK:
		if (m_resetTime > g_resetTimeOutOfTrack)
			reset = 1;
		break;
	case RESETREASON_ILLEGAL:
		if (m_resetTime > g_resetTimeIllegal1)
			reset = 1;
		break;
	}
	if (reset)
		g_race->Unk20(m_player);
}

// FUNCTION: FLATOUT 0x0042c400
// name: inferred - puts the car into the world or takes it out
void Car::Unk42c400(bool active)
{
	if (m_unk1C70 == active)
		return;
	if (active)
	{
		AddToWorld(m_world, &g_scene->m_nodes);
		m_world->Activate(&m_body);
		m_ragdoll.SetSimulated(0);
		m_ragdoll.SetActive(1);
	}
	else
	{
		RemoveFromWorld(&g_scene->m_nodes, m_world);
		for (int i = 0; i < 4; i++)
			m_skidMarks[i].Clear();
		m_ragdoll.SetSimulated(0);
		m_ragdoll.SetActive(0);
	}
	m_unk1C70 = active;
	m_unk1C71 = true;
}

// FUNCTION: FLATOUT 0x00423890
// name: inferred - 0x424490 gives it to the loader of the model file, which calls it for each material
Material *MakeCarMaterial(const MaterialRecord *record, void *object)
{
	return ((Car *)object)->AddMaterial(record);
}

// FUNCTION: FLATOUT 0x004238a0
// name: inferred - a material of the car with the values of the file, one for each name. The skin depends on the driver
Material *Car::AddMaterial(const MaterialRecord *record)
{
	Material *material = NULL;
	for (Material **p = m_materials.m_begin; p != m_materials.m_end; p++)
	{
		Material *known = *p;
		if (!stricmp(known->m_name.c_str(), record->m_name.c_str()))
		{
			material = known;
			break;
		}
	}
	if (material)
		return material;

	TextureManager *textures = g_textureManager;
	material = new Material;
	material->m_name = record->m_name;
	int type = record->m_type;
	material->m_unk14 = record->m_unk74;
	material->m_flags = record->m_flags;
	switch (type)
	{
	case 5:
	case 6:
	case 7:
	case 8:
	case 9:
	case 11:
	case 12:
	case 13:
	case 26:
		break;
	default:
		type = 7;
		break;
	}
	int loadFlags = 0;
	if (strstr(material->m_name.c_str(), "window"))
	{
		type = 6;
		loadFlags = 1;
	}
	if (strstr(material->m_name.c_str(), "light_"))
		type = 14;

	if (record->m_textureName.size() > 0)
	{
		if (stricmp(record->m_textureName.c_str(), "skin1.tga") && stricmp(record->m_textureName.c_str(), "body.tga"))
		{
			material->m_texture = textures->Load(record->m_textureName.c_str(), 2, loadFlags);
		}
		else
		{
			char name[16];
			if (m_player->m_unk328 == 4)
				sprintf(name, "skinai%d.tga", m_player->m_unk2C8);
			else
				sprintf(name, "skin%d.tga", m_player->m_unk2C8);
			material->m_texture = textures->Load(name, 2, 0);
		}
	}
	if (record->m_unk38.size() > 0)
		material->m_unk4 = (int)textures->Load(record->m_textureName.c_str(), 2, 0);

	material->m_shader = g_renderDevice->GetShader(type);
	material->m_unk8C = type;
	int setting;
	if (material->m_unk14)
	{
		setting = g_renderDevice->GetUnk2CC(type);
		if (material->m_flags & 0x4000)
		{
			material->m_flags &= ~2;
			material->m_unk14 = 0;
			material->m_unk18 = 0x7F;
			setting = g_renderDevice->GetUnk2C8(type);
		}
		material->m_flags |= 0x40;
	}
	else
		setting = g_renderDevice->GetUnk2C8(type);
	material->m_unk90 = setting;
	material->m_unk20.Set(record->m_unkA0[0], record->m_unkA0[1], record->m_unkA0[2], record->m_unkA0[3]);
	material->m_unk40.Set(record->m_unkB0[0], record->m_unkB0[1], record->m_unkB0[2], record->m_unkB0[3]);
	material->m_unk50.x = record->m_unk90[0];
	material->m_unk50.y = record->m_unk90[1];
	material->m_unk50.z = record->m_unk90[2];
	material->m_unk50.w = record->m_unk90[3];
	material->m_unk30.Set(record->m_unkC0[0], record->m_unkC0[1], record->m_unkC0[2], record->m_unkC0[3]);
	material->m_unk60 = record->m_unkD0;

	switch (type)
	{
	case 5:
		material->m_unk8 = m_damagedSkin;
		m_skinMaterials.Add(material);
		m_reflecting.Add(material);
		break;
	case 6:
		m_reflecting.Add(material);
		break;
	case 7:
	case 8:
	case 9:
	case 10:
	case 11:
	case 12:
	case 14:
	case 26:
		m_unk36B4.Add(material);
		break;
	}
	m_materials.Add(material);
	return material;
}
