// File name: inferred, see Car.h.
#include <stdio.h>
#include "Application.h"
#include "Bfs.h"
#include "Car.h"
#include "CarLid.h"
#include "CarLights.h"
#include "CollisionQuery.h"
#include "CollisionSound.h"
#include "DebrisParticles.h"
#include "File.h"
#include "FloatToInt.h"
#include "ForceFeedback.h"
#include "Game.h"
#include "Inventory.h"
#include "LoadingScreen.h"
#include "LuaTable.h"
#include "Network.h"
#include "NetworkMessage.h"
#include "NodeTree.h"
#include "Protection.h"
#include "Race.h"
#include "RaceLoop.h"
#include "Random.h"
#include "RenderDevice.h"
#include "ScriptHost.h"
#include "Settings.h"
#include "Scoring.h"
#include "Texture.h"
#include "VectorTools.h"

// FUNCTION: FLATOUT 0x00413260
// name: inferred - speed of the place of the driver from the turning of the car, 0x4133b0 compares it with the one after the movement.
// The original has inline assembly for the place and the cross product, written in C++, stays OPEN
void Car::Unk413260()
{
	const RigidBody &body = m_body;
	Vector3 place = m_unk278C;
	place += m_driverPlace;
	Vector3 position;
	TransformPoint(position, place, body.m_matrix);
	Vector3 distance = position - *(const Vector3 *)body.m_matrix.m[3];
	SetCross(m_unk12E8, body.m_unk120, distance);
}

// FUNCTION: FLATOUT 0x004133b0
// name: inferred - smooths the acceleration of the car and of the place of the driver, 0 while the car stands.
void Car::Unk4133b0()
{
	float strength = 0.0f;
	// name: inferred - a copy of the speed: the exe loads x, y and z once, in front of the three squares (0x4133b3). A helper that takes its vector
	// by value gives the same bytes, so the form is not proven
	Vector3 current = m_body.m_speed;
	float speedSquared = current.LengthSquared();
	if (speedSquared > 0.1f * 0.1f)
	{
		if (speedSquared > 0.25f)
			strength = 1.0f;
		else
			strength = (sqrtf(speedSquared) - 0.1f) * 2.5f;
	}
	Vector3 place = m_unk278C;
	place += m_driverPlace;
	Vector3 position;
	const RigidBody &body = m_body;
	TransformPoint(position, place, body.m_matrix);
	Vector3 speed;
	{
		Vector3 distance;
		distance.SetDifference(position, *(const Vector3 *)body.m_matrix.m[3]);
		SetCross(speed, body.m_unk120, distance);
	}
	m_unk12E8 = speed - m_unk12E8;
	m_unk12E8 *= m_unk12C0;
	m_unk12E8 += m_acceleration;
	m_unk12E8 *= strength;
	m_unk12F4 *= 0.5f;
	m_unk12F4 += m_acceleration * 0.5f;
	m_unk1300 *= 0.65f;
	m_unk1300 += m_unk12E8 * (1.0f - 0.65f);
}

// FUNCTION: FLATOUT 0x00413750
// name: inferred - turns the steering wheel with a small tremble, smooths the push on the driver and moves the wipers
void Car::Unk413750(float time)
{
	static float s_tremble = m_wheelDisplacement;	// 0x006c6044
	float steering = m_steering;
	Vector3 up(0.0f, 1.0f, 0.0f);
	Vector3 forward(0.0f, 0.0f, 1.0f);
	float speed = m_body.m_speed.Length();
	float tremble;
	if (speed > 5.0f)
	{
		float strength = 1.0f;
		if (speed < 20.0f)
			strength = (speed - 5.0f) * (1.0f / 15.0f);
		tremble = (GetRandomFloat() * 2.0f - 1.0f) * strength * 0.4f;
	}
	else
		tremble = (GetRandomFloat() * 2.0f - 1.0f) * 0.0f;
	float keep = FastPower(0.00001f, time);
	m_unk2764 = m_unk2764 * keep + (1.0f - keep) * (tremble * s_tremble);
	float angle = steering + m_unk2764;
	if (angle < -1.0f)
		angle = -1.0f;
	else if (angle > 1.0f)
		angle = 1.0f;
	if (m_unk2740)
	{
		ObjectNode *wheel = m_unk2740;
		const Vector3 &axis = *(const Vector3 *)wheel->m_matrix.m[2];
		Matrix basis;
		*(Vector3 *)basis.m[2] = axis;
		SetCross(*(Vector3 *)basis.m[0], up, axis);
		Normalize(*(Vector3 *)basis.m[0]);
		SetCross(*(Vector3 *)basis.m[1], *(const Vector3 *)basis.m[2], *(const Vector3 *)basis.m[0]);
		Matrix rotation;
		rotation.SetFromAxisAngle(forward, angle * (3.14159265f * 0.5f));
		SetTranslation(rotation, *(const Vector3 *)wheel->m_matrix.m[3]);
		wheel->m_matrix = rotation;
		wheel->m_matrix.MultiplyRotation(basis);
	}

	float keepFast = FastPower(0.000001f, time);
	float keepSlow = FastPower(0.00002f, time);
	float addFast = 1.0f - keepFast;
	float addSlow = 1.0f - keepSlow;
	Vector3 push = m_unk1300;
	float size = push.LengthSquared();
	if (size > 14.0f * 14.0f)
		push *= 1.0f / sqrtf(size);
	else if (size < 2.0f * 2.0f)
		push.Clear();
	else
	{
		push *= 1.0f / sqrtf(size);
		push *= (sqrtf(size) - 2.0f) * (1.0f / 12.0f);
	}
	Vector3 local;
	local.x = push.Dot(*(const Vector3 *)m_body.m_matrix.m[0]);
	local.y = push.Dot(*(const Vector3 *)m_body.m_matrix.m[1]);
	local.z = push.Dot(*(const Vector3 *)m_body.m_matrix.m[2]);
	m_unk2768.x = m_unk2768.x * keepFast + local.x * addFast;
	m_unk2768.y = m_unk2768.y * keepFast + local.y * addFast;
	m_unk2768.z = m_unk2768.z * keepFast + local.z * addFast;
	m_unk2774.x = m_unk2774.x * keepSlow + local.x * addSlow;
	m_unk2774.y = m_unk2774.y * keepSlow + local.y * addSlow;
	m_unk2774.z = m_unk2774.z * keepSlow + local.z * addSlow;

	m_wiperTime = fmodf(m_wiperTime + time, 2.0f);
	float position = m_wiperTime;
	if (position >= 1.0f)
		position = 2.0f - position;
	for (int i = 0; i < 2; i++)
	{
		if (m_wipers[i] && m_wiperAnimations[i])
		{
			Matrix matrix = m_body.m_matrix;
			Vector3 place = m_wiperPositions[i];
			TransformPoint(place, m_body.m_matrix);
			SetTranslation(matrix, place);
			ObjectNode *node = m_wipers[i];
			node->m_worldMatrix = matrix;
			node->m_matrix = matrix;
			AddFlaggedNode(node);
			node->m_flags |= 0x200;
			m_state.m_unk0 = true;
			m_state.m_unk8 = *(const Vector3 *)matrix.m[3];
			m_wiperAnimations[i]->Animate(0, m_wipers[i], position, m_wiperBones[i]);
			m_wipers[i]->m_bones.m_count = m_wiperAnimations[i]->m_numBones;
			m_wipers[i]->m_bones.m_matrices = m_wiperBones[i];
		}
	}
}

// FUNCTION: FLATOUT 0x00413f90
// name: inferred - the engine in the inventory of the player tells the file of its sounds. All sounds only for up to two players at this machine.
void Car::LoadSounds()
{
	bool allSounds = m_player && m_player->m_unk320 && m_flags & 1;
	int numPlayers = g_race->GetNumLocalPlayers();
	if (g_game->IsTakingTurns())
		numPlayers = g_game->m_unk2C;
	if (numPlayers > 2)
		allSounds = false;
	lua_State *state = g_scriptHost->m_lua->m_state;
	LuaState lua(state);
	LuaStackGuard guard(state);
	Equipment *engine = FindEquipment(g_playerInventory->GetEquipmentList(m_player->m_index), "Car", "Engine");
	char fileName[MAX_PATH];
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
		int count = m_ragdoll.m_numBodies;
		RigidBody *bodies = m_ragdoll.m_bodies;
		for (int i = 0; i < count; i++)
			bodies[i].m_collisionSound = sound;
	}
}

// name: inferred - 0x415580 multiplies the speed of the parts of the driver with these
const float g_ragdollSpeeds[11] = { 1.0f, 0.9f, 0.7f, 0.7f, 0.3f, 0.7f, 0.3f };
const float g_launchSpeeds[11] = { 1.0f, 0.9f, 0.7f, 0.7f, 0.3f, 0.7f, 0.3f };
const float g_ejectSpeeds[11] = { 1.0f, 0.9f, 0.7f, 0.7f, 0.3f, 0.7f, 0.3f };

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
			if (ground.m_surfaceSound)
			{
				m_soundEffects.SetContact(i, ground.m_surfaceSound - 1, wheel.m_unk180, wheel.m_radius, wheel.m_angularVelocity, wheel.m_unk1C4, wheel.m_unk1C8);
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

// FUNCTION: FLATOUT 0x00414580
// name: inferred - the driver leaves the car through the front window. While the car is played back the place, speed and random numbers are the recorded ones
void Car::Unk414580(float strength)
{
	if (g_game->IsNetworkGame())
	{
		if (m_player->m_unk328 == 2 || m_unk37B1)
			return;
	}
	else if (g_game->m_eventType != EVENTTYPE_DERBY && !g_settings.m_ragdoll)
		return;

	Vector3 direction = *(const Vector3 *)m_body.m_matrix.m[2];
	Vector3 speed = m_body.m_speed;
	Matrix matrix;
	if (m_recorderState == RECORDER_RECORD)
	{
		m_unk1E34 = 1;
		m_releaseSeed = GetRandom();
		SeedRandom(m_releaseSeed);
		m_releaseStrength = strength;
		m_releaseDirection = direction;
		m_releaseSpeed = speed;
		Matrix rotation;
		rotation.SetRotationX(3.14159265f * 0.3f);
		matrix.SetProduct(rotation, m_body.m_matrix);
		matrix.m[3][1] += 0.2f;
		matrix.m[3][0] += direction.x * 0.2f;
		matrix.m[3][1] += direction.y * 0.2f;
		matrix.m[3][2] += direction.z * 0.2f;
		m_unk1E48 = *(const Vector3 *)m_body.m_matrix.m[3];
		m_releaseMatrix = matrix;
		m_releasePosition = *(const Vector3 *)matrix.m[3];
		if (m_player->m_unk328 == 1)
			m_player->AddNitro(0.2f);
	}
	else
	{
		direction = m_releaseDirection;
		speed = m_releaseSpeed;
		SeedRandom(m_releaseSeed);
		matrix = m_releaseMatrix;
		*(Vector3 *)matrix.m[3] = m_releasePosition;
		m_unk1E48 = *(const Vector3 *)m_body.m_matrix.m[3];
	}

	m_ragdoll.SetSimulated(0);
	PhysicsWorld *world = g_scene->m_physics;
	world->SetStartShape(&m_body.m_shape);
	m_ragdoll.SetCollisionGroup(m_body.m_shape.m_group);
	m_ragdoll.SetRandomPose(matrix);
	m_ragdoll.SetSimulated(1);

	speed.y += 5.0f;
	speed.x += (1.0f - GetRandomFloat() * 2.0f) * 0.1f;
	speed.z += (1.0f - GetRandomFloat() * 2.0f) * 0.1f;
	speed.x += direction.x * strength;
	speed.y += direction.y * strength;
	speed.z += direction.z * strength;
	RigidBody *bodies = m_ragdoll.m_bodies;
	for (int i = 0; i < m_ragdoll.m_numBodies; i++)
	{
		Vector3 bodySpeed;
		bodySpeed.x = (0.5f - GetRandomFloat()) * 4.0f + speed.x;
		bodySpeed.y = (0.5f - GetRandomFloat()) * 4.0f + speed.y;
		bodySpeed.z = (0.5f - GetRandomFloat()) * 4.0f + speed.z;
		float forward = (GetRandomFloat() * 3.0f + 1.0f) * g_ejectSpeeds[i];
		bodySpeed.x += direction.x * forward;
		bodySpeed.y += direction.y * forward;
		bodySpeed.z += direction.z * forward;
		bodies[i].m_speed = bodySpeed;
	}

	if ((g_game->m_gameMode == GAMEMODE_JOIN || g_game->m_gameMode == GAMEMODE_HOST) && m_player->m_unk320)
	{
		RagdollMessage message;
		message.m_player = (unsigned char)(m_player->m_index - 1);
		Quaternion rotation;
		matrix.GetRotation(rotation);
		float scale = 1.0f / sqrtf(rotation.x * rotation.x + rotation.y * rotation.y + rotation.z * rotation.z);
		Vector3 axis;
		axis.x = rotation.x * scale;
		axis.y = rotation.y * scale;
		axis.z = rotation.z * scale;
		((PackedDirection *)message.m_rotation)->Pack(axis);
		SET_BITS(message.m_rotation, 24, 16, LIMIT_TO_BITS(RANGE_TO_UNIT(rotation.w, -1.0f, 1.0f) * 65535.0f, 65535.0f))
		SET_BITS(message.m_position, 0, 24, LIMIT_TO_BITS(RANGE_TO_UNIT(matrix.m[3][0], -10000.0f, 10000.0f) * 16777215.0f, 16777215.0f))
		SET_BITS(message.m_position, 24, 16, LIMIT_TO_BITS(RANGE_TO_UNIT(matrix.m[3][1], -100.0f, 100.0f) * 65535.0f, 65535.0f))
		SET_BITS(message.m_position, 40, 24, LIMIT_TO_BITS(RANGE_TO_UNIT(matrix.m[3][2], -10000.0f, 10000.0f) * 16777215.0f, 16777215.0f))
		SET_BITS(message.m_speed, 0, 14, LIMIT_TO_BITS(RANGE_TO_UNIT(speed.x, -100.0f, 100.0f) * 16383.0f, 16383.0f))
		SET_BITS(message.m_speed, 14, 12, LIMIT_TO_BITS(RANGE_TO_UNIT(speed.y, -100.0f, 100.0f) * 4095.0f, 4095.0f))
		SET_BITS(message.m_speed, 26, 14, LIMIT_TO_BITS(RANGE_TO_UNIT(speed.z, -100.0f, 100.0f) * 16383.0f, 16383.0f))
		message.m_time = m_unk37BC;
		NetworkLock transport(g_network->m_transport);
		transport->SendToAll(g_noConnections, &message, 1);
	}
	AddSpecialSound(m_player->m_unk2D0 ? 5 : 4, &bodies[0], -1.0f);
	BreakWindow(0, 1);
}

// FUNCTION: FLATOUT 0x004150f0
// name: inferred - in a stunt event the driver leaves the car upwards at an angle, without the message that 0x414580 sends.
void Car::Unk4150f0(float speed, float angle)
{
	if (m_recorderState == RECORDER_RECORD)
	{
		m_unk1E34 = 1;
		m_unk1E44 = angle;
		m_releaseSeed = GetRandom();
		SeedRandom(m_releaseSeed);
	}
	else
		SeedRandom(m_releaseSeed);
	m_unk1E48 = *(const Vector3 *)m_body.m_matrix.m[3];
	Matrix rotation;
	rotation.SetRotationX(3.14159265f * 0.3f);
	Matrix matrix;
	matrix.SetProduct(rotation, m_body.m_matrix);
	matrix.m[3][1] += 0.5f;
	matrix.m[3][0] += m_body.m_matrix.m[2][0] * 0.5f;
	matrix.m[3][1] += m_body.m_matrix.m[2][1] * 0.5f;
	matrix.m[3][2] += m_body.m_matrix.m[2][2] * 0.5f;

	m_ragdoll.SetSimulated(0);
	PhysicsWorld *world = g_scene->m_physics;
	world->SetStartShape(&m_body.m_shape);
	m_ragdoll.SetCollisionGroup(m_body.m_shape.m_group);
	m_ragdoll.SetRandomPose(matrix);
	m_ragdoll.SetSimulated(1);

	Vector3 velocity = m_body.m_speed;
	rotation.SetRotationX(-angle);
	rotation.MultiplyRotation(m_body.m_matrix);
	Vector3 push(0.0f, 0.0f, speed);
	Rotate(push, rotation);
	velocity += push;
	RigidBody *bodies = m_ragdoll.m_bodies;
	for (int i = 0; i < m_ragdoll.m_numBodies; i++)
	{
		float forward = (GetRandomFloat() * 3.0f + 1.0f) * g_launchSpeeds[i];
		bodies[i].m_speed = Vector3(m_body.m_matrix.m[2][0] * forward + velocity.x, m_body.m_matrix.m[2][1] * forward + velocity.y,
			m_body.m_matrix.m[2][2] * forward + velocity.z);
	}
	AddSpecialSound(m_player->m_unk2D0 ? 5 : 4, &bodies[0], -1.0f);
	BreakWindow(0, 1);
}

// FUNCTION: FLATOUT 0x00415580
// name: inferred - the driver leaves the car as on the machine that controls it.
void Car::ReleaseRagdoll(const RagdollMessage *message)
{
	float time = (m_unk37BC - message->m_time) * 0.001f;
	Vector3 start;
	start.z = BitsToUnit<24>(GetBits<40, 24>(message->m_position));
	start.y = BitsToUnit<16>(GetBits<24, 16>(message->m_position));
	start.x = BitsToUnit<24>(GetBits<0, 24>(message->m_position));
	start.x = UnitToRange(start.x, -10000.0f, 10000.0f);
	start.y = UnitToRange(start.y, -100.0f, 100.0f);
	start.z = UnitToRange(start.z, -10000.0f, 10000.0f);
	Vector3 speed;
	speed.z = BitsToUnit<14>(GetBits<26, 14>(message->m_speed));
	speed.y = BitsToUnit<12>(GetBits<14, 12>(message->m_speed));
	speed.x = BitsToUnit<14>(GetBits<0, 14>(message->m_speed));
	speed.x = UnitToRange(speed.x, -100.0f, 100.0f);
	speed.y = UnitToRange(speed.y, -100.0f, 100.0f);
	speed.z = UnitToRange(speed.z, -100.0f, 100.0f);
	Vector3 position = start + speed * time;
	Vector3 direction;
	((const PackedDirection *)message->m_rotation)->Unpack(direction);
	float w = BitsToUnit<16>(GetBits<24, 16>(message->m_rotation));
	w = w * 2.0f - 1.0f;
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
	PhysicsWorld *world = g_scene->m_physics;
	world->SetStartShape(&m_body.m_shape);
	m_ragdoll.SetCollisionGroup(m_body.m_shape.m_group);
	m_ragdoll.SetRandomPose(matrix);
	m_ragdoll.SetSimulated(1);
	for (int i = 0; i < m_ragdoll.m_numBodies; i++)
	{
		RigidBody &body = m_ragdoll.m_bodies[i];
		Vector3 bodySpeed;
		bodySpeed.x = (0.5f - GetRandomFloat()) * 4.0f + speed.x;
		bodySpeed.y = (0.5f - GetRandomFloat()) * 4.0f + speed.y;
		bodySpeed.z = (0.5f - GetRandomFloat()) * 4.0f + speed.z;
		float up = (GetRandomFloat() * 3.0f + 1.0f) * g_ragdollSpeeds[i];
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
	Array<Contact> &contacts = m_contacts;
	if (contacts.m_end == contacts.m_begin)
		return;
	int count = contacts.GetCount();
	int used = m_allContacts.GetCount();
	int space = 64 - used;
	int numNew = count <= space ? count : space;
	if (numNew)
	{
		m_allContacts.Resize(used + numNew);
		memcpy(m_allContacts.m_begin + used, contacts.m_begin, numNew * sizeof(Contact));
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

// FUNCTION: FLATOUT 0x00418290
// name: inferred - brings the parts, lights, damage and the driver up to date after the simulation has moved the car.
void Car::Unk418290()
{
	CollectContacts();
	float time = m_timeStep * 0.001f;
	m_unk12C4 = m_body.m_speed;
	m_unk12C4 -= m_previousSpeed;
	m_unk12C4 *= 1.0f / time;
	for (int i = 0; i < 4; i++)
		m_wheels[i].UpdateNode();
	Unk413750(time);
	UpdateLights();
	Unk42e020();
	UpdateNodes();
	if (m_trunk)
		m_trunk->Unk42d1b0();
	if (m_hood)
		m_hood->Unk42d1b0();
	if (!m_unk3790)
	{
		UpdateDamage();
		if (!m_ragdoll.m_isSimulated)
		{
			Matrix matrix = m_body.m_matrix;
			Vector3 place = m_driverPlace;
			TransformPoint(place, m_body.m_matrix);
			*(Vector3 *)matrix.m[3] = place;
			if (m_unk1C70)
			{
				m_ragdoll.SetActive(1);
				m_ragdoll.SetPose(matrix, m_steering);
			}
		}
	}
	else if (m_unk3794 > 10000)
		m_unk3790 = 0;
	m_unk3784 = 0;
	m_unk378C = 0;
	if (m_unk3798)
	{
		if (m_unk379C > 10000)
		{
			m_unk3798 = 0;
			m_unk37A0 = 0.0f;
		}
	}
	else
		m_unk37A0 = 0.0f;
}

// FUNCTION: FLATOUT 0x0041aa20
// name: inferred - a wheel that is pushed in to the end hits the car like a contact with the ground
void Car::CollideBumpers()
{
	Scene *scene = g_scene;
	for (int i = 0; i < 4; i++)
	{
		if (m_wheels[i].m_unk170)
		{
			if (m_wheelSuspension[i].m_length < m_wheelSuspension[i].m_minLength + 0.001f)
				m_world->AddContact(&m_body, m_groundPoints[i], m_groundNormals[i], m_wheelSuspension[i].m_bumperDepth, scene->m_groundKinds[m_wheelSurfaces[i]].m_wheelRestitution * m_wheelSuspension[i].m_bumperRestitution * m_body.m_restitution);
		}
	}
}

static const float s_maxAligningForce = 9000.0f;	// 0x00659820, name: inferred
static const float s_springForce = 7500.0f;			// 0x00659804, name: inferred
static const float s_damperForce = 8000.0f;			// 0x00659808, name: inferred
static const int s_forceOrder[8] = { 0, 1, 0, 2, 0, 1, 0, 3 };	// 0x00659834, name: inferred - the aligning force every second time

// FUNCTION: FLATOUT 0x0041ba00
// name: inferred - effects of the steering wheel: hits, aligning force of the tires, spring, damper and the ground
void Car::UpdateForces(int time, Controller *controller)
{
	if (!controller->m_hasForces || !g_settings.m_controller->m_forceMagnitude)
		return;
	bool isSingle = controller->UnkC8() != 0;
	m_forceTime += time;
	if (m_forceTime < 20)
		return;
	m_forceTime %= 20;
	if (m_ragdoll.m_isSimulated)
		m_hitForce = 0.0f;
	else
	{
		float hit = m_hitNormal.x * (m_hitStrength * m_body.m_inverseMass);
		float size = fabsf(hit);
		if (size > 0.5f)
		{
			float force;
			if (size > 10.0f)
				force = 10000.0f;
			else
				force = (size - 0.5f) * (10000.0f / 3.5f);
			if (hit >= 0.0f)
				m_hitForce += force;
			else
				m_hitForce -= force;
			if (m_hitForce > 10000.0f)
				m_hitForce = 10000.0f;
			if (m_hitForce < -10000.0f)
				m_hitForce = -10000.0f;
			m_hitForceFading = 0.99f;
		}
		else
		{
			m_hitForce *= m_hitForceFading;
			if (m_hitForce < 10.0f)
				m_hitForce = 0.0f;
			m_hitForceFading *= 0.97f;
		}
	}
	float pause = isSingle ? 150.0f : 45.0f;
	if (m_hitTime < pause)
		m_hitTime += time;
	else
	{
		float bodyHit = m_body.m_inverseMass * m_hitStrength;
		float strength = m_unk37E8;
		if (!m_ragdoll.m_isSimulated && bodyHit > strength)
			strength = bodyHit;
		m_hitTime = 0;
		m_hitStrength = 0.0f;
		m_hitNormal.Clear();
		m_unk37E8 = 0.0f;
		if (strength > 2.0f)
		{
			int magnitude;
			if (strength > 10.0f)
				magnitude = 10000;
			else
				magnitude = (int)((strength - 2.0f) * (10000.0f / 8.0f));
			controller->PlaySquare0(magnitude);
			if (isSingle)
				return;
		}
		else if (isSingle)
		{
			controller->StopSurface0();
			return;
		}
	}
	if (m_ragdoll.m_isSimulated)
	{
		if (controller->IsPaused())
			controller->ResumeForces();
		controller->StopConstant();
		controller->StopSpring();
		controller->StopSurfaces();
		controller->StopDamper();
		return;
	}
	if (!m_wheels[0].m_unk170 && !m_wheels[1].m_unk170)
	{
		if (!controller->IsPaused())
		{
			controller->PauseForces();
			return;
		}
	}
	else if (controller->IsPaused())
	{
		controller->ResumeForces();
		if (isSingle)
			return;
	}
	const Vector3 &velocity = m_body.m_speed;
	float speed = sqrtf(velocity.x * velocity.x + velocity.y * velocity.y + velocity.z * velocity.z);
	float springPart = min(1.0f, speed * (1.0f / 25.0f));
	float aligning = 0.0f;
	float load = 0.0f;
	float weight = m_body.m_mass * (9.81f * 0.5f);
	if (m_wheels[0].m_unk170)
	{
		aligning = -m_wheels[0].m_unk194.x;
		load = m_wheels[0].m_unk180;
	}
	if (m_wheels[1].m_unk170)
	{
		aligning -= m_wheels[1].m_unk194.x;
		load += m_wheels[1].m_unk180;
	}
	float slip = 0.0f;
	if (m_wheels[3].m_unk170)
		slip = m_wheels[3].m_unk1C8;
	if (m_wheels[2].m_unk170)
		slip += m_wheels[2].m_unk1C8;
	float offset = (m_wheelSuspension[1].m_length / m_wheelSuspension[1].m_maxLength
		- m_wheelSuspension[0].m_length / m_wheelSuspension[0].m_maxLength) * s_maxAligningForce;
	if (offset > 5000.0f)
		offset = 5000.0f;
	else if (offset < -5000.0f)
		offset = -5000.0f;
	aligning *= min(1.0f, speed * (1.0f / 3.0f));
	slip = fabsf(slip * 0.5f);
	if (slip > 5.0f)
		aligning *= max(0.0f, 1.0f - (slip - 5.0f) * (1.0f / 12.0f));
	int effect = 0;
	if (isSingle)
	{
		m_forceIndex++;
		if (m_forceIndex >= 8)
			m_forceIndex = 0;
		effect = s_forceOrder[m_forceIndex];
	}
	// a wheel with one effect at a time leaves after its own, the others get all four
	switch (effect)
	{
	case 0:
	{
		if (aligning > s_maxAligningForce)
			aligning = s_maxAligningForce;
		else if (aligning < -s_maxAligningForce)
			aligning = -s_maxAligningForce;
		aligning += m_hitForce;
		float magnitude = fabsf(aligning);
		if (magnitude > 10000.0f)
			magnitude = 10000.0f;
		controller->PlayConstantAt((int)magnitude, aligning < 0.0f ? 90 : 270);
		if (isSingle)
			return;
	}
	case 1:
	{
		offset += m_hitForce;
		if (offset > 10000.0f)
			offset = 10000.0f;
		else if (offset < -10000.0f)
			offset = -10000.0f;
		int strength = (int)(springPart * s_springForce);
		controller->PlaySpring((int)offset, strength, strength);
		if (isSingle)
			return;
	}
	case 2:
	{
		float damperPart = min(1.0f, speed * (1.0f / 15.0f));
		controller->PlayDamper((int)((1.0f - damperPart) * s_damperForce));
		if (isSingle)
			return;
	}
	case 3:
	{
		if (controller->IsPaused())
			return;
		int ground = 0;
		for (int i = 0; i < 4; i++)
		{
			if (m_wheels[i].m_unk170)
			{
				int wheelGround = 0;
				switch (g_scene->m_groundKinds[m_wheelSurfaces[i]].m_dynamics)
				{
				case 0:
					wheelGround = 1;
					break;
				case 1:
				case 2:
					wheelGround = 2;
					break;
				case 3:
				case 4:
					wheelGround = 0;
					break;
				case 5:
				case 6:
					wheelGround = 3;
					break;
				}
				if (wheelGround > ground)
					ground = wheelGround;
			}
		}
		float magnitude = min(2000.0f, load / weight * 2000.0f) * min(1.0f, speed * (1.0f / 20.0f));
		switch (ground)
		{
		case 0:
			controller->PlaySurface(FORCE_CONDITION2, 4000, 50);
			break;
		case 1:
			controller->StopSurfaces();
			break;
		case 2:
			controller->PlaySurface(FORCE_SINE, (int)magnitude, 50);
			break;
		case 3:
			controller->PlaySurface(FORCE_SQUARE, (int)magnitude, 50);
			break;
		}
	}
	}
}

// FUNCTION: FLATOUT 0x0041b990
// name: inferred - full brake while the member at +0x12A4 is set, inlined twice in 0x406cf0
void Car::SetBrake(float brake)
{
	if (m_unk12A4)
		m_brake = 1.0f;
	else
		m_brake = brake;
}

// FUNCTION: FLATOUT 0x0041b9c0
// name: inferred - callback that 0x41d6a0 stores at Car+0x2F0
void CollideCarBumpers(float time, void *object)
{
	((Car *)object)->CollideBumpers();
}

// FUNCTION: FLATOUT 0x0041b9d0
// name: inferred - callback that 0x41d6a0 stores at Car+0x2F8, counts the objects by their number at +0x174
void CountCarContact(RigidBody *body, void *object)
{
	Car *car = (Car *)object;
	unsigned int type = body->m_bonusType;
	if (type < 10 && car->m_player->m_unk328 == 1)
		car->m_unk0[type]++;
}

// FUNCTION: FLATOUT 0x00416a10
// name: inferred - a damaged suspension loses up to nine tenths of its damping, 0x416a60 and 0x416b60 call it for all wheels
void Car::UpdateDamping(int wheel)
{
	int axle = wheel >> 1;
	float damage = 1.0f - m_wheelSuspension[wheel].m_health;
	float factor = 1.0f - damage * 0.9f;
	float reboundDamp = m_axleSuspension[axle].m_reboundDamp * factor;
	float bumpDamp = m_axleSuspension[axle].m_bumpDamp * factor;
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
		for (i = 0; i < 2; i++)
			m_boxes[i] = m_startBoxes[i];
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

// FUNCTION: FLATOUT 0x00417bd0
// name: inferred - turns the axes of the wheels: the front ones by the steering and the camber, the rear ones by the camber or with their axle.
void Car::UpdateWheelAxes(float time)
{
	float camber0 = m_axleSuspension[0].m_camberAngle;
	float steering = m_steering;
	float health0 = m_wheels[0].m_unk178;
	float health1 = m_wheels[1].m_unk178;
	float camber1 = m_axleSuspension[0].m_camberAngle;
	float angle0 = ((health0 + 1.0f) * 0.5f) * steering - (1.0f - health0) * 0.25f;
	float angle1 = ((health1 + 1.0f) * 0.5f) * steering + (1.0f - health1) * 0.25f;
	if (IsNegative(steering))
	{
		angle0 *= m_unk78;
		angle1 *= m_unk74;
		camber0 += angle0 * m_axleSuspension[0].m_camberChangeOut;
		camber1 += angle1 * m_axleSuspension[0].m_camberChangeIn;
	}
	else
	{
		angle0 *= m_unk74;
		angle1 *= m_unk78;
		camber0 += angle0 * m_axleSuspension[0].m_camberChangeIn;
		camber1 += angle1 * m_axleSuspension[0].m_camberChangeOut;
	}
	float up0 = m_axleSuspension[0].m_unk40 - m_wheelSuspension[0].m_length;
	float up1 = m_axleSuspension[0].m_unk40 - m_wheelSuspension[1].m_length;
	if (IsNegative(up0))
		camber0 -= up0 * m_axleSuspension[0].m_camberChangeDown;
	else
		camber0 += up0 * m_axleSuspension[0].m_camberChangeUp;
	if (IsNegative(up1))
		camber1 -= up1 * m_axleSuspension[0].m_camberChangeDown;
	else
		camber1 += up1 * m_axleSuspension[0].m_camberChangeUp;

	float sine = cosf(angle0 - 1.57079637f);
	float cosine = cosf(angle0);
	m_wheels[0].m_matrix.m[2][0] = sine;
	m_wheels[0].m_matrix.m[2][1] = 0.0f;
	m_wheels[0].m_matrix.m[2][2] = cosine;
	float tilt = cosf(camber0 - 1.57079637f);
	m_wheels[0].m_matrix.m[1][1] = cosf(camber0);
	m_wheels[0].m_matrix.m[1][0] = tilt * cosine;
	m_wheels[0].m_matrix.m[1][2] = -(tilt * sine);
	SetCross(*(Vector3 *)m_wheels[0].m_matrix.m[0], *(Vector3 *)m_wheels[0].m_matrix.m[1], *(Vector3 *)m_wheels[0].m_matrix.m[2]);

	sine = cosf(angle1 - 1.57079637f);
	cosine = cosf(angle1);
	m_wheels[1].m_matrix.m[2][0] = sine;
	m_wheels[1].m_matrix.m[2][1] = 0.0f;
	m_wheels[1].m_matrix.m[2][2] = cosine;
	camber1 = -camber1;
	tilt = cosf(camber1 - 1.57079637f);
	m_wheels[1].m_matrix.m[1][1] = cosf(camber1);
	m_wheels[1].m_matrix.m[1][0] = tilt * cosine;
	m_wheels[1].m_matrix.m[1][2] = -(tilt * sine);
	SetCross(*(Vector3 *)m_wheels[1].m_matrix.m[0], *(Vector3 *)m_wheels[1].m_matrix.m[1], *(Vector3 *)m_wheels[1].m_matrix.m[2]);

	// 0x42b920 fills all members of the suspension except this one, it holds what was in the memory before
	if (m_axleSuspension[1].m_unk0 == 0)
	{
		// both wheels sit on one axle
		float roll = atanf((m_wheels[2].m_matrix.m[3][1] - m_wheels[3].m_matrix.m[3][1]) / (m_wheels[2].m_matrix.m[3][0] - m_wheels[3].m_matrix.m[3][0]));
		m_wheels[2].m_matrix.m[0][0] = cosf(roll - m_axleSuspension[1].m_camberAngle);
		m_wheels[2].m_matrix.m[0][1] = cosf(roll - m_axleSuspension[1].m_camberAngle - 1.57079637f);
		m_wheels[3].m_matrix.m[0][0] = cosf(roll + m_axleSuspension[1].m_camberAngle);
		m_wheels[3].m_matrix.m[0][1] = cosf(roll + m_axleSuspension[1].m_camberAngle - 1.57079637f);
		SetCross(*(Vector3 *)m_wheels[2].m_matrix.m[1], *(Vector3 *)m_wheels[2].m_matrix.m[2], *(Vector3 *)m_wheels[2].m_matrix.m[0]);
		SetCross(*(Vector3 *)m_wheels[3].m_matrix.m[1], *(Vector3 *)m_wheels[3].m_matrix.m[2], *(Vector3 *)m_wheels[3].m_matrix.m[0]);
		return;
	}

	float camber3 = m_axleSuspension[1].m_camberAngle;
	float camber2 = m_axleSuspension[1].m_camberAngle;
	float up3 = m_axleSuspension[1].m_unk40 - m_wheelSuspension[3].m_length;
	float up2 = m_axleSuspension[1].m_unk40 - m_wheelSuspension[2].m_length;
	if (IsNegative(up3))
		camber3 -= up3 * m_axleSuspension[1].m_camberChangeDown;
	else
		camber3 += up3 * m_axleSuspension[1].m_camberChangeUp;
	if (IsNegative(up2))
		camber2 -= up2 * m_axleSuspension[1].m_camberChangeDown;
	else
		camber2 += up2 * m_axleSuspension[1].m_camberChangeUp;
	m_wheels[3].m_matrix.m[2][0] = 0.0f;
	m_wheels[3].m_matrix.m[2][1] = 0.0f;
	m_wheels[3].m_matrix.m[2][2] = 1.0f;
	m_wheels[3].m_matrix.m[1][1] = cosf(camber3);
	m_wheels[3].m_matrix.m[1][0] = cosf(camber3 - 1.57079637f);
	m_wheels[3].m_matrix.m[1][2] = 0.0f;
	SetCross(*(Vector3 *)m_wheels[3].m_matrix.m[0], *(Vector3 *)m_wheels[3].m_matrix.m[1], *(Vector3 *)m_wheels[3].m_matrix.m[2]);
	camber2 = -camber2;
	m_wheels[2].m_matrix.m[2][0] = 0.0f;
	m_wheels[2].m_matrix.m[2][1] = 0.0f;
	m_wheels[2].m_matrix.m[2][2] = 1.0f;
	m_wheels[2].m_matrix.m[1][1] = cosf(camber2);
	m_wheels[2].m_matrix.m[1][0] = cosf(camber2 - 1.57079637f);
	m_wheels[2].m_matrix.m[1][2] = 0.0f;
	SetCross(*(Vector3 *)m_wheels[2].m_matrix.m[0], *(Vector3 *)m_wheels[2].m_matrix.m[1], *(Vector3 *)m_wheels[2].m_matrix.m[2]);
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
	UpdateWheelAxes(time);
}

// FUNCTION: FLATOUT 0x0041ee50
// name: inferred - calls the function that the copy protection registered, otherwise the plain one
int Unk41EE50(int a, int b)
{
	if (g_unk68FF94.m_object.IsRegistered())
	{
		ProtectedFunction function = g_unk68FF94.m_object.m_function;
		__int64 context = g_unk68FF94.m_object.m_context;
		Arguments41EE50 arguments(&a, &b);
		return function(context, (__int64)&arguments);
	}
	return Unk41F5F0(a, b);
}

// FUNCTION: FLATOUT 0x0041eec0
// name: inferred - calls the function that the copy protection registered, otherwise the plain one
int Unk41EEC0(int a, int b)
{
	if (g_unk690420.m_object.IsRegistered())
	{
		ProtectedFunction function = g_unk690420.m_object.m_function;
		__int64 context = g_unk690420.m_object.m_context;
		Arguments41EEC0 arguments(&a, &b);
		return function(context, (__int64)&arguments);
	}
	return Unk41F770(a, b);
}

static const unsigned int g_unk695304[4] = { 0xC306FA3B, 0x0B28733B, 0xA9E0D7BB, 0x92EFA0BB };	// 0x00695304
static const unsigned int g_unk695314[4] = { 0xDF8ABAFE, 0x13A433FE, 0xA148977E, 0xDEE3E07E };	// 0x00695314
// FUNCTION: FLATOUT 0x0041f6e0
// name: inferred - packs both arguments for the protection; the original reads ebp with inline assembly, see PackArguments
Arguments41EEC0::Arguments41EEC0(int *a, int *b)
{
	PackArguments(m_unk0, g_unk695304, g_unk695314, 0x18A04000, 0x18A04004, 0x18A04000, a, b);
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

// FUNCTION: FLATOUT 0x0042ee60
// name: inferred - searches water between the top of the car and the lower end of each wheel, the particles follow.
void Car::Unk42ee60()
{
	const RigidBody *body = &m_body;
	float top = m_body.m_box.m_halfSize.y + m_body.m_box.m_center.y;
	Vector3 direction;
	direction.x = -body->m_matrix.m[1][0];
	direction.y = -body->m_matrix.m[1][1];
	direction.z = -body->m_matrix.m[1][2];
	Ray ray;
	RayHit hit;
	const TrackCollision *track = g_scene->m_collision;
	for (int i = 0; i < 4; i++)
	{
		CarWheel *wheel = &m_wheels[i];
		Vector3 place = *(const Vector3 *)wheel->m_matrix.m[3];
		place.y = top;
		Vector3 start;
		TransformPoint(start, place, body->m_matrix);
		float length = top - (wheel->m_matrix.m[3][1] - wheel->m_radius);
		ray.m_length = length;
		ray.m_unk40 = 1.0f / length;
		if (track->CastRay(ray, start, 0, direction, &hit, 4, NULL))
			m_unk1D34->Unk4705c0(wheel, this);
	}
}

// FUNCTION: FLATOUT 0x0042efe0
// name: inferred - particles at the contacts of this update
void Car::Unk42efe0()
{
	const Scene *scene = g_scene;
	const Array<Contact> &contacts = *m_body.m_contacts;
	const Contact *strongest = NULL;
	const Contact *strongestWater = NULL;
	float strength = 0.0f;
	float waterStrength = 0.0f;
	for (const Contact *contact = contacts.m_begin; contact != contacts.m_end; contact++)
	{
		if (contact->m_strength > strength)
		{
			strength = contact->m_strength;
			strongest = contact;
		}
		if (scene->m_groundKinds[contact->m_unk2C].m_bodyEffect[0] && contact->m_strength > waterStrength)
		{
			waterStrength = contact->m_strength;
			strongestWater = contact;
		}
		if (contact->m_unk18.LengthSquared() > 2.0f)
		{
			if ((contact->m_otherBody && contact->m_otherBody->m_shape.m_category & 4) || scene->m_groundKinds[contact->m_unk2C].m_sparks)
				m_debris->AddSplinters(this, *contact);
		}
	}
	if (strongest)
		m_debris->AddImpact(this, *strongest);
	if (strongestWater)
		m_unk1D34->AddSplash(this, 0, *strongestWater);
}

float g_unk6B0454;	// 0x006b0454
float g_unk6B0458;	// 0x006b0458

// FUNCTION: FLATOUT 0x00418510
// name: inferred - first half of the update of a car: weight, resistance of the air and the drivetrain; with the second argument only the movement.
// The original has inline assembly for the place of the resistance and its torque, written in C++, stays OPEN
void Car::Unk418510(PhysicsWorld *world, bool a)
{
	m_acceleration = m_body.m_speed;
	if (!a)
	{
		if (m_recorderState)
		{
			m_recorder.Update(this, m_unk37BC);
			if (m_flags & 1)
				m_driverRecorder.Update(&m_ragdoll, m_unk37BC);
		}
		Unk413260();
	}
	float weight = m_unk1130 * -9.81f;
	int milliseconds = world->m_milliseconds;
	g_unk6B0458 = world->m_seconds;
	g_unk6B0454 = 1.0f / world->m_seconds;
	float time = milliseconds * 0.001f;
	m_unk12BC = time;
	m_unk12C0 = 1000.0f / milliseconds;
	if (!a && m_unk12B0 > 0.001f)
	{
		float nitro = m_performance.m_engine.m_nitro - time * m_unk12B0;
		if (nitro < 0.0f)
			nitro = 0.0f;
		m_performance.m_engine.m_nitro = nitro;
	}

	int numInAir = 0;
	if (!m_wheels[0].m_unk170)
		numInAir++;
	if (!m_wheels[1].m_unk170)
		numInAir++;
	if (!m_wheels[2].m_unk170)
		numInAir++;
	if (!m_wheels[3].m_unk170)
		numInAir++;
	if (numInAir == 4)
		weight *= 1.2f;
	RigidBody *body = &m_body;
	body->m_force += Vector3(0.0f, weight, 0.0f);

	Vector3 direction = m_body.m_speed;
	float speedSquared = direction.LengthSquared();
	// The product of the constants is the one in the exe to the last bit, how it was split into factors is not known
	body->m_force += *(const Vector3 *)m_body.m_matrix.m[1] * -(speedSquared * m_unk1130 * (9.81f * 0.12f * 0.001f));
	if (speedSquared > 1.0f)
	{
		direction *= 1.0f / sqrtf(speedSquared);
		float x = direction.Dot(*(const Vector3 *)m_body.m_matrix.m[0]);
		float y = direction.Dot(*(const Vector3 *)m_body.m_matrix.m[1]);
		float z = direction.Dot(*(const Vector3 *)m_body.m_matrix.m[2]);
		float drag = (z * m_aeroDrag.z * z + y * m_aeroDrag.y * y + x * m_aeroDrag.x * x) * (m_unk377C * 0.4f + 1.0f) * speedSquared;
		Vector3 place;
		TransformPoint(place, m_aeroDragPlace, body->m_matrix);
		direction *= -drag;
		AddForceAt(*body, direction, place);
	}
	Unk419b80();
	UpdateBrakes();
	Engine *engine = &m_performance.m_engine;
	engine->m_unkFC = engine->m_unk104 * m_throttle + engine->m_unk100;
	engine->CalculateTorque();
	for (int i = 0; i < 4; i++)
		m_wheels[i].CalculateTorque();
	Unk4189d0();
	m_performance.CalculateTorque();
}

// FUNCTION: FLATOUT 0x004189d0
// name: inferred - forces of the ground on the whole car: against sliding, the help for the steering, resistance and brake, then those that hold the
// rear, last the force of the engine. The values of the ground are the sums over the wheels that touch it.
// The original has inline assembly for the turned vectors and the cross products, written in C++, stays OPEN
void Car::Unk4189d0()
{
	int numWheels = 0;
	float slideControl = 0.0f;
	float underSteer = 0.0f;
	float slowDown = 0.0f;
	float grip = 1.0f;
	if (m_unk12B4 > 0.0f)
		grip = 1.0f - m_unk12B4 * 0.75f;
	if (m_wheels[0].m_unk170)
	{
		const TireDynamics *surface = m_wheels[0].m_surface;
		slideControl = surface->m_slideControl;
		underSteer = surface->m_underSteer;
		slowDown = surface->m_slowDown;
		numWheels = 1;
	}
	if (m_wheels[1].m_unk170)
	{
		const TireDynamics *surface = m_wheels[1].m_surface;
		slideControl += surface->m_slideControl;
		underSteer += surface->m_underSteer;
		slowDown += surface->m_slowDown;
		numWheels++;
	}
	float front = numWheels * 0.5f;
	float rear = 0.0f;
	if (m_wheels[2].m_unk170)
	{
		const TireDynamics *surface = m_wheels[2].m_surface;
		slideControl += surface->m_slideControl;
		underSteer += surface->m_underSteer;
		slowDown += surface->m_slowDown;
		numWheels++;
		rear = 0.5f;
	}
	if (m_wheels[3].m_unk170)
	{
		const TireDynamics *surface = m_wheels[3].m_surface;
		slideControl += surface->m_slideControl;
		underSteer += surface->m_underSteer;
		slowDown += surface->m_slowDown;
		numWheels++;
		rear += 0.5f;
	}
	float count = (float)numWheels;
	float onGround = count * 0.25f;
	float speed = m_body.m_speed.Length();
	if (numWheels != 0)
	{
		// against sliding to the side
		float x = m_body.m_matrix.m[0][0];
		float z = m_body.m_matrix.m[0][2];
		float lengthSquared = x * x + z * z;
		if (lengthSquared >= 0.001f)
		{
			Vector3 right = Vector3(x, 0.0f, z) * (1.0f / sqrtf(lengthSquared));
			float force = -(right.Dot(m_body.m_speed) * (slideControl / count) * m_mass) * onGround;
			m_body.m_force += right * force;
		}

		// above a certain speed the car turns as far as the steering wheel says
		float forwardSpeed = m_body.GetForwardSpeed();
		if (speed > m_steerBalanceFactor.x)
		{
			float turn = m_body.m_unk120.Dot(*(const Vector3 *)m_body.m_matrix.m[1]);
			float angle = m_steering * m_unk78;
			float part = 1.0f / (((underSteer / count) * m_steerBalanceRate.y + speed * m_steerBalanceRate.z) * speed + m_steerBalanceRate.x);
			if (part > 1.0f)
				part = 1.0f;
			Vector3 up = *(const Vector3 *)m_body.m_matrix.m[1];
			float faster = speed - m_steerBalanceFactor.x;
			float factor = (faster * m_steerBalanceFactor.z + m_steerBalanceFactor.y) * faster;
			float torque = factor * (part * angle * forwardSpeed - turn) * front * grip;
			m_body.AddTorque(up * (torque * m_unk12C0 * m_body.m_inertia.y));
		}
		m_body.m_force += m_body.m_speed * -((slowDown * m_mass) / count);
		if (m_brake > 0.05f && m_body.m_speed.LengthSquared() > 1.0f)
		{
			Vector3 direction = m_body.m_speed;
			direction *= 1.0f / direction.Length();
			m_body.m_force += direction * (m_brakePower * m_brake * onGround * m_mass * -9.81f);
		}
	}

	// speed to the side at the front and the rear axle
	RigidBody &body = m_body;
	Vector3 frontPlace(0.0f, 0.0f, m_wheels[0].m_unk130.z);
	Vector3 rearPlace(0.0f, 0.0f, m_wheels[3].m_unk130.z);
	Vector3 frontAxis;
	Rotate(frontAxis, *(const Vector3 *)m_wheels[0].m_matrix.m[0], body.m_matrix);
	Vector3 rearAxis;
	Rotate(rearAxis, *(const Vector3 *)m_wheels[3].m_matrix.m[0], body.m_matrix);
	Vector3 arm;
	Vector3 placeSpeed;
	GetRelSpeedAt(placeSpeed, body, frontPlace);
	float frontSlide = placeSpeed.Dot(frontAxis);
	GetRelSpeedAt(placeSpeed, body, rearPlace);
	float rearSlide = placeSpeed.Dot(rearAxis);
	if (speed > m_steerBalanceFactor.x)
	{
		float faster = speed - m_steerBalanceFactor.x;
		float factor = (faster * m_steerBalanceFactor.z + m_steerBalanceFactor.y) * faster;
		if ((*(const int *)&rearSlide ^ *(const int *)&frontSlide) >= 0)
		{
			// both to the same side, the rear faster than the front
			if (fabsf(frontSlide) < fabsf(rearSlide))
			{
				Vector3 localForce(-((rearSlide - frontSlide) * m_mass * factor * onGround * grip), 0.0f, 0.0f);
				Vector3 localPlace(0.0f, 0.0f, m_wheels[3].m_unk130.z);
				Vector3 force;
				Rotate(force, localForce, body.m_matrix);
				Vector3 place;
				Rotate(place, localPlace, body.m_matrix);
				body.m_force += force;
				Vector3 torque;
				SetCross(torque, place, force);
				body.AddTorque(torque);
			}
		}
		else
		{
			Vector3 localForce(-(factor * m_mass * rearSlide * onGround * grip * 1.2f), 0.0f, 0.0f);
			Vector3 localPlace(0.0f, 0.0f, m_wheels[3].m_unk130.z);
			Vector3 force;
			Rotate(force, localForce, body.m_matrix);
			Vector3 place;
			Rotate(place, localPlace, body.m_matrix);
			body.m_force += force;
			Vector3 torque;
			SetCross(torque, place, force);
			body.AddTorque(torque);
		}
	}

	// force of the engine
	Engine &engine = m_performance.m_engine;
	float boost = (1.0f - (1.0f - engine.m_health) * 0.4f) * engine.m_turbo + m_unk37A0 + m_unk12A0;
	if (boost < 0.0f)
		boost = 0.0f;
	float power = engine.GetEngineSpeed(engine.m_rpm) * m_performance.m_unk25C * boost;
	if (engine.m_nitro > 0.001f)
		power += m_unk12B0 * engine.m_nitroAcceleration;
	float force = m_throttle * m_body.m_mass * power * rear;
	if (m_performance.m_gearbox.m_gear == -1)
		force = -force;
	force *= 9.81f;
	body.m_force += *(const Vector3 *)m_body.m_matrix.m[2] * force;
}

// FUNCTION: FLATOUT 0x00419b80
// name: inferred - forces of the springs, dampers and roll bars on the body, a wheel in the air only pulls with its weight.
// The exe turns the second row of the matrix of the wheel into the world and never reads the result, the inline assembly keeps it there
void Car::Unk419b80()
{
	float front = (m_wheelSuspension[1].m_length - m_wheelSuspension[0].m_length) * m_axleSuspension[0].m_rollBarStiffness;
	float rear = (m_wheelSuspension[2].m_length - m_wheelSuspension[3].m_length) * m_axleSuspension[1].m_rollBarStiffness;
	float rollForces[4];
	rollForces[0] = front;
	rollForces[1] = -front;
	rollForces[3] = rear;
	rollForces[2] = -rear;
	for (int i = 0; i < 4; i++)
	{
		CarWheel &wheel = m_wheels[i];
		const WheelSuspension &suspension = m_wheelSuspension[i];
		if (wheel.m_unk170)
		{
			float length = suspension.m_length;
			float force = (suspension.m_restLength - length) * suspension.m_springRate;
			if (length < suspension.m_bumperStart)
				force += (suspension.m_bumperStart - length) * suspension.m_bumperConst;
			float speed = suspension.m_springSpeed;
			float damp;
			if (speed < 0.0f)
			{
				damp = speed * suspension.m_reboundDamp;
				float limit = m_unk12C0 * wheel.m_mass * speed;
				if (damp < limit)
					damp = limit;
			}
			else
			{
				damp = speed * suspension.m_bumpDamp;
				float limit = m_unk12C0 * wheel.m_mass * speed;
				if (damp > limit)
					damp = limit;
			}
			force += damp;
			force += rollForces[i];
			if (IsNegative(force))
				force = 0.0f;
			Vector3 axis;
			Rotate(axis, *(const Vector3 *)wheel.m_matrix.m[1], m_body.m_matrix);
			Vector3 push = *(const Vector3 *)m_body.m_matrix.m[1] * force;
			Vector3 place(wheel.m_matrix.m[3][0], 0.0f, wheel.m_matrix.m[3][2]);
			Vector3 position;
			TransformPoint(position, place, m_body.m_matrix);
			AddForceAt(m_body, push, position);
			wheel.m_unk180 = wheel.m_mass * 9.81f + force;
		}
		else
		{
			wheel.m_unk180 = 0.0f;
			Vector3 weight(0.0f, wheel.m_mass * -9.81f, 0.0f);
			Vector3 position;
			TransformPoint(position, *(const Vector3 *)wheel.m_matrix.m[3], m_body.m_matrix);
			AddForceAt(m_body, weight, position);
		}
	}
}

// FUNCTION: FLATOUT 0x0041a040
// name: inferred - searches the ground below each wheel and moves the wheel with its spring, a spring that is pushed in to the end gets damage.
// The original has inline assembly for the places of the wheels, written in C++, stays OPEN
void Car::Unk41a040()
{
	Scene *scene = g_scene;
	TrackCollision *track = scene->m_collision;
	float weight = -(m_axleTires[0].m_mass * m_body.m_matrix.m[1][1] * 9.81f);
	RigidBody *body = &m_body;
	m_unk4FF8.Unk4adb40(body, track, 1.0f, 1);
	CollisionQuery query;
	const TrackTriangle *triangles[64];
	TrackHit hit;
	Segment line;
	CenterBox box;
	for (int i = 0; i < 4; i++)
	{
		CarWheel &wheel = m_wheels[i];
		WheelSuspension &suspension = m_wheelSuspension[i];
		float radius = m_axleTires[0].m_radius;
		float longest = suspension.m_maxLength + radius;
		float distance = longest + 1.0f;
		Vector3 place = wheel.m_unk130;
		place.y += 0.05f;
		TransformPoint(line.m_start, place, body->m_matrix);
		line.m_direction = *(const Vector3 *)body->m_matrix.m[1] * -distance;
		Vector3 low;
		Vector3 high;
		SetSphere(low, high, line.m_start, 0.06f);
		AddSphere(low, high, line.m_direction + line.m_start, 0.06f);
		SetLimits(box, low, high);
		bool isInAir = true;
		float fraction = 1.0f;
		int count = query.FindTriangles(track, m_unk4FF8.m_nodes, box, triangles, scene->m_surfaces, 1, 64);
		if (count && track->SweepSphere(&hit, line, 0.05f, triangles, count, &fraction, true))
			isInAir = false;

		float length = fraction * distance;
		float depth = length + 0.05f - place.y;
		if (depth < 0.0f)
			depth = 0.0f;
		wheel.m_unk144 = depth;
		if (length >= longest)
		{
			wheel.m_unk170 = 0;
			length = longest;
		}
		else
			wheel.m_unk170 = 1;
		length -= radius;
		if (length < 0.0f)
			length = 0.0f;

		float y = wheel.m_matrix.m[3][1];
		float speed = suspension.m_springSpeed;
		float damp;
		if (speed < 0.0f)
			damp = suspension.m_reboundDamp;
		else
			damp = suspension.m_bumpDamp;
		float force = (suspension.m_restLength - suspension.m_length) * suspension.m_springRate;
		if (suspension.m_length < suspension.m_bumperStart)
			force += (suspension.m_bumperStart - suspension.m_length) * suspension.m_bumperConst;
		float inverseMass = 1.0f / wheel.m_mass;
		float acceleration = (weight - force) * inverseMass;
		float change = acceleration * m_unk12BC;
		float newSpeed = (change + speed) / (inverseMass * damp * m_unk12BC + 1.0f);
		float newY = (change * 0.5f + speed) * m_unk12BC + y;
		float ground = wheel.m_unk130.y - length;
		float groundSpeed = (ground - y) * m_unk12C0;
		suspension.m_bumperDepth = 0.0f;
		if (!(ground < newY) && !isInAir)
		{
			if (wheel.m_unk130.y - suspension.m_minLength < ground)
			{
				AddSpecialSound(3, &m_body, groundSpeed);
				suspension.m_bumperDepth = ground - (wheel.m_unk130.y - suspension.m_minLength);
				newY = wheel.m_unk130.y - suspension.m_minLength;
				groundSpeed = (suspension.m_length - suspension.m_minLength) * m_unk12C0;
				float hitSpeed = m_body.m_speed.Dot(*(const Vector3 *)m_body.m_matrix.m[1]) + 1.5f;
				if (hitSpeed < 0.0f)
				{
					float health = suspension.m_health - hitSpeed * -0.01f;
					if (health < 0.0f)
						health = 0.0f;
					suspension.m_health = health;
				}
			}
			else
				newY = ground;
		}
		else
		{
			float highest = wheel.m_unk130.y - suspension.m_minLength;
			if (newY > highest)
			{
				wheel.m_unk170 = 0;
				groundSpeed = newSpeed * 0.7f;
				newY = highest;
			}
			else
			{
				groundSpeed = newSpeed;
				if (newY < ground)
					newY = ground;
				wheel.m_unk170 = 0;
			}
		}
		suspension.m_springSpeed = groundSpeed;
		suspension.m_length = wheel.m_unk130.y - newY;
		wheel.m_matrix.m[3][1] = newY;
		if (wheel.m_unk170)
		{
			m_groundNormals[i] = hit.m_unk18;
			m_groundPoints[i] = hit.m_position;
			m_wheelSurfaces[i] = hit.m_surface;
			wheel.m_unk188 = hit.m_normal;
			wheel.m_surface = &m_tireDynamics[g_scene->m_groundKinds[hit.m_surface].m_dynamics];
		}
	}
}

// FUNCTION: FLATOUT 0x0041a7a0
// name: inferred - finds the ground below each wheel with a small sphere where the tire touches it, for a car whose movement comes from another machine.
// The original has inline assembly for the places of the wheels, written in C++, stays OPEN
void Car::Unk41a7a0()
{
	RigidBody *body = &m_body;
	m_world->Move(body);
	Scene *scene = g_scene;
	TrackCollision *track = scene->m_collision;
	m_unk4FF8.Unk4adb40(body, track, 1.0f, 1);
	float height = 0.05f - m_axleTires[0].m_radius;
	Vector3 offset = *(const Vector3 *)body->m_matrix.m[1] * height;
	CollisionQuery query;
	const TrackTriangle *triangles[64];
	TrackHit hit;
	CenterBox box;
	for (int i = 0; i < 4; i++)
	{
		CarWheel &wheel = m_wheels[i];
		Vector3 place;
		TransformPoint(place, *(const Vector3 *)wheel.m_matrix.m[3], body->m_matrix);
		place += offset;
		box.m_center = place;
		box.m_halfSize = Vector3(0.065f, 0.065f, 0.065f);
		int isOnGround = 0;
		int count = query.FindTriangles(track, m_unk4FF8.m_nodes, box, triangles, scene->m_surfaces, 1, 64);
		if (count && track->TestSphere(&hit, place, 0.065f, triangles, count, true))
			isOnGround = 1;
		wheel.m_unk170 = isOnGround;
		if (isOnGround)
		{
			m_groundNormals[i] = hit.m_unk18;
			m_groundPoints[i] = hit.m_position;
			m_wheelSurfaces[i] = hit.m_surface;
			wheel.m_unk188 = hit.m_normal;
			wheel.m_surface = &m_tireDynamics[g_scene->m_groundKinds[hit.m_surface].m_dynamics];
		}
	}
}

// FUNCTION: FLATOUT 0x0041ab90
// name: inferred - puts the car on a start place, stops everything that moves, lowers it to the ground and lets the springs come to rest in 100 steps.
// The original has inline assembly for the places of the wheels, written in C++, stays OPEN
void Car::Unk41ab90(const Vector3 &position, const Matrix &matrix)
{
	if (m_recorderState == RECORDER_RECORD)
		m_unk1E38 = 1;
	m_ragdoll.SetSimulated(0);
	Scene *scene = g_scene;
	TrackCollision *track = scene->m_collision;
	m_unk37AC = 0;
	m_resetReason = RESETREASON_NONE;
	m_resetTime = 0.0f;
	m_unk3790 = 0;
	m_unk3798 = 0;
	m_unk12C4.Clear();
	m_unk12A4 = false;
	m_throttle = 0.0f;
	m_brake = 0.0f;
	m_unk12B0 = 0.0f;
	m_unk12B4 = 0.0f;
	m_steering = 0.0f;
	m_performance.Reset();
	DrivetrainPart *engine = &m_performance.m_engine;
	engine->Reset();
	m_unk12F4.Clear();
	m_unk1300.Clear();
	m_unk2764 = 0.0f;
	m_unk2768.Clear();
	m_unk2774.Clear();

	if (m_unk1D34)
		m_unk1D34->Reset();
	if (m_unk1D38)
		m_unk1D38->Reset();
	if (m_debris)
	{
		m_debris->m_car = this;
		m_debris->ParticleSystem::Reset();
		m_debris->m_particles.m_count = 0;
		m_debris->m_unk64.m_count = 0;
		m_debris->m_position.Clear();
	}
	ParticleSystem *dirt = &m_dirt;
	dirt->Reset();
	m_exhaustSmoke.m_car = this;
	m_exhaustSmoke.ParticleSystem::Reset();
	m_exhaustSmoke.m_particles.m_count = 0;
	m_exhaustSmoke.m_fires.m_count = 0;
	m_exhaustSmoke.m_position.Clear();
	m_exhaustSmoke.m_unk7C = 0;
	int i;
	for (i = 0; i < 4; i++)
	{
		DrivetrainPart *wheel = &m_wheels[i];
		wheel->Reset();
		m_wheelSuspension[i].m_bumperDepth = 0.0f;
	}

	RigidBody *body = &m_body;
	Vector3 place = position + *(const Vector3 *)matrix.m[1];
	body->SetMatrix(matrix);
	body->SetPosition(place);

	// the wheel that is nearest to the ground says how far the car goes down
	CollisionQuery query;
	const TrackTriangle *triangles[64];
	TrackHit hit;
	Segment line;
	CenterBox box;
	Vector3 low;
	Vector3 high;
	float shortest = 30.0f;
	float height = 0.0f;
	for (i = 0; i < 4; i++)
	{
		Vector3 wheelPlace = m_wheels[i].m_unk130;
		wheelPlace.y += 0.05f;
		TransformPoint(line.m_start, wheelPlace, body->m_matrix);
		line.m_direction = *(const Vector3 *)body->m_matrix.m[1] * -15.0f;
		SetSphere(low, high, line.m_start, 0.06f);
		AddSphere(low, high, line.m_direction + line.m_start, 0.06f);
		SetLimits(box, low, high);
		float fraction = 1.0f;
		int count = query.FindTriangles(track, NULL, box, triangles, scene->m_surfaces, 1, 64);
		if (count)
			track->SweepSphere(&hit, line, 0.05f, triangles, count, &fraction, true);
		if (fraction < shortest)
		{
			shortest = fraction;
			if (i < 2)
				height = fraction * 15.0f - m_axleSuspension[0].m_unk40;
			else
				height = fraction * 15.0f - m_axleSuspension[1].m_unk40;
		}
	}
	height -= m_axleTires[0].m_radius;
	Vector3 offset = *(const Vector3 *)body->m_matrix.m[1] * height;
	body->SetPosition(*(const Vector3 *)body->m_matrix.m[3] - offset);

	float radius = m_axleTires[0].m_radius;
	for (i = 0; i < 4; i++)
	{
		CarWheel &wheel = m_wheels[i];
		WheelSuspension &suspension = m_wheelSuspension[i];
		float longest = suspension.m_maxLength + radius;
		float distance = longest + 1.0f;
		Vector3 wheelPlace = wheel.m_unk130;
		wheelPlace.y += 0.05f;
		TransformPoint(line.m_start, wheelPlace, body->m_matrix);
		line.m_direction = *(const Vector3 *)body->m_matrix.m[1] * -distance;
		SetSphere(low, high, line.m_start, 0.06f);
		AddSphere(low, high, line.m_direction + line.m_start, 0.06f);
		SetLimits(box, low, high);
		float fraction = 1.0f;
		int count = query.FindTriangles(track, NULL, box, triangles, scene->m_surfaces, 1, 64);
		if (count)
			track->SweepSphere(&hit, line, 0.05f, triangles, count, &fraction, true);

		float length = fraction * distance;
		float depth = length + 0.05f - wheelPlace.y;
		if (depth < 0.0f)
			depth = 0.0f;
		wheel.m_unk144 = depth;
		if (length > longest)
		{
			wheel.m_unk170 = 0;
			length = longest - radius;
		}
		else
		{
			length -= radius;
			wheel.m_unk170 = 1;
			if (length < 0.0f)
				length = 0.0f;
		}
		float y = wheel.m_unk130.y - length;
		float highest = wheel.m_unk130.y - suspension.m_minLength;
		if (y > highest)
			y = highest;
		suspension.m_springSpeed = 0.0f;
		suspension.m_length = wheel.m_unk130.y - y;
		wheel.m_unk158 = 0.0f;
		wheel.m_brakeTorque = 0.0f;
		wheel.m_unk160 = 0.0f;
		wheel.m_unk164 = 0.0f;
		m_wheelSurfaces[i] = 0;
		m_skidMarks[i].End();
		wheel.m_matrix.m[3][1] = y;
		if (wheel.m_unk170)
		{
			m_groundNormals[i] = hit.m_unk18;
			m_groundPoints[i] = hit.m_position;
			m_wheelSurfaces[i] = hit.m_surface;
			wheel.m_unk188 = hit.m_normal;
			wheel.m_surface = &m_tireDynamics[scene->m_groundKinds[hit.m_surface].m_dynamics];
		}
	}

	// the springs and the parts come to rest
	body->ClearMotion();
	PhysicsWorld *world = scene->m_physics;
	m_unk12BC = 0.01f;
	m_unk12C0 = 100.0f;
	world->SetTimeStep(10);
	m_unk4FF8.Clear();
	world->Move(body);
	m_unk4FF8.Unk4adb40(body, track, 1.0f, 1);
	int count = m_parts.GetCount();
	for (i = 0; i < count; i++)
		m_parts[i]->Reset();
	for (int step = 0; step < 100; step++)
	{
		Unk418510(world, true);
		body->Unk4aba80(0.01f);
		world->Move(body);
		Unk419920(world, true);
	}
	body->ClearMotion();
	world->Move(body);
	count = m_parts.GetCount();
	for (i = 0; i < count; i++)
		m_parts[i]->Reset();
	for (i = 0; i < 4; i++)
	{
		DrivetrainPart *wheel = &m_wheels[i];
		wheel->Reset();
	}
	engine->Reset();
	world->SetTimeStep(10);
	g_raceScreens->ResetCameras(&body->m_matrix);
}

// FUNCTION: FLATOUT 0x00419920
// name: inferred - whole update of a car, 0x448f70 calls it; with the second argument only the movement
void Car::Unk419920(PhysicsWorld *world, bool a)
{
	float time = m_unk12BC;
	int milliseconds = world->m_milliseconds;
	m_rootNode->m_matrix = m_body.m_matrix;
	m_rootNode->m_worldMatrix = m_rootNode->m_matrix;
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
		UpdateWheelAxes(time);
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
	UpdateWheelAxes(time);
	if (!m_unk37CC)
	{
		Unk42ed00();
		Unk42f190();
		Unk42efe0();
		Unk42f100();
	}
	if (m_player->m_unk320 && m_recorderState != RECORDER_PLAY)
		CheckReset(time);
	for (int k = 0; k < m_parts.GetCount(); k++)
		m_parts[k]->Unk20(m_world, m_world->m_seconds);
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

static const float s_skidMarkHeight = 0.015f;	// 0x00659860, name: inferred

// FUNCTION: FLATOUT 0x0042f190
// name: inferred - a wheel that slides or spins leaves marks on the ground, the front wheels only fewer when they slide sideways alone.
// The original has inline assembly for the place of the mark, written in C++, stays OPEN
void Car::Unk42f190()
{
	for (int i = 0; i < 4; i++)
	{
		CarWheel &wheel = m_wheels[i];
		int kind = g_scene->m_groundKinds[m_wheelSurfaces[i]].m_skidMark;
		if (wheel.m_unk170 && kind)
		{
			Vector3 point;
			TransformPoint(point, *(const Vector3 *)wheel.m_matrix.m[3], m_rootNode->m_matrix);
			point += m_groundNormals[i] * (s_skidMarkHeight - m_axleTires[i >> 1].m_radius);
			const float *values = g_scene->m_unkCA4[kind - 1];
			float slide = fabsf(wheel.m_unk1C4);
			if (i < 2 && fabsf(wheel.m_unk1C0) < 0.8f)
				slide *= 0.4f;
			float spin = fabsf(wheel.m_unk1C8);
			if (slide <= values[1] && spin <= values[3])
				m_skidMarks[i].End();
			else
			{
				float strength = (slide - values[1]) * values[2];
				float spinStrength = (spin - values[3]) * values[4];
				strength = strength > spinStrength ? strength : spinStrength;
				if (strength > 1.0f)
					strength = 1.0f;
				m_skidMarks[i].Unk4c1f50(&point, m_groundNormals[i], m_rootNode->m_matrix, strength, values[0], kind - 1);
			}
		}
		else
			m_skidMarks[i].End();
	}
}

// FUNCTION: FLATOUT 0x0041aad0
// name: inferred - shares the torque of the brakes between the wheels, damaged ones brake less
void Car::UpdateBrakes()
{
	float torque = m_brake * m_brakeTorque * 0.5f;
	float front = torque * m_unk70;
	m_wheels[0].m_brakeTorque = (1.0f - (1.0f - m_wheels[0].m_brakeHealth) * 0.5f) * front;
	m_wheels[1].m_brakeTorque = (1.0f - (1.0f - m_wheels[1].m_brakeHealth) * 0.5f) * front;
	float rear = (1.0f - m_unk70) * torque;
	float handBrake = m_unk12B4 * m_handBrakeTorque * 0.5f;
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
	TextureManager *textures = GetTextureManager();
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
	for (int i = 4; i != 0; i--)
	{
		window->m_brokenTexture = damagedWindows;
		window++;
	}
	m_shadowMaterial.m_texture = textures->Load("shadow.tga", 2, 0x46);
	m_shadowMaterial.m_unk14 = 6;
	m_shadowMaterial.m_flags = 0x4E;
	m_shadowMaterial.m_unk18 = 1;
	m_shadowMaterial.m_shader = g_renderDevice->GetShader(15);
}

// FUNCTION: FLATOUT 0x0041e910
// name: inferred - see Player::Unk8. The numbers of both loops are encoded
void Car::Reset()
{
	// 0 to 4 in steps of 1
	for (ProtectedInt4202E0 i(0x633CB0BC); i < ProtectedInt4202E0(0xE17C10B0); i.Increment())
		m_skidMarks[i.Decode()].Clear();
	m_unk37BC = 0;
	m_unk12A0 = 0.0f;
	m_forceTime = 0;
	m_hitTime = 0;
	m_hitStrength = 0.0f;
	m_hitNormal.Clear();
	m_unk37A8 = m_unk505C = -99999;
	m_hitForce = 0.0f;
	m_hitForceFading = 0.0f;
	m_unk37E8 = 0.0f;
	m_unk3790 = 0;
	m_unk3798 = 0;
	m_unk37A0 = 0.0f;
	m_unk1E34 = 0;
	m_unk1E38 = 0;
	m_unk1E3C = 0;
	m_unk4FEC.Clear();
	m_unk37A4 = NULL;
	// 0 to 8 in steps of 1
	for (ProtectedInt41FFE0 i(0, PROTECTED_PLAIN, 0); i < ProtectedInt41FFE0(0, PROTECTED_ENCODED, 0x2F89C283); i.Increment())
	{
		m_hits[i.Decode()].m_nitro = 0.0f;
		m_hits[i.Decode()].m_time = -1000;
	}
	memset(m_unk0, 0, sizeof(m_unk0));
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

// FUNCTION: FLATOUT 0x0041e540
// name: inferred - the light of the track for the materials, skid marks, particles and shadows of the car
void Car::Unk41e540(RaceTrack *track)
{
	Scene *scene = g_scene;
	m_track = track;
	SetReflection((int)scene->m_unk0, scene->m_unk4);
	if (((GameApplication *)g_application)->m_unk38)
	{
		for (int i = 0; i < (int)m_unk36B4.GetCount(); i++)
		{
			Material *material = m_unk36B4[i];
			material->m_flags |= 0x30;
			material->m_unk4 = (int)scene->m_unk4;
		}
	}
	const Vector4 &color = scene->m_skidMarkColor;
	int alpha = (int)(color.w * 255.0f);
	int red = (int)(color.x * 255.0f);
	int green = (int)(color.y * 255.0f);
	int blue = (int)(color.z * 255.0f);
	SkidMarks *marks = m_skidMarks;
	for (int i = 0; i < 4; i++, marks++)
	{
		marks->m_color.m_alpha = alpha;
		marks->m_color.m_red = red;
		marks->m_color.m_green = green;
		marks->m_color.m_blue = blue;
		marks->m_unk30C = color.w;
		DrawSkidMarksLater(marks);
	}
	if (m_unk1D34)
		m_unk1D34->SetColor(scene->m_unkD60);
	if (m_unk1D38)
		m_unk1D38->SetColor(scene->m_unkD60);
	if (m_debris)
		m_debris->SetColor(scene->m_unkD60);
	m_dirt.SetColor(scene->m_unkD60);
	m_exhaustSmoke.SetColor(scene->m_unkD60);
	if (m_shadow)
	{
		m_shadow->m_light = scene->m_lightMatrix;
		m_shadow->m_simpleCall.m_material = &m_shadowMaterial;
	}
	if (m_driverShadow)
		m_driverShadow->m_light = scene->m_lightMatrix;
	m_ragdoll.SetReflection(track);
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
			Normalize(axis);
			((PackedDirection *)bytes)->Pack(axis);
			SET_BITS(bytes, 24, 16, LIMIT_TO_BITS(RANGE_TO_UNIT(rotation.w, -1.0f, 1.0f) * 65535.0f, 65535.0f))
			state->m_brake = (unsigned char)LIMIT_TO_BITS(m_releaseStrength * 255.0f, 255.0f);
			SET_BITS(state->m_speed, 0, 14, LIMIT_TO_BITS(RANGE_TO_UNIT(m_releaseSpeed.x, -100.0f, 100.0f) * 16383.0f, 16383.0f))
			SET_BITS(state->m_speed, 14, 12, LIMIT_TO_BITS(RANGE_TO_UNIT(m_releaseSpeed.y, -100.0f, 100.0f) * 4095.0f, 4095.0f))
			SET_BITS(state->m_speed, 26, 14, LIMIT_TO_BITS(RANGE_TO_UNIT(m_releaseSpeed.z, -100.0f, 100.0f) * 16383.0f, 16383.0f))
			SET_BITS(state->m_angularSpeed, 0, 14, LIMIT_TO_BITS(RANGE_TO_UNIT(m_releaseDirection.x, -20.0f, 20.0f) * 16383.0f, 16383.0f))
			SET_BITS(state->m_angularSpeed, 14, 12, LIMIT_TO_BITS(RANGE_TO_UNIT(m_releaseDirection.y, -20.0f, 20.0f) * 4095.0f, 4095.0f))
			SET_BITS(state->m_angularSpeed, 26, 14, LIMIT_TO_BITS(RANGE_TO_UNIT(m_releaseDirection.z, -20.0f, 20.0f) * 16383.0f, 16383.0f))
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
			Normalize(axis);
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
		float w = BitsToUnit<16>(GetBits<24, 16>(state->m_rotation));
		w = w * 2.0f - 1.0f;
		float scale = sqrtf(1.0f - w * w);
		rotation.x = axis.x * scale;
		rotation.y = axis.y * scale;
		rotation.z = axis.z * scale;
		rotation.w = w;
		m_releaseMatrix.SetFromQuaternion(rotation);
		m_releaseStrength = UnpackUnit(state->m_brake);
		Vector3 speed;
		speed.z = BitsToUnit<14>(GetBits<26, 14>(state->m_speed));
		speed.y = BitsToUnit<12>(GetBits<14, 12>(state->m_speed));
		speed.x = BitsToUnit<14>(GetBits<0, 14>(state->m_speed));
		speed.x = UnitToRange(speed.x, -100.0f, 100.0f);
		speed.y = UnitToRange(speed.y, -100.0f, 100.0f);
		speed.z = UnitToRange(speed.z, -100.0f, 100.0f);
		m_releaseSpeed = speed;
		Vector3 angularSpeed;
		angularSpeed.z = BitsToUnit<14>(GetBits<26, 14>(state->m_angularSpeed));
		angularSpeed.y = BitsToUnit<12>(GetBits<14, 12>(state->m_angularSpeed));
		angularSpeed.x = BitsToUnit<14>(GetBits<0, 14>(state->m_angularSpeed));
		angularSpeed.x = UnitToRange(angularSpeed.x, -20.0f, 20.0f);
		angularSpeed.y = UnitToRange(angularSpeed.y, -20.0f, 20.0f);
		angularSpeed.z = UnitToRange(angularSpeed.z, -20.0f, 20.0f);
		m_releaseDirection = angularSpeed;
		Vector3 position;
		position.z = BitsToUnit<24>(GetBits<40, 24>(state->m_position));
		position.y = BitsToUnit<16>(GetBits<24, 16>(state->m_position));
		position.x = BitsToUnit<24>(GetBits<0, 24>(state->m_position));
		position.x = UnitToRange(position.x, -1000.0f, 1000.0f);
		position.y = UnitToRange(position.y, -100.0f, 100.0f);
		position.z = UnitToRange(position.z, -1000.0f, 1000.0f);
		m_releasePosition = position;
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
		Vector3 angularSpeed;
		angularSpeed.z = BitsToUnit<14>(GetBits<26, 14>(state->m_angularSpeed));
		angularSpeed.y = BitsToUnit<12>(GetBits<14, 12>(state->m_angularSpeed));
		angularSpeed.x = BitsToUnit<14>(GetBits<0, 14>(state->m_angularSpeed));
		angularSpeed.x = UnitToRange(angularSpeed.x, -20.0f, 20.0f);
		angularSpeed.y = UnitToRange(angularSpeed.y, -20.0f, 20.0f);
		angularSpeed.z = UnitToRange(angularSpeed.z, -20.0f, 20.0f);
		m_body.m_unk120 = angularSpeed;
		Vector3 speed;
		speed.z = BitsToUnit<14>(GetBits<26, 14>(state->m_speed));
		speed.y = BitsToUnit<12>(GetBits<14, 12>(state->m_speed));
		speed.x = BitsToUnit<14>(GetBits<0, 14>(state->m_speed));
		speed.x = UnitToRange(speed.x, -100.0f, 100.0f);
		speed.y = UnitToRange(speed.y, -100.0f, 100.0f);
		speed.z = UnitToRange(speed.z, -100.0f, 100.0f);
		m_body.m_speed = speed;
		Quaternion rotation;
		Vector3 axis;
		((const PackedDirection *)state->m_rotation)->Unpack(axis);
		float w = BitsToUnit<16>(GetBits<24, 16>(state->m_rotation));
		w = w * 2.0f - 1.0f;
		float scale = sqrtf(1.0f - w * w);
		rotation.x = axis.x * scale;
		rotation.y = axis.y * scale;
		rotation.z = axis.z * scale;
		rotation.w = w;
		m_body.SetRotation(rotation);
		Vector3 position;
		position.z = BitsToUnit<24>(GetBits<40, 24>(state->m_position));
		position.y = BitsToUnit<16>(GetBits<24, 16>(state->m_position));
		position.x = BitsToUnit<24>(GetBits<0, 24>(state->m_position));
		position.x = UnitToRange(position.x, -1000.0f, 1000.0f);
		position.y = UnitToRange(position.y, -100.0f, 100.0f);
		position.z = UnitToRange(position.z, -1000.0f, 1000.0f);
		m_body.SetPosition(position);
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
			m_wheels[i].m_angularVelocity = UnpackRange<0, 8>(&state->m_wheelSpeeds[i], -256.0f, 256.0f);
		m_wheelSuspension[i].m_springSpeed = UnpackRange<0, 8>(&state->m_springSpeeds[i], -10.0f, 10.0f);
		m_wheelSuspension[i].m_length = m_wheels[i].m_unk130.y - m_wheels[i].m_matrix.m[3][1];
	}
	m_performance.m_differential.m_angularVelocity = UnpackRange<0, 16>(state->m_differentialSpeed, -450.0f, 450.0f);
	m_wheels[3].m_angularVelocity = UnpackRange<0, 16>(state->m_differentialSpeed, -450.0f, 450.0f);
	m_wheels[2].m_angularVelocity = UnpackRange<0, 16>(state->m_differentialSpeed, -450.0f, 450.0f);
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
	int numForbidden = 0;
	int numWheels = 0;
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
	ActiveNodes *nodes = &g_scene->m_nodes;
	if (active)
	{
		AddToWorld(m_world, nodes);
		m_world->Activate(&m_body);
		m_ragdoll.SetSimulated(0);
		m_ragdoll.SetActive(1);
	}
	else
	{
		RemoveFromWorld(nodes, m_world);
		for (int i = 0; i < 4; i++)
			m_skidMarks[i].Clear();
		m_ragdoll.SetSimulated(0);
		m_ragdoll.SetActive(0);
	}
	m_unk1C70 = active;
	m_unk1C71 = true;
}

// FUNCTION: FLATOUT 0x00422520
// name: inferred - reads the values of the body from the script database, as LoadTires and LoadSuspension do for theirs
void Car::LoadBody()
{
	lua_State *state = g_scriptHost->m_lua->m_state;
	LuaStackGuard guard(state);
	Equipment *equipment = FindEquipment(g_playerInventory->GetEquipmentList(m_player->m_index), "Car", "Body");
	LuaValue table = LuaValue(state, LUA_GLOBALSINDEX)[equipment->GetRootTable()][equipment->GetTypeTable()][equipment->GetName()];
	m_unk98 = table.GetString("DataPath");
	m_name = table.GetString("Name");
	table = table[g_playerInventory->GetSettingsTable()];
	if (m_flags & 0x10)
	{
		m_steerBalanceFactor = table.GetVector3("ProSteerBalanceFactor");
		m_steerBalanceRate = table.GetVector3("ProSteerBalanceRate");
	}
	else
	{
		m_steerBalanceFactor = table.GetVector3("SteerBalanceFactor");
		m_steerBalanceRate = table.GetVector3("SteerBalanceRate");
	}
	m_brakePower = 0.0f;
	if (!table["BrakePower"].IsNil())
		m_brakePower = table.GetFloat("BrakePower");
	m_driverType = table.GetInt("DriverType");
	m_driverPlace = table.GetVector3("DriverLoc");
	m_wheelDisplacement = table.GetFloat("WheelDisplacement");
	m_wheelAligningTorqueLimits = table.GetVector2("WheelAligningTorqueLimits");
	m_frictionNominalLoad = table.GetFloat("FFFrictionNominalLoad");
	m_frictionOffset = table.GetFloat("FFFrictionOffset");
	m_centeringNominalLoad = table.GetFloat("FFCenteringNominalLoad");
	m_centeringOffset = table.GetFloat("FFCenteringOffset");
	m_mass = table.GetFloat("Mass");
	m_unk1130 = m_mass;
	m_inertia = table.GetVector3("MomentOfInertia");
	m_centerOfMass = table.GetVector3("CenterOfMass");
	m_unk1150 = m_centerOfMass;
	m_aeroDrag = table.GetVector3("AeroDrag");
	m_aeroDragPlace = table.GetVector3("AeroDragLoc");
	SetDamping(table.GetVector2("Damping"));
	m_centerOfDownForce = table.GetVector3("CenterOfDownForce");
	m_downForceConst = table.GetFloat("DownForceConst");
	Vector2 steeringSpeeds = table.GetVector2("SteeringSpeeds");
	m_steeringSpeeds.x = steeringSpeeds.x;
	m_steeringSpeeds.y = steeringSpeeds.y;
	m_steeringLimit = table.GetFloat("SteeringLimit");
	m_steeringReduction = table.GetFloat("SteeringReduction");
	m_brakeBalance = table.GetVector3("BrakeBalance");
	m_brakeTorque = table.GetFloat("BrakeTorque");
	m_handBrakeTorque = table.GetFloat("HandBrakeTorque");
	m_tireTurnAngleIn = table.GetFloat("TireTurnAngleIn") * (3.14159265f / 180.0f);
	m_tireTurnAngleOut = table.GetFloat("TireTurnAngleOut") * (3.14159265f / 180.0f);
	m_tireCenteringSpeed = table.GetFloat("TireCenteringSpeed");
	m_frontTraction = table.GetInt("FrontTraction");
	m_rearTraction = table.GetInt("RearTraction");
	m_unk70 = m_brakeBalance.y;
	m_unk74 = m_tireTurnAngleIn;
	m_unk78 = m_tireTurnAngleOut;
}

// FUNCTION: FLATOUT 0x0041c1d0
// name: inferred - constructor, reads the values of all equipment and puts the center of mass between body and wheels.
// The numbers of the three loops over four parts are encoded
Car::Car(Player *player, int flags, LoadingScreen *screen)
{
	m_performance.m_car = this;
	m_unk1C70 = false;
	m_unk1C71 = false;
	m_player = player;
	m_world = NULL;
	m_unk6C = true;
	m_unk10D8 = NULL;
	m_unk10DC = 0;
	m_damagedSkin = NULL;
	m_damagedLights = NULL;
	m_unk1D34 = NULL;
	m_unk1D38 = NULL;
	m_debris = NULL;
	m_unk3790 = 0;
	m_unk3798 = 0;
	m_unk37A0 = 0.0f;
	m_flags = flags;
	m_unk12A0 = 0.0f;
	m_unk37CC = false;
	m_unk68 = 0;
	m_contacts.Reserve(32);
	m_allContacts.Reserve(64);
	m_unk3780 = 0;
	m_unk3788 = 0;
	m_unk3784 = 0;
	m_unk378C = 0;
	// 0 to 4 in steps of 1, as in the two other loops
	for (ProtectedInt41F9E0 i(0, PROTECTED_PLAIN, 0); i < ProtectedInt41F9E0(0, PROTECTED_ENCODED, 0xB41241C0); i.Increment())
		m_unk376C[i.Decode()] = 0.0f;
	m_unk377C = 0.0f;
	m_lids[0] = NULL;
	m_lids[1] = NULL;
	m_trunk = NULL;
	m_hood = NULL;
	m_track = NULL;
	m_numExhausts = 0;
	m_rootNode = NULL;
	m_unkE50 = NULL;
	m_dash = NULL;
	m_unkE54 = NULL;
	m_wheelHubs[0] = m_wheelHubs[1] = m_wheelHubs[2] = m_wheelHubs[3] = NULL;
	m_driveshaft = NULL;
	m_suspension[0] = NULL;
	m_suspension[1] = NULL;
	m_springs[0] = m_springs[1] = m_springs[2] = m_springs[3] = NULL;
	for (ProtectedInt41FCE0 i(0x802D0674); i < ProtectedInt41FCE0(0x223C8278); i.Increment())
	{
		m_shocks[i.Decode()] = NULL;
		m_springShape[i.Decode()].Clear();
		m_shockShape[i.Decode()].Clear();
	}
	m_driveshaftShape.Clear();
	m_unk1D30 = NULL;
	m_unk2740 = NULL;
	m_unk1E30 = NULL;
	m_unk2744.x = m_unk2744.y = 0.0f;
	m_unk2780.Clear();
	m_unk278C.Clear();
	m_unk2768.Clear();
	m_unk2774.Clear();
	m_unk2764 = 0.0f;
	m_recorderState = RECORDER_OFF;
	m_unk1C68 = -1;
	m_shadow = NULL;
	m_driverShadow = NULL;
	m_body.m_shape.m_category = 4;
	m_body.m_shape.m_mask = 0x1D;
	m_body.m_shape.m_group = GetNewShapeGroup();
	m_body.m_contacts = &m_contacts;
	m_rootNode = new Dummy;

	m_performance.m_engine.Load();
	m_performance.m_gearbox.Load();
	m_performance.m_differential.Load();
	LoadBody();
	char fileName[512];
	sprintf(fileName, "%sbody.ini", m_unk98.c_str());
	if (g_bfsManager)
		g_bfsManager->ReadAhead(fileName, 1);
	LoadTires();
	if (screen)
		screen->AddProgress(0.05f);
	LoadSuspension();
	if (screen)
		screen->AddProgress(0.05f);

	m_unk1130 = m_mass;
	m_bodyMass = m_mass + (m_axleTires[1].m_mass + m_axleTires[0].m_mass) * 2.0f;
	float weight = m_mass * 0.25f;
	float front = (m_axleTires[0].m_radius - (m_axleTires[0].m_suspensionLift + m_axleSuspension[0].m_restLength - weight / m_axleSuspension[0].m_springRate)) * m_axleTires[0].m_mass;
	float rear = (m_axleTires[1].m_radius - (m_axleTires[1].m_suspensionLift + m_axleSuspension[1].m_restLength - weight / m_axleSuspension[1].m_springRate)) * m_axleTires[1].m_mass;
	m_centerOfMass.y = ((front + rear) * 2.0f + m_mass * m_unk1150.y) / ((m_axleTires[1].m_mass + m_axleTires[0].m_mass) * 2.0f + m_mass);
	m_inertia *= m_bodyMass;
	m_driverPlace -= m_centerOfMass;
	m_aeroDragPlace -= m_centerOfMass;
	m_centerOfDownForce -= m_centerOfMass;
	m_performance.m_gearbox.CalculateShiftSpeeds(m_axleTires[1].m_radius);
	m_suspension[1] = NULL;
	for (ProtectedInt41FFE0 i(0, PROTECTED_ENCODED, 0x1F7C450B); i < ProtectedInt41FFE0(0, PROTECTED_ENCODED, 0x3C3C6427); i.Increment())
	{
		m_wheelHubs[i.Decode()] = NULL;
		m_springs[i.Decode()] = NULL;
	}
}

// FUNCTION: FLATOUT 0x00423890
// name: inferred - 0x424490 gives it to the loader of the model file, which calls it for each material
Material *MakeCarMaterial(const MaterialRecord *record, void *object)
{
	return ((Car *)object)->AddMaterial(record);
}

// FUNCTION: FLATOUT 0x0041cf90
// name: inferred - destructor, called where the player deletes its car
Car::~Car()
{
	int i;
	for (i = 0; i < m_parts.GetCount(); i++)
		delete m_parts[i];
	m_parts.Clear();
	delete m_unk10D8;
	for (i = 0; i < m_lights.GetCount(); i++)
		delete m_lights[i];
	for (i = 0; i < m_modelBuffers.GetCount(); i++)
		delete[] m_modelBuffers[i];
	for (i = 0; i < m_modelUnk10.GetCount(); i++)
		delete[] m_modelUnk10[i];
	for (i = 0; i < m_models.GetCount(); i++)
		delete[] m_models[i];
	for (i = 0; i < m_modelNodes.GetCount(); i++)
		delete[] m_modelNodes[i];
	for (i = 0; i < m_modelDummies.GetCount(); i++)
		delete[] m_modelDummies[i];
	delete m_rootNode;
	for (i = 0; i < (int)m_materials.GetCount(); i++)
		delete m_materials[i];
	m_materials.Clear();
	delete m_unk1D34;
	delete m_unk1D38;
	delete m_debris;
	delete m_shadow;
	delete m_driverShadow;
}

// FUNCTION: FLATOUT 0x0041d6a0
// name: inferred - loads all that belongs to a car: model, driver, lights, shadows and particles
void Car::Load(LoadingScreen *screen)
{
	int i;
	char texture[512];
	m_body.SetMass(m_bodyMass);
	m_body.SetInertia(m_inertia);
	LoadTextures(m_unk98);
	LoadModel(m_unk98.c_str(), screen);
	m_body.SetBox(m_startBox.m_center, m_startBox.m_halfSize);
	m_body.m_boxes = m_boxes;
	m_body.SetFlags(0x8080);
	m_unk330 = m_startBox;
	m_box = m_startBox;
	m_boxes[0] = m_startBoxes[0];
	m_boxes[1] = m_startBoxes[1];
	m_body.m_object = this;
	m_body.SetFlags(0x400);
	m_body.m_collisionSound = 1;
	m_body.m_unk1A0 = CollideCarBumpers;
	if (m_player->m_unk328 == 1)
	{
		memset(m_unk0, 0, sizeof(m_unk0));
		m_body.m_cause = &m_body;
		m_body.m_bonusHit = CountCarContact;
	}
	for (i = 0; i < 4; i++)
	{
		m_wheels[i].m_car = this;
		m_wheels[i].m_index = i;
	}
	m_drivenAxle = 0;
	if (m_rearTraction)
	{
		m_drivenAxle |= 1;
		m_performance.m_differential.SetChild(1, &m_wheels[3]);
		m_performance.m_differential.SetChild(0, &m_wheels[2]);
		m_wheels[3].m_performance = &m_performance;
		m_wheels[2].m_performance = &m_performance;
	}
	else
	{
		m_drivenAxle |= 2;
		m_performance.m_differential.SetChild(0, &m_wheels[0]);
		m_performance.m_differential.SetChild(1, &m_wheels[1]);
		m_wheels[0].m_performance = &m_performance;
		m_wheels[1].m_performance = &m_performance;
	}
	UpdateMeshes();
	m_unk2780.Clear();
	m_unk278C.Clear();
	if (m_player->m_unk2D0 == 0)
	{
		sprintf(texture, "male_%i.tga", m_player->m_unk2D4);
		m_ragdoll.Load("data/drivers/male.ini");
		m_ragdoll.SetSkin("data/drivers/ragdoll/male.bgm", "data/drivers/ragdoll/", texture);
	}
	else
	{
		sprintf(texture, "female_%i.tga", m_player->m_unk2D4);
		m_ragdoll.Load("data/drivers/female.ini");
		m_ragdoll.SetSkin("data/drivers/ragdoll/female.bgm", "data/drivers/ragdoll/", texture);
	}
	if (m_player->m_unk328 == 1)
	{
		m_unk4FEC.Reserve(1);
		m_ragdoll.SetContacts(&m_unk4FEC);
		m_unk1E3C = 0;
	}
	else if (g_game->m_eventType == 1)
	{
		for (i = 0; i < m_ragdoll.m_numBodies; i++)
			m_ragdoll.m_bodies[i].m_flags |= 0x10000;
		m_ragdoll.m_unk24 = 1;
	}
	FindExhausts();
	FindEnginePlaces();
	LoadLights(m_unk98.c_str());
	if (screen)
		screen->AddProgress(0.1f);
	if (m_unkE50)
		m_unkE50->SetParent(m_rootNode);
	for (i = 0; i < m_lights.GetCount(); i++)
	{
		CarLight *light = m_lights[i];
		for (int j = 0; j < light->m_numLamps; j++)
			light->m_lamps[j]->m_parent = m_rootNode;
	}
	for (i = 0; i < 4; i++)
	{
		m_wheels[i].SetParent(m_rootNode);
		m_skidMarks[i].Clear();
	}
	m_engine.SetParent(m_rootNode);
	m_unk1098.SetParent(m_rootNode);
	m_unk1074.SetParent(m_rootNode);
	for (i = 0; i < (int)m_unk1104.GetCount(); i++)
		m_unk1104[i]->SetParent(m_rootNode);
	for (i = 0; i < m_parts.GetCount(); i++)
		m_parts[i]->ShowAtStart();
	if (m_unkE54)
		m_unkE54->SetParent(m_rootNode);
	m_shadow = new CarShadow;
	m_shadow->m_node = m_unk1D30;
	m_shadow->Init(SHADOW_TEXTURE | SHADOW_SIMPLE, 256);
	if (m_player->m_unk328 == 1)
	{
		m_driverShadow = new CarShadow;
		m_driverShadow->m_node = m_ragdoll.m_node;
		m_driverShadow->m_ragdoll = &m_ragdoll;
		m_driverShadow->Init(SHADOW_TEXTURE | SHADOW_SKIN, 256);
	}
	for (i = 0; i < 4; i++)
		m_skidMarks[i].m_width = m_axleTires[i / 2].m_width * 0.5f;
	for (i = 0; i < m_unkE50->m_lods.m_numLods; i++)
	{
		Model *model = m_unkE50->m_lods.m_lods[i].m_model;
		for (DrawCall **part = model->m_parts.m_begin, **end = model->m_parts.m_end; part != end; part++)
		{
			if (_strnicmp((*part)->m_material->m_name.c_str(), "window", 6) == 0)
				m_windowParts.Add(*part);
		}
	}
	for (i = 0; i < (int)m_materials.GetCount(); i++)
	{
		Material *material = m_materials[i];
		if (_stricmp(material->m_name.c_str(), "windows") == 0)
		{
			m_windows[0].m_material = material;
			m_windows[0].m_texture = material->m_texture;
		}
		else if (_stricmp(material->m_name.c_str(), "window_front") == 0)
		{
			m_windows[0].m_material = material;
			m_windows[0].m_texture = material->m_texture;
		}
		else if (_stricmp(material->m_name.c_str(), "window_rear") == 0)
		{
			m_windows[1].m_material = material;
			m_windows[1].m_texture = material->m_texture;
		}
		else if (_stricmp(material->m_name.c_str(), "window_left") == 0)
		{
			m_windows[2].m_material = material;
			m_windows[2].m_texture = material->m_texture;
		}
		else if (_stricmp(material->m_name.c_str(), "window_right") == 0)
		{
			m_windows[3].m_material = material;
			m_windows[3].m_texture = material->m_texture;
		}
	}
	if (m_unk10D8)
	{
		for (ObjectPart **p = m_unk10D8->m_parts.Begin(), **end = m_unk10D8->m_parts.End(); p != end; p++)
		{
			ObjectPart *part = *p;
			DrawCall *shape = part->m_shape;
			for (i = 0; i < 4; i++)
			{
				if (m_windows[i].m_material && shape->m_material == m_windows[i].m_material)
				{
					m_windows[i].m_part = part;
					break;
				}
			}
		}
	}
	for (DynamicObject **object = m_parts.Begin(); object != m_parts.End(); object++)
	{
		ObjectParts *parts = (*object)->m_parts;
		if (parts)
		{
			for (ObjectPart **p = parts->m_parts.Begin(), **end = parts->m_parts.End(); p != end; p++)
			{
				ObjectPart *part = *p;
				DrawCall *shape = part->m_shape;
				for (i = 0; i < 4; i++)
				{
					if (m_windows[i].m_material && shape->m_material == m_windows[i].m_material)
					{
						m_windows[i].m_part = part;
						break;
					}
				}
			}
		}
	}
	if (screen)
		screen->AddProgress(0.1f);
	m_rootNode->UpdateTree();
	SetUpWheels();
	m_unk1D34 = new WaterParticleSystem;
	m_unk1D38 = new SurfaceParticleSystem;
	m_debris = new DebrisParticleSystem;
	Reset();
	RepairAll();
	for (i = 0; i < m_modelDummies.GetCount(); i++)
		delete[] m_modelDummies[i];
	m_modelDummies.Clear();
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

	TextureManager *textures = GetTextureManager();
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

// FUNCTION: FLATOUT 0x00423d30
// name: inferred - loads four tyres and their shadows from a file in "data/cars/shared/", the mesh is the number in NodeSwitch
void Car::LoadTires(ModelFile *file, const char *fileName, int mesh)
{
	String path = "data/cars/shared/";
	path += fileName;
	file->Load(path.c_str());
	ModelBuffer *buffers = file->m_buffers;
	m_modelBuffers.Add(buffers);
	DrawCall *unk10 = file->m_unk10;
	m_modelUnk10.Add(unk10);
	Model *models = file->m_models;
	m_models.Add(models);
	ObjectNode *nodes = file->m_nodes;
	m_modelNodes.Add(nodes);
	Dummy *dummies = file->m_dummies;
	m_modelDummies.Add(dummies);
	int numNodes = file->m_unk8;
	for (int i = 0; i < numNodes; i++)
	{
		ObjectNode *node = &nodes[i];
		const char *name = node->m_name.c_str();
		if (_stricmp(name, "tire_fl") == 0)
		{
			node->m_matrix.SetPosition(m_tires[0].m_position);
			node->m_state = &m_state;
			m_tires[0].m_nodes[mesh] = node;
		}
		else if (_stricmp(name, "tire_fr") == 0)
		{
			node->m_matrix.SetPosition(m_tires[1].m_position);
			node->m_state = &m_state;
			m_tires[1].m_nodes[mesh] = node;
		}
		else if (_stricmp(name, "tire_rl") == 0)
		{
			node->m_matrix.SetPosition(m_tires[3].m_position);
			node->m_state = &m_state;
			m_tires[3].m_nodes[mesh] = node;
		}
		else if (_stricmp(name, "tire_rr") == 0)
		{
			node->m_matrix.SetPosition(m_tires[2].m_position);
			node->m_state = &m_state;
			m_tires[2].m_nodes[mesh] = node;
		}
		else if (_stricmp(name, "tire_fl_shadow") == 0)
		{
			node->m_matrix.SetPosition(m_tires[0].m_position);
			m_unkFC0[0].m_nodes[mesh] = node;
		}
		else if (_stricmp(name, "tire_fr_shadow") == 0)
		{
			node->m_matrix.SetPosition(m_tires[1].m_position);
			m_unkFC0[1].m_nodes[mesh] = node;
		}
		else if (_stricmp(name, "tire_rl_shadow") == 0)
		{
			node->m_matrix.SetPosition(m_tires[3].m_position);
			m_unkFC0[3].m_nodes[mesh] = node;
		}
		else if (_stricmp(name, "tire_rr_shadow") == 0)
		{
			node->m_matrix.SetPosition(m_tires[2].m_position);
			m_unkFC0[2].m_nodes[mesh] = node;
		}
		else
			FatalError("Unknown mesh<%s> at file<%s>", name, path.c_str());
	}
}

// FUNCTION: FLATOUT 0x00424110
// name: inferred - loads "wipers.bgm" and the two animations of the wipers, if the car has them
void Car::LoadWipers(ModelFile *file, const char *directory)
{
	String name;
	m_wipers[0] = NULL;
	m_wipers[1] = NULL;
	m_wiperAnimations[0] = NULL;
	m_wiperAnimations[1] = NULL;
	m_wiperTime = 0.0f;
	name = directory;
	name += "wipers.bgm";
	if (!FileExists(name.c_str(), 0))
		return;
	file->Load(name.c_str());
	ModelBuffer *buffers = file->m_buffers;
	m_modelBuffers.Add(buffers);
	DrawCall *unk10 = file->m_unk10;
	m_modelUnk10.Add(unk10);
	Model *models = file->m_models;
	m_models.Add(models);
	ObjectNode *nodes = file->m_nodes;
	m_modelNodes.Add(nodes);
	Dummy *dummies = file->m_dummies;
	m_modelDummies.Add(dummies);
	int numNodes = file->m_unk8;
	for (int i = 0; i < numNodes; i++)
	{
		ObjectNode *node = &nodes[i];
		const char *nodeName = node->m_name.c_str();
		if (_stricmp(nodeName, "wiper_left") == 0)
		{
			m_wipers[0] = node;
			node->m_state = &m_state;
			m_wiperPositions[0] = *(const Vector3 *)node->m_matrix.m[3] - m_centerOfMass;
		}
		else if (_stricmp(nodeName, "wiper_right") == 0)
		{
			m_wipers[1] = node;
			node->m_state = &m_state;
			m_wiperPositions[1] = *(const Vector3 *)node->m_matrix.m[3] - m_centerOfMass;
		}
	}
	if (m_wipers[0] && m_wipers[1])
	{
		name = directory;
		name += "wiper_left.bsa";
		m_wiperAnimations[0] = new Skeleton(name.c_str());
		name = directory;
		name += "wiper_right.bsa";
		m_wiperAnimations[1] = new Skeleton(name.c_str());
	}
	else
		FatalError("'wipers.bgm' found, but failed to load wipers.");
}
