// File name: inferred, see TrackObject.h.
#include "TrackObject.h"
#include <malloc.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "DeviceBuffers.h"
#include "File.h"
#include "Image.h"
#include "LoadingScreen.h"
#include "Protection.h"
#include "Ragdoll.h"
#include "RenderDevice.h"
#include "Scoring.h"
#include "TrackCollision.h"
#include "Camera.h"
#include "NodeTree.h"
#include "TrackNodes.h"
#include "Tree.h"
#include "VectorTools.h"

DrawCall g_wireDrawCall;

// FUNCTION: FLATOUT 0x004c0900
// name: inferred - looks up the two kinds of light that the shadow map has for the ground under an object
void ObjectState::FindShadow(const TrackCollision *collision, const Image *shadowMap)
{
	m_unk0 = false;
	Ray ray;
	const unsigned char *vertices = collision->m_vertices;
	Vector3 start = m_unk8;
	start.y += 0.5f;
	ray.m_length = 15.0f;
	ray.m_unk40 = 1.0f / 15.0f;
	ray.m_unk74 = true;
	ray.m_unk75 = m_unk3 == 0;
	RayHit hit;
	Vector3 direction(0.0f, -1.0f, 0.0f);
	if (!collision->CastRay(ray, start, 0, direction, &hit, 8, m_unk3 ? &m_unk4 : NULL))
		return;

	const TrackTriangle *triangle = hit.m_triangle;
	const TrackVertex *points[3];
	triangle->GetPoints(vertices, points);
	float w = 1.0f - hit.m_u - hit.m_v;
	float u, v;
	if (triangle->m_flags & 0x10)
	{
		float shareW = w * (1.0f / 65535.0f);
		float shareU = hit.m_u * (1.0f / 65535.0f);
		float shareV = hit.m_v * (1.0f / 65535.0f);
		u = points[0]->m_u * shareW + points[1]->m_u * shareU + points[2]->m_u * shareV;
		v = points[0]->m_v * shareW + points[1]->m_v * shareU + points[2]->m_v * shareV;
	}
	else
	{
		const TrackFloatVertex *a = (const TrackFloatVertex *)points[0];
		const TrackFloatVertex *b = (const TrackFloatVertex *)points[1];
		const TrackFloatVertex *c = (const TrackFloatVertex *)points[2];
		u = a->m_u * w + b->m_u * hit.m_u + c->m_u * hit.m_v;
		v = a->m_v * w + b->m_v * hit.m_u + c->m_v * hit.m_v;
	}

	int maxX = shadowMap->m_width - 1;
	int maxY = shadowMap->m_height - 1;
	unsigned int x = (unsigned int)((u * shadowMap->m_width - 0.5f) * 65536.0f) & ((maxX << 16) | 0xFFFF);
	unsigned int y = (unsigned int)((v * shadowMap->m_height - 0.5f) * 65536.0f) & ((maxY << 16) | 0xFFFF);
	int x0 = (x >> 16) & maxX;
	int y0 = (y >> 16) & maxY;
	int x1 = (x0 + 1) & maxX;
	int y1 = (y0 + 1) & maxY;
	const unsigned char *line0 = shadowMap->m_pixels + y0 * shadowMap->m_pitch;
	const unsigned char *line1 = shadowMap->m_pixels + y1 * shadowMap->m_pitch;
	unsigned int a = line0[x0];
	unsigned int b = line0[x1];
	unsigned int c = line1[x0];
	unsigned int d = line1[x1];
	float right = (x & 0xFFFF) * (1.0f / 65536.0f);
	float bottom = (y & 0xFFFF) * (1.0f / 65536.0f);
	float left = 1.0f - right;
	float top = 1.0f - bottom;
	unsigned int low = (unsigned int)(GetLowPart(a) * left * top + GetLowPart(b) * right * top + GetLowPart(c) * left * bottom + GetLowPart(d) * right * bottom);
	unsigned int high = (unsigned int)(GetHighPart(a) * left * top + GetHighPart(b) * right * top + GetHighPart(c) * left * bottom + GetHighPart(d) * right * bottom);
	if (low > 255)
		low = 255;
	if (high > 255)
		high = 255;
	m_unk1 = (unsigned char)low;
	m_unk2 = (unsigned char)high;
}

// FUNCTION: FLATOUT 0x004c4e60
// name: inferred - moments of inertia of a solid box, all sides are twice the half sizes; "Inertia" 1 in the scripts
void GetBoxInertia(const Vector3 &halfSize, Vector3 &inertia, float mass)
{
	Vector3 size = halfSize * 2.0f;
	inertia.x = (size.y * size.y + size.z * size.z) * mass * (1.0f / 12.0f);
	inertia.y = (size.x * size.x + size.z * size.z) * mass * (1.0f / 12.0f);
	inertia.z = (size.x * size.x + size.y * size.y) * mass * (1.0f / 12.0f);
}

// FUNCTION: FLATOUT 0x004c4ec0
// name: inferred - moments of inertia of a solid cylinder that stands upright; "Inertia" 2 in the scripts
void GetCylinderInertia(const Vector3 &halfSize, Vector3 &inertia, float mass)
{
	float width = halfSize.x * 2.0f;
	float height = halfSize.y * 2.0f;
	float depth = halfSize.z * 2.0f;
	float radius = (width + depth) * 0.25f;
	float moment = radius * radius * mass;
	inertia.x = height * height * mass * (1.0f / 12.0f) + moment * 0.25f;
	inertia.y = moment * 0.5f;
	inertia.z = inertia.x;
}

// FUNCTION: FLATOUT 0x004c4f10
// name: inferred - moments of inertia of an upright tube, the inner radius is three quarters of the outer one; "Inertia" 4 in the scripts
void GetTubeInertia(const Vector3 &halfSize, Vector3 &inertia, float mass)
{
	float width = halfSize.x * 2.0f;
	float height = halfSize.y * 2.0f;
	float depth = halfSize.z * 2.0f;
	float radius = (width + depth) * 0.25f;
	float innerRadius = radius * 0.75f;
	float radiusSquared = radius * radius;
	inertia.x = height * height * mass * (1.0f / 12.0f) + radiusSquared * mass * (1.0f / 3.0f);
	inertia.y = (innerRadius * innerRadius + radiusSquared) * mass * 0.5f;
	inertia.z = inertia.x;
}

// FUNCTION: FLATOUT 0x004c5240
// name: inferred - constructor, stores the vtable 0x66466c and the callbacks of the body
TrackObject::TrackObject()
{
	m_node = 0;
	m_body.m_object = this;
	m_body.m_applyForces = ApplyTrackObjectForces;
	m_body.m_moved = UpdateTrackObject;
	m_body.SetFlags(4);
}

// FUNCTION: FLATOUT 0x004c52e0
// name: inferred - first virtual function: takes the place and the box of the model and the values of the script.
// The original has inline assembly for the largest moment of inertia (fcomi, fcmovb), written in C++, stays OPEN
void TrackObject::Init(const char *name, LuaState *lua, const LuaValue &script, TrackModel *node, const char *dummyName, const Matrix &matrix, const Dummy *dummies, int dummyCount)
{
	m_state.m_unk3 = 1;
	m_node = node;
	node->m_state = &m_state;
	node->m_matrix = &m_body.m_matrix;
	matrix.GetRotation(m_startRotation);
	m_startPosition = Vector3(matrix.m[3]);
	m_body.m_matrix = matrix;
	matrix.GetRotation(m_body.m_rotation);
	m_body.SetFlags(0x10);

	const Bounds &bounds = node->m_lods.m_lods[0].m_model->m_bounds;
	Vector3 halfSize = (bounds.m_max - bounds.m_min) * 0.5f;
	Vector3 center = (bounds.m_max + bounds.m_min) * 0.5f;
	Vector3 boxSize = halfSize;
	float xx = halfSize.x * halfSize.x;
	float yy = halfSize.y * halfSize.y;
	float zz = halfSize.z * halfSize.z;
	float smallest = yy + xx;
	if (zz + xx < smallest)
		smallest = zz + xx;
	if (zz + yy < smallest)
		smallest = zz + yy;
	m_radius = sqrtf(smallest) * 0.75f + sqrtf(zz + yy + xx) * 0.25f;
	if (!(halfSize.x > 0.025f))
		boxSize.x = 0.025f;
	if (!(halfSize.y > 0.025f))
		boxSize.y = 0.025f;
	if (!(halfSize.z > 0.025f))
		boxSize.z = 0.025f;
	m_body.m_box.m_center = center;
	m_body.m_box.m_halfSize = boxSize;
	m_body.SetFlags(0x20);

	float mass = script.GetFloat("Mass");
	float restitution = script.GetFloat("Restitution");
	int collisionSound = script.GetInt("CollisionSound");
	if (!script["WakeupVelocity"].IsNil())
		m_body.m_startWakeupVelocity = script.GetFloat("WakeupVelocity");
	if (!script["ReactivationVelocity"].IsNil())
		m_body.m_reactivationVelocity = script.GetFloat("ReactivationVelocity");
	unsigned int bonusType = 0;
	if (!script["BonusType"].IsNil())
	{
		bonusType = script.GetInt("BonusType");
		if (bonusType < 10)
			g_unk6BD9E0[bonusType]++;
	}
	m_body.m_bonusType = bonusType;

	LuaValue category = script["Category"];
	if (category.IsNil())
		FatalError("Dynamic object<%s> is missing category", name);
	int categories = 0;
	if (!category["1"].IsNil())
		categories |= 1;
	if (!category["2"].IsNil())
		categories |= 2;
	if (!category["3"].IsNil())
		categories |= 4;
	if (!category["4"].IsNil())
		categories |= 8;
	if (!category["5"].IsNil())
		categories |= 16;
	m_body.m_shape.m_category = categories & ~1;
	m_body.m_shape.m_mask = Unk4C5EE0(0x476C036C, 0x476C036C);

	Vector3 inertia;
	switch (script.GetInt("Inertia"))
	{
	case 1:
		GetBoxInertia(boxSize, inertia, mass);
		break;
	case 2:
		GetCylinderInertia(boxSize, inertia, mass);
		break;
	case 3:
		{
			float radius = (boxSize.x * 2.0f + boxSize.z * 2.0f) * 0.25f;
			float moment = radius * radius * mass * 0.4f;
			inertia = Vector3(moment, moment, moment);
		}
		break;
	case 4:
		GetTubeInertia(boxSize, inertia, mass);
		break;
	default:
		FatalError("Invalid inertia type for %s", name);
		break;
	}
	// no moment is less than a tenth of the largest one
	float lowest = inertia.z;
	if (lowest < inertia.y)
		lowest = inertia.y;
	if (lowest < inertia.x)
		lowest = inertia.x;
	lowest *= 0.1f;
	if (lowest > inertia.x)
		inertia.x = lowest;
	if (lowest > inertia.y)
		inertia.y = lowest;
	if (lowest > inertia.z)
		inertia.z = lowest;

	m_body.SetMass(mass);
	m_body.m_restitution = restitution;
	m_body.SetInertia(inertia);
	m_body.m_collisionSound = collisionSound;
}

// FUNCTION: FLATOUT 0x004c5970
// name: inferred - fourth virtual function, called by the body through 0x4c5a50; adds -9.81 * mass to the force
void TrackObject::ApplyForces(float time)
{
	m_body.m_force += Vector3(0.0f, m_body.m_mass * -9.81f, 0.0f);
}

// FUNCTION: FLATOUT 0x004c59b0
// name: inferred - third virtual function, puts the body at rest to its start position
void TrackObject::Reset()
{
	Matrix matrix;
	matrix.SetFromQuaternion(m_startRotation);
	matrix.m[3][3] = 1.0f;
	SetTranslation(matrix, m_startPosition);
	m_body.ClearMotion();
	m_body.SetMatrix(matrix);
	m_state.m_unk0 = true;
	m_state.m_unk4 = 0;
	m_body.m_wakeupVelocity = m_body.m_startWakeupVelocity;
	m_body.SetFlags(0x800);
}

// FUNCTION: FLATOUT 0x004c5a50
// name: inferred - callback of the body, 0x4c5240 stores its address
void ApplyTrackObjectForces(float time, void *object)
{
	((TrackObject *)object)->ApplyForces(time);
}

// FUNCTION: FLATOUT 0x004c4f80
// name: inferred - start values for the ten kinds of objects before a level is read
void ClearSmashValues()
{
	// 0 to 10 in steps of 1
	for (int i = 0xCF0A02C1; Call4C5C60(i, 0x9D5FB49F) != 0xCF0A02C1; i = Call4C6160(i, 0xED1A83F8))
	{
		int index = Call4C62E0(i, i);
		g_smashNitro[index] = 0.01f;
		g_smashMoney[index] = 1.0f;
		g_unk6BD9E0[index] = 0;
	}
	ResetSmashObjects();
}

// FUNCTION: FLATOUT 0x004c50f0
// name: inferred - copies the ten numbers at 0x6bd9e0 to g_smashObjects
void ResetSmashObjects()
{
	// 0 to 10 in steps of 1
	for (int i = Unk4C5B50(0, 0); Call4C5DF0(i, 0x95831F34) != 0xDF31FF7E; i = Call4C6460(i, 0xFC30FE5F))
	{
		int index = Call4C65E0(i, i);
		g_smashObjects[index] = g_unk6BD9E0[index];
	}
}

// FUNCTION: FLATOUT 0x004c5a60
// name: inferred - called by the body when it has moved, the node is drawn at its new place.
// The original has inline assembly for the center in the world, written in C++, stays OPEN
void UpdateTrackObject(float time, void *object)
{
	TrackObject *trackObject = (TrackObject *)object;
	TrackModel *node = trackObject->m_node;
	AddFlaggedNode(node);
	node->m_flags |= 0x200;
	trackObject->m_state.m_unk0 = true;
	TransformPoint(trackObject->m_state.m_unk8, trackObject->m_body.m_matrix, trackObject->m_body.m_box.m_center);
}

// FUNCTION: FLATOUT 0x004c5b50
// name: inferred - calls the function that the copy protection registered, otherwise the plain one
int Unk4C5B50(int a, int b)
{
	if (g_unk690A68.IsRegistered())
	{
		ProtectedFunction function = g_unk690A68.m_function;
		__int64 context = g_unk690A68.m_context;
		Arguments4C5B50 arguments(&a, &b);
		return function(context, (__int64)&arguments);
	}
	return Unk4C5FE0(a, b);
}

// FUNCTION: FLATOUT 0x004c5ee0
// name: inferred - calls the function that the copy protection registered, otherwise the plain one
int Unk4C5EE0(int a, int b)
{
	if (g_unk68D6E0.IsRegistered())
	{
		ProtectedFunction function = g_unk68D6E0.m_function;
		__int64 context = g_unk68D6E0.m_context;
		Arguments4C5EE0 arguments(&a, &b);
		return function(context, (__int64)&arguments);
	}
	return Unk4C6760(a, b);
}

static const unsigned int g_unk695BA4[4] = { 0xAD76A9BF, 0x20F2053F, 0x672BD1BF, 0x758726BF };	// 0x00695ba4
static const unsigned int g_unk695BB4[4] = { 0xA172E93B, 0x20F205BB, 0x7F27913B, 0x3923343B };	// 0x00695bb4
// FUNCTION: FLATOUT 0x004c5f50
// name: inferred - packs both arguments for the protection; the original reads ebp with inline assembly, see PackArguments
Arguments4C5B50::Arguments4C5B50(int *a, int *b)
{
	PackArguments(m_unk0, g_unk695BA4, g_unk695BB4, 0x480018C5, 0x480018C1, 0x480018C5, a, b);
}

static const unsigned int g_unk695B64[4] = { 0x2CF2C40F, 0x65E45ECF, 0x045B810F, 0x6350240F };	// 0x00695b64
static const unsigned int g_unk695B74[4] = { 0x685ECC8A, 0x3544564A, 0x0077C18A, 0x67F42C8A };	// 0x00695b74
// FUNCTION: FLATOUT 0x004c6250
// name: inferred - packs both arguments for the protection; the original reads ebp with inline assembly, see PackArguments
ArgumentsPlain4C62E0::ArgumentsPlain4C62E0(int *a, int *b)
{
	PackArguments(m_unk0, g_unk695B64, g_unk695B74, 0x54845280, 0x54845284, 0x0C20480C, a, b);
}

static const unsigned int g_unk695B24[4] = { 0xBCB2533F, 0x562A11FE, 0xA52356BE, 0x1D251E7E };	// 0x00695b24
static const unsigned int g_unk695B34[4] = { 0xF4B613BB, 0x4E2E517A, 0xF92B043A, 0x0D094CFA };	// 0x00695b34
// FUNCTION: FLATOUT 0x004c6550
// name: inferred - packs both arguments for the protection; the original reads ebp with inline assembly, see PackArguments
ArgumentsPlain4C65E0::ArgumentsPlain4C65E0(int *a, int *b)
{
	PackArguments(m_unk0, g_unk695B24, g_unk695B34, 0x480018C5, 0x480018C1, 0x0CAC5AC9, a, b);
}

// FUNCTION: FLATOUT 0x004c8b50
// name: inferred - constructor. The loop runs through the copy protection of the exe, so this one cannot match
TrackObjects::TrackObjects()
{
	m_unk60.Reset();
	m_makeMaterial = NULL;
	m_makeMaterialObject = NULL;
	m_parts = NULL;
	m_trackParts = NULL;
	m_models = NULL;
	m_trackModels = NULL;
	m_trees = NULL;
	m_leafColors = NULL;
	m_treePictures = NULL;
	for (int i = 0; i < 8; i++)
		m_unkF8[i] = NULL;
	m_groups = NULL;
}

// FUNCTION: FLATOUT 0x004c9100
// name: inferred - frees everything that 0x4ca150 has made, the wires are plain memory
TrackObjects::~TrackObjects()
{
	delete[] m_buffers;
	delete[] m_leafColors;
	delete[] m_treePictures;
	delete[] m_trees;
	delete[] m_trackParts;
	delete[] m_parts;
	delete[] m_trackModels;
	delete[] m_models;
	delete[] m_groups;
	for (int i = 0; i < m_objects.GetCount(); i++)
		delete m_objects[i];
	for (int i = 0; i < m_wires.GetCount(); i++)
		delete m_wires[i];
	for (int i = 0; i < m_materials.GetCount(); i++)
		delete m_materials[i];
}

// FUNCTION: FLATOUT 0x004c93d0
// name: inferred - see Scene::SetFolders
void TrackObjects::SetFolders(const char *a, const char *b, const char *c)
{
	m_unk0 = a;
	m_unk1C = b;
	m_unk38 = c;
}

// FUNCTION: FLATOUT 0x004c9430
// name: inferred - gives the nodes of all objects to the scene and their bodies to the simulation
void TrackObjects::Show(ActiveNodes *nodes, PhysicsWorld *physics, const Image *shadowMap, const TrackCollision *collision)
{
	for (TrackObject **p = m_objects.Begin(), **end = m_objects.End(); p != end; p++)
	{
		TrackObject *object = *p;
		TrackModel *node = object->m_node;
		nodes->m_list.Add(node, object->m_radius);
		physics->Add(&object->m_body);
		ObjectState *state = &object->m_state;
		if (shadowMap)
		{
			state->FindShadow(collision, shadowMap);
			node->m_unkC = (state->m_unk2 << 8 | state->m_unk1) << 16 | 1;
		}
	}
}

// FUNCTION: FLATOUT 0x004c94d0
// name: inferred - takes the nodes and bodies back that Show gave away, 0x465910 calls it when the race is deleted
void TrackObjects::Hide(ActiveNodes *nodes, PhysicsWorld *physics)
{
	for (TrackObject **p = m_objects.Begin(), **end = m_objects.End(); p != end; p++)
	{
		TrackObject *object = *p;
		nodes->Remove(object->m_node);
		physics->Remove(&object->m_body);
	}
}

// FUNCTION: FLATOUT 0x004c9510
// name: inferred - puts all objects back to their places before a new race
void TrackObjects::Reset(PhysicsWorld *physics, const Image *shadowMap, const TrackCollision *collision)
{
	TrackObject **p = m_objects.Begin();
	TrackObject **end = m_objects.End();
	while (p != end)
	{
		TrackObject *object = *p;
		object->Reset();
		physics->Move(&object->m_body);
		physics->Deactivate(&object->m_body);
		ObjectState *state = &object->m_state;
		if (shadowMap)
		{
			state->FindShadow(collision, shadowMap);
			object->m_node->m_unkC = (state->m_unk2 << 8 | state->m_unk1) << 16 | 1;
		}
		p++;
	}
	for (int i = 0; i < m_numGroups; i++)
		m_groups[i].Connect();
	Wire **wire = m_wires.Begin();
	while (wire != m_wires.End())
	{
		(*wire)->Reset();
		wire++;
	}
	ResetSmashObjects();
}

// FUNCTION: FLATOUT 0x004c95e0
// name: inferred - the type in the script of the object decides about its class, "dynamic object" is the word in the error text
TrackObject *TrackObjects::Create(const char *name, LuaState *lua, TrackModel *node, const char *dummyName, const Matrix &matrix, int group, const Dummy *dummies, int dummyCount)
{
	LuaValue script = lua->GetGlobal(name);
	if (script.IsNil())
		FatalError("Cannot find script for dynamic object<%s>", name);
	TrackObject *object = 0;
	switch (script.GetInt("Type"))
	{
	case 1:
		object = new TrackObject;
		break;
	case 2:
		object = new HingeTrackObject;
		break;
	case 3:
		{
			JointTrackObject *jointObject = new JointTrackObject;
			object = jointObject;
			m_jointObjects.Add(jointObject);
		}
		break;
	}
	object->Init(name, lua, script, node, dummyName, matrix, dummies, dummyCount);
	if (group != -1)
	{
		BodyGroup *bodies = &m_groups[group];
		RigidBody *body = &object->m_body;
		bodies->m_bodies[bodies->m_count] = body;
		bodies->m_count++;
		body->m_group = bodies;
	}
	m_objects.Add(object);
	return object;
}

// FUNCTION: FLATOUT 0x004ca110
// name: inferred - reads a string with its final zero, 0x4ca150 gets the names in the file of the level this way
const char *ReadLevelString(File *file)
{
	static char text[260];	// 0x006c5308
	char *position = text;
	char character;
	do
	{
		character = file->ReadChar();
		*position++ = character;
	} while (character);
	return text;
}


// FUNCTION: FLATOUT 0x004cd7e0
// name: inferred - copies only the number. The linker kept one copy for all three kinds
ProtectedInt4CD8D0::ProtectedInt4CD8D0(const ProtectedInt4CD8D0 &other)
{
	m_encoded = other.m_encoded;
}

// FUNCTION: FLATOUT 0x004cd7f0
// name: inferred - decodes the number
int ProtectedInt4CD800::Decode() const
{
	return Unk4CDC50(m_encoded, m_encoded);
}

// FUNCTION: FLATOUT 0x004cd800
// name: inferred - constructor, its callers in 0x4ca150 pass 0, 2 and an encoded number
ProtectedInt4CD800::ProtectedInt4CD800(int value, int mode, int encoded)
{
	if (mode == PROTECTED_ENCODED)
		m_encoded = encoded;
	else if (mode == PROTECTED_PLAIN)
		m_encoded = Unk4CD970(value, value);
}

// FUNCTION: FLATOUT 0x004cd830
// name: inferred - decodes the number
int ProtectedInt4CD840::Decode() const
{
	return Unk4CDCC0(m_encoded, m_encoded);
}

// FUNCTION: FLATOUT 0x004cd840
// name: inferred - constructor, its callers in 0x4ca150 pass 0, 2 and an encoded number
ProtectedInt4CD840::ProtectedInt4CD840(int value, int mode, int encoded)
{
	if (mode == PROTECTED_ENCODED)
		m_encoded = encoded;
	else if (mode == PROTECTED_PLAIN)
		m_encoded = Unk4CD9E0(value, value);
}

// FUNCTION: FLATOUT 0x004cd870
// name: inferred - decodes the number
int ProtectedInt4CD8D0::Decode() const
{
	return Unk4CDDA0(m_encoded, m_encoded);
}

// FUNCTION: FLATOUT 0x004cd880
// name: inferred - the comparison answers with an encoded number too
bool ProtectedInt4CD8D0::operator!=(const ProtectedInt4CD8D0 &other) const
{
	return Unk4CD900(m_encoded, other.m_encoded) != 0x0A59AB60;
}

// FUNCTION: FLATOUT 0x004cd8a0
// name: inferred - counts the loop of 0x4ca150 that starts at 0x4cd487, returns the number before
ProtectedInt4CD8D0 ProtectedInt4CD8D0::Increment()
{
	ProtectedInt4CD8D0 old = *this;
	m_encoded = Unk4CDD30(m_encoded, 0x0A5A8A63);
	return old;
}

// FUNCTION: FLATOUT 0x004cd8d0
// name: inferred - constructor, its callers in 0x4ca150 pass 0, 2 and an encoded number
ProtectedInt4CD8D0::ProtectedInt4CD8D0(int value, int mode, int encoded)
{
	if (mode == PROTECTED_ENCODED)
		m_encoded = encoded;
	else if (mode == PROTECTED_PLAIN)
		m_encoded = Unk4CDA50(value, value);
}

// FUNCTION: FLATOUT 0x004cd900
// name: inferred - calls the function that the copy protection registered, otherwise the plain one
int Unk4CD900(int a, int b)
{
	if (g_unk68F9BC.IsRegistered())
	{
		ProtectedFunction function = g_unk68F9BC.m_function;
		__int64 context = g_unk68F9BC.m_context;
		Arguments4CD900 arguments(&a, &b);
		return function(context, (__int64)&arguments);
	}
	return Unk4CDB60(a, b);
}

// FUNCTION: FLATOUT 0x004cd970
// name: inferred - calls the function that the copy protection registered, otherwise the plain one
int Unk4CD970(int a, int b)
{
	if (g_unk68BEA0.IsRegistered())
	{
		ProtectedFunction function = g_unk68BEA0.m_function;
		__int64 context = g_unk68BEA0.m_context;
		Arguments4CD970 arguments(&a, &b);
		return function(context, (__int64)&arguments);
	}
	return Unk432AA0(a, b);
}

// FUNCTION: FLATOUT 0x004cd9e0
// name: inferred - calls the function that the copy protection registered, otherwise the plain one
int Unk4CD9E0(int a, int b)
{
	if (g_unk68F228.IsRegistered())
	{
		ProtectedFunction function = g_unk68F228.m_function;
		__int64 context = g_unk68F228.m_context;
		Arguments4CD9E0 arguments(&a, &b);
		return function(context, (__int64)&arguments);
	}
	return Unk4C4BF0(a, b);
}

// FUNCTION: FLATOUT 0x004cda50
// name: inferred - calls the function that the copy protection registered, otherwise the plain one
int Unk4CDA50(int a, int b)
{
	if (g_unk68F9BC.IsRegistered())
	{
		ProtectedFunction function = g_unk68F9BC.m_function;
		__int64 context = g_unk68F9BC.m_context;
		Arguments4CDA50 arguments(&a, &b);
		return function(context, (__int64)&arguments);
	}
	return Unk4CDFE0(a, b);
}

// FUNCTION: FLATOUT 0x004cdc50
// name: inferred - calls the function that the copy protection registered, otherwise the plain one
int Unk4CDC50(int a, int b)
{
	if (g_unk68BEA0.IsRegistered())
	{
		ProtectedFunction function = g_unk68BEA0.m_function;
		__int64 context = g_unk68BEA0.m_context;
		Arguments4CDC50 arguments(&a, &b);
		return function(context, (__int64)&arguments);
	}
	return Unk432DA0(a, b);
}

// FUNCTION: FLATOUT 0x004cdcc0
// name: inferred - calls the function that the copy protection registered, otherwise the plain one
int Unk4CDCC0(int a, int b)
{
	if (g_unk68F228.IsRegistered())
	{
		ProtectedFunction function = g_unk68F228.m_function;
		__int64 context = g_unk68F228.m_context;
		Arguments4CDCC0 arguments(&a, &b);
		return function(context, (__int64)&arguments);
	}
	return Unk4CE1F0(a, b);
}

// FUNCTION: FLATOUT 0x004cdd30
// name: inferred - calls the function that the copy protection registered, otherwise the plain one
int Unk4CDD30(int a, int b)
{
	if (g_unk68F9BC.IsRegistered())
	{
		ProtectedFunction function = g_unk68F9BC.m_function;
		__int64 context = g_unk68F9BC.m_context;
		Arguments4CDD30 arguments(&a, &b);
		return function(context, (__int64)&arguments);
	}
	return Unk4CE370(a, b);
}

// FUNCTION: FLATOUT 0x004cdda0
// name: inferred - calls the function that the copy protection registered, otherwise the plain one
int Unk4CDDA0(int a, int b)
{
	if (g_unk68F9BC.IsRegistered())
	{
		ProtectedFunction function = g_unk68F9BC.m_function;
		__int64 context = g_unk68F9BC.m_context;
		Arguments4CDDA0 arguments(&a, &b);
		return function(context, (__int64)&arguments);
	}
	return Unk4CE4F0(a, b);
}

static const unsigned int g_unk695D24[4] = { 0x0F5FA038, 0xA828C2B8, 0xB3C00338, 0xBEC74BB8 };	// 0x00695d24
static const unsigned int g_unk695D34[4] = { 0x4F7FEAB8, 0xFC248838, 0xEB4003B8, 0xEECF4B38 };	// 0x00695d34
// FUNCTION: FLATOUT 0x004cdec0
// name: inferred - packs both arguments for the protection; the original reads ebp with inline assembly, see PackArguments
Arguments4CD9E0::Arguments4CD9E0(int *a, int *b)
{
	PackArguments(m_unk0, g_unk695D24, g_unk695D34, 0x44AC5041, 0x44AC5045, 0x44AC5041, a, b);
}

static const unsigned int g_unk695CC4[4] = { 0x4D15CEB8, 0x1F1713B8, 0x07E71138, 0xCDBCEA38 };	// 0x00695cc4
static const unsigned int g_unk695CD4[4] = { 0x4199C438, 0x0F1F1338, 0x0FEF11B8, 0x9D94A0B8 };	// 0x00695cd4
// FUNCTION: FLATOUT 0x004ce160
// name: inferred - packs both arguments for the protection; the original reads ebp with inline assembly, see PackArguments
Arguments4CDCC0::Arguments4CDCC0(int *a, int *b)
{
	PackArguments(m_unk0, g_unk695CC4, g_unk695CD4, 0x44AC5041, 0x44AC5045, 0x180C1ACD, a, b);
}

// FUNCTION: FLATOUT 0x004d2e90
// name: inferred - draws the wires the camera can see as flat strips in one call, 18 pairs of points each.
// The original has inline assembly for the ends in the world, written in C++, stays OPEN
void DrawWires(const PointerList<Wire *> &wires, const CameraView *view, Material *material)
{
	Matrix matrix;
	matrix.SetInverseColumn(0, view->m_worldMatrix);
	matrix.SetInverseColumn(1, view->m_worldMatrix);
	matrix.SetInverseColumn(2, view->m_worldMatrix);
	matrix.SetLastColumn();
	Matrix projection;
	view->m_volume.GetProjection(projection);
	matrix *= projection;
	Frustum frustum;
	frustum.SetPlanes(matrix);
	Wire *visible[256];		// their number is not checked
	int numWires = 0;
	for (Wire **p = wires.Begin(); p != wires.End(); p++)
	{
		Wire *wire = *p;
		unsigned int plane;
		for (plane = 0; plane < 6; plane++)
		{
			if (frustum.m_planes[plane].GetDistance(wire->m_center) < -wire->m_radius)
				break;
		}
		if (plane == 6)
			visible[numWires++] = wire;
	}
	if (numWires == 0)
		return;

	RenderDevice *device = g_renderDevice;
	VertexBuffer *vertexBuffer = device->GetDynamicVertexBuffer(D3DFVF_XYZ | D3DFVF_DIFFUSE | D3DFVF_TEX1, sizeof(SpriteVertex));
	IndexBuffer *indexBuffer = device->GetDynamicIndexBuffer();
	if (!vertexBuffer || !indexBuffer)
		return;
	int numIndices = numWires * 36 + numWires * 2 - 2;
	g_wireDrawCall.m_material = material;
	g_wireDrawCall.m_unk8 = 0;
	g_wireDrawCall.m_format = D3DFVF_XYZ | D3DFVF_DIFFUSE | D3DFVF_TEX1;
	g_wireDrawCall.m_vertexSize = sizeof(SpriteVertex);
	g_wireDrawCall.m_primitiveType = D3DPT_TRIANGLESTRIP;
	g_wireDrawCall.m_vertexBuffer = vertexBuffer;
	g_wireDrawCall.m_indexBuffer = indexBuffer;
	g_wireDrawCall.m_numVertices = numWires * 36;
	g_wireDrawCall.m_numPrimitives = numIndices - 2;
	g_wireDrawCall.m_numIndices = numIndices;
	WORD *indices = (WORD *)indexBuffer->Lock(numIndices * sizeof(WORD));
	if (!indices)
		return;
	int i;
	int index = 0;
	for (i = 0; i < numWires; i++)
	{
		if (i != 0)
		{
			indices[0] = index - 1;
			indices[1] = index;
			indices += 2;
		}
		for (int j = 0; j < 18; j++)
		{
			*indices++ = index++;
			*indices++ = index++;
		}
	}
	g_wireDrawCall.m_firstIndex = indexBuffer->m_firstIndex;
	indexBuffer->Unlock();
	SpriteVertex *vertex = (SpriteVertex *)vertexBuffer->Lock(g_wireDrawCall.m_numVertices * g_wireDrawCall.m_vertexSize);
	if (!vertex)
		return;
	for (i = 0; i < numWires; i++)
	{
		const Wire *wire = visible[i];
		Vector4 start;
		Vector4 end;
		TransformPoint(start, wire->m_bodies[0]->m_matrix, wire->m_ends[0]);
		TransformPoint(end, wire->m_bodies[1]->m_matrix, wire->m_ends[1]);
		SetWireVertices(vertex, start, 0.0f);
		vertex += 2;
		for (int j = 0; j < 16; j += 2)
		{
			SetWireVertices(vertex, wire->m_points[j], 8.0f);
			SetWireVertices(vertex + 2, wire->m_points[j + 1], 0.0f);
			vertex += 4;
		}
		SetWireVertices(vertex, end, 8.0f);
		vertex += 2;
	}
	g_wireDrawCall.m_firstVertex = vertexBuffer->m_firstVertex;
	g_wireDrawCall.m_unk20 = 0;
	vertexBuffer->Unlock();
	device->BeginMaterial(material);
	device->BeginPass(0);
	device->ResetWorldMatrix();
	device->Draw(&g_wireDrawCall, 0);
	device->EndMaterial();
}

// FUNCTION: FLATOUT 0x004d4d30
// name: inferred - constructor, stores the vtable 0x664b64; the other side of the joint is the level
HingeTrackObject::HingeTrackObject()
{
	m_joint.Init();
	m_joint.m_links[0].m_body = &m_body;
	m_body.m_links.Add(&m_joint.m_links[1]);
	m_body.ClearFlags(2);
	m_limits.Clear();
}

// FUNCTION: FLATOUT 0x004d4e20
// name: inferred - third virtual function, a broken hinge holds again
void HingeTrackObject::Reset()
{
	TrackObject::Reset();
	if (m_limits.m_flags & 1)
	{
		m_limits.m_flags &= ~1;
		m_joint.m_flags |= 4;
		m_body.ClearFlags(2);
		m_body.m_links.Add(&m_joint.m_links[1]);
	}
}

// FUNCTION: FLATOUT 0x004d4eb0
// name: inferred - first virtual function, reads the table "Hinge" of the script and connects the object with the level. The dummy with its name
// gives the place and the axis, without one it turns around the vertical line at the side of the box.
// The original has inline assembly for the transformation of this point, written in C++, stays OPEN
void HingeTrackObject::Init(const char *name, LuaState *lua, const LuaValue &script, TrackModel *node, const char *dummyName, const Matrix &matrix, const Dummy *dummies, int dummyCount)
{
	TrackObject::Init(name, lua, script, node, dummyName, matrix, dummies, dummyCount);

	LuaValue settings = script["Hinge"];
	if (settings.IsNil())
		FatalError("Cannot find Hinge settings for %s", name);
	Vector2 limits = settings.GetVector2("AngleLimits");
	m_joint.m_motor.m_low = limits.x * (3.14159265f / 180.0f);
	m_joint.m_motor.m_high = limits.y * (3.14159265f / 180.0f);
	Vector2 restitution = settings.GetVector2("Restitution");
	m_joint.m_motor.m_unk10 = restitution.x;
	m_joint.m_motor.m_unk14 = restitution.y;
	m_joint.m_motor.m_unk8 = settings.GetFloat("Velocity");
	m_joint.m_motor.m_unkC = settings.GetFloat("MaxForce");
	float breakForce = settings.GetFloat("BreakForce");
	float breakTorque = settings.GetFloat("BreakTorque");
	m_limits.m_unk4 = breakForce;
	m_limits.m_unk8 = breakTorque;
	m_limits.m_flags = 0x12;
	if (breakForce > 1.0f || breakTorque > 1.0f)
	{
		m_joint.m_limits = &m_limits;
		m_limits.m_unk10 = 0.0f;
		if (breakForce > 1.0f)
			m_limits.m_flags |= 4;
		if (breakTorque > 1.0f)
			m_limits.m_flags |= 8;
	}

	Vector3 axis;
	Vector3 anchor;
	char hingeName[260];
	sprintf(hingeName, "dummy_%s", dummyName);
	const Dummy *dummy = NULL;
	for (int i = 0; i < dummyCount; i++)
	{
		if (!stricmp(hingeName, dummies[i].m_name.c_str()))
		{
			dummy = &dummies[i];
			break;
		}
	}
	if (dummy)
	{
		anchor = Vector3(dummy->m_matrix.m[3]);
		axis = Vector3(dummy->m_matrix.m[1]);
	}
	else
	{
		Vector3 side = m_body.m_box.m_center;
		side.x -= m_body.m_box.m_halfSize.x;
		TransformPoint(anchor, m_body.m_matrix, side);
		axis = Vector3(0.0f, 1.0f, 0.0f);
	}
	m_joint.SetAnchor(anchor);
	m_joint.SetAxis(axis);
	m_joint.SetStartRotation();
}

// FUNCTION: FLATOUT 0x004d5290
// name: inferred - constructor, stores the vtable 0x664be8
JointTrackObject::JointTrackObject()
{
	m_joint.Init();
	m_joint.m_links[0].m_body = &m_body;
	m_body.m_links.Add(&m_joint.m_links[1]);
	m_body.ClearFlags(2);
	m_limits.Clear();
	m_unk344 = 0;
	m_unk348 = 0;
	m_body.m_unk1A4 = DetachPartners;
}

// FUNCTION: FLATOUT 0x004d5390
// name: inferred - destructor, only the members are destroyed
JointTrackObject::~JointTrackObject()
{
}

// FUNCTION: FLATOUT 0x004d53f0
// name: inferred - third virtual function, a broken joint holds again
void JointTrackObject::Reset()
{
	TrackObject::Reset();
	if (m_limits.m_flags & 1)
	{
		m_limits.m_flags &= ~1;
		m_joint.m_flags |= 4;
		m_body.ClearFlags(2);
		m_body.m_links.Add(&m_joint.m_links[1]);
	}
}

// FUNCTION: FLATOUT 0x004d5480
// name: inferred - first virtual function, reads the table "Joint" of the script and connects the object with the level. The dummy with its name
// gives the place and the axes, without one the joint sits at the lower end of the box.
// The original has inline assembly for the transformation of this point, written in C++, stays OPEN
void JointTrackObject::Init(const char *name, LuaState *lua, const LuaValue &script, TrackModel *node, const char *dummyName, const Matrix &matrix, const Dummy *dummies, int dummyCount)
{
	m_name = dummyName;
	TrackObject::Init(name, lua, script, node, dummyName, matrix, dummies, dummyCount);

	LuaValue settings = script["Joint"];
	if (settings.IsNil())
		FatalError("Cannot find Joint settings for %s", name);
	Vector2 xLimits = settings.GetVector2("XAxisLimits");
	Vector2 zLimits = settings.GetVector2("ZAxisLimits");
	Vector2 restitution = settings.GetVector2("Restitution");
	m_joint.m_motors[0].m_low = xLimits.x * (3.14159265f / 180.0f);
	m_joint.m_motors[0].m_high = xLimits.y * (3.14159265f / 180.0f);
	m_joint.m_motors[0].m_unk10 = restitution.x;
	m_joint.m_motors[0].m_unk14 = restitution.x;
	m_joint.m_motors[0].m_unk20 = 0.5f;
	m_joint.m_motors[1].m_low = zLimits.x * (3.14159265f / 180.0f);
	m_joint.m_motors[1].m_high = zLimits.y * (3.14159265f / 180.0f);
	m_joint.m_motors[1].m_unk10 = restitution.y;
	m_joint.m_motors[1].m_unk14 = restitution.y;
	m_joint.m_motors[1].m_unk20 = 0.5f;
	float velocity = settings.GetFloat("Velocity");
	float maxForce = settings.GetFloat("MaxForce");
	m_joint.m_motors[0].m_unk8 = velocity;
	m_joint.m_motors[1].m_unk8 = velocity;
	m_joint.m_motors[0].m_unkC = maxForce;
	m_joint.m_motors[1].m_unkC = maxForce;
	float breakForce = settings.GetFloat("BreakForce");
	float breakTorque = settings.GetFloat("BreakTorque");
	m_limits.m_unk4 = breakForce;
	m_limits.m_unk8 = breakTorque;
	m_limits.m_flags = 0x12;
	if (breakForce > 1.0f || breakTorque > 1.0f)
	{
		m_joint.m_limits = &m_limits;
		m_limits.m_unk10 = 0.0f;
		if (breakForce > 1.0f)
			m_limits.m_flags |= 4;
		if (breakTorque > 1.0f)
			m_limits.m_flags |= 8;
	}

	Vector3 firstAxis;
	Vector3 secondAxis;
	Vector3 anchor;
	char jointName[260];
	sprintf(jointName, "dummy_%s", dummyName);
	const Dummy *dummy = NULL;
	for (int i = 0; i < dummyCount; i++)
	{
		if (!stricmp(jointName, dummies[i].m_name.c_str()))
		{
			dummy = &dummies[i];
			break;
		}
	}
	if (dummy)
	{
		firstAxis = Vector3(dummy->m_matrix.m[0]);
		secondAxis = Vector3(dummy->m_matrix.m[2]);
		anchor = Vector3(dummy->m_matrix.m[3]);
	}
	else
	{
		Vector3 bottom = m_body.m_box.m_center;
		bottom.y -= m_body.m_box.m_halfSize.y;
		TransformPoint(anchor, m_body.m_matrix, bottom);
		firstAxis = Vector3(matrix.m[0]);
		secondAxis = Vector3(matrix.m[2]);
	}
	m_joint.SetAnchor(anchor);
	m_joint.SetFirstAxis(firstAxis);
	m_joint.SetSecondAxis(secondAxis);
	m_joint.SetStartRotations();
}

// FUNCTION: FLATOUT 0x004d5920
// name: inferred - callback of the body, 0x4d5290 stores its address; both wires learn that the object is loose
void DetachPartners(float time, void *object)
{
	JointTrackObject *jointObject = (JointTrackObject *)object;
	Wire *wire = jointObject->m_unk344;
	if (wire)
	{
		wire->m_unk340 = 1;
		wire->m_unk344 = 4.0f;
	}
	wire = jointObject->m_unk348;
	if (wire)
	{
		wire->m_unk340 = 1;
		wire->m_unk344 = 4.0f;
	}
}

// FUNCTION: FLATOUT 0x004c9760
// name: inferred - order for qsort in 0x4c97c0, which looks for nodes by their name afterwards
int CompareNodeNames(const void *a, const void *b)
{
	const ObjectNode *first = *(const ObjectNode **)a;
	const ObjectNode *second = *(const ObjectNode **)b;
	return stricmp(first->m_name.c_str(), second->m_name.c_str());
}

// FUNCTION: FLATOUT 0x004d1ae0
// name: inferred - hangs the wire between two bodies. The original has inline assembly where it turns the ends into the space of the bodies,
// written in C++, stays OPEN
void Wire::Init(const Vector3 &start, const Vector3 &end, const RigidBody *startBody, const RigidBody *endBody)
{
	m_bodies[0] = startBody;
	m_bodies[1] = endBody;
	m_center = start + end;
	m_center *= 0.5f;
	m_radius = (start - end).Length() + 5.0f;
	Vector3 startOffset = start - *(const Vector3 *)startBody->m_matrix.m[3];
	Vector3 endOffset = end - *(const Vector3 *)endBody->m_matrix.m[3];
	Vector3 startPosition;
	Vector3 endPosition;
	RotateInverse(startPosition, startBody->m_matrix, startOffset);
	RotateInverse(endPosition, endBody->m_matrix, endOffset);
	m_ends[0].Set(startPosition.x, startPosition.y, startPosition.z, 0.0f);
	m_ends[1].Set(endPosition.x, endPosition.y, endPosition.z, 0.0f);
	Reset();
}

// FUNCTION: FLATOUT 0x004d1cf0
// name: inferred - lays the wire along an arc that hangs 0.75 below its ends, lets it settle for 300 steps the first time and starts from there.
// The original has inline assembly for the two ends, written in C++, stays OPEN
void Wire::Reset()
{
	if (!m_unk348)
	{
		m_unk348 = 1;
		Vector4 start;
		Vector4 end;
		TransformPoint(start, m_bodies[0]->m_matrix, m_ends[0]);
		TransformPoint(end, m_bodies[1]->m_matrix, m_ends[1]);
		float width = Vector3(start.x - end.x, start.y - end.y, start.z - end.z).Length();
		float half = width * 0.5f;
		float height = (half * half - 0.75f * 0.75f) * (1.0f / (2.0f * 0.75f));
		float arc = atanf(width / height * 0.5f) * 2.0f;
		m_length = (height + 0.75f) * arc;
		m_segmentLength = m_length * (1.0f / 17.0f);
		float angle = 1.57079637f - arc * 0.5f;
		float startCos = cosf(angle);
		float startSin = cosf(angle - 1.57079637f);
		float scaleY = 1.0f / (1.0f - startSin);
		float scaleX = 1.0f / (startCos + startCos);
		float step = arc * (1.0f / 17.0f);
		angle += step;
		for (int i = 0; i < 16; i++)
		{
			float offset = (startCos - cosf(angle)) * scaleX * 0.0f;	// evidence: the exe multiplies by 0, so all points begin below the first end
			Vector3 point(start.x + offset, start.y + offset, start.z + offset);
			point.y -= (cosf(angle - 1.57079637f) - startSin) * scaleY * 0.75f;
			m_points[i].Set(point.x, point.y, point.z, 0.0f);
			m_previous[i].Set(point.x, point.y, point.z, 0.0f);
			angle += step;
		}
		m_unk340 = 1;
		m_unk344 = 10.0f;
		for (int i = 0; i < 300; i++)
			Update(0.01f);
		for (int i = 0; i < 16; i++)
			m_rest[i] = m_points[i];
	}
	for (int i = 0; i < 16; i++)
	{
		m_points[i] = m_rest[i];
		m_previous[i] = m_rest[i];
	}
	m_unk340 = 0;
	m_unk344 = 0.0f;
}

// FUNCTION: FLATOUT 0x004d23c0
// name: inferred - gravity moves the points, then their distances are corrected 16 times. Rests 4 seconds after its bodies.
// The original has inline assembly for the two ends, written in C++, stays OPEN
void Wire::Update(float time)
{
	float gravity = time * time * -9.81f;
	for (int i = 0; i < 16; i++)
	{
		Vector4 point = m_points[i];
		Vector4 previous = m_previous[i];
		Vector3 step(point.x - previous.x, point.y - previous.y, point.z - previous.z);
		step *= 0.99f;
		step.y += gravity;
		m_points[i].x += step.x;
		m_points[i].y += step.y;
		m_points[i].z += step.z;
		m_previous[i] = point;
	}

	if ((m_bodies[0]->m_flags | m_bodies[1]->m_flags) & 1)
		m_unk344 = 4.0f;
	else
	{
		m_unk344 -= time;
		if (m_unk344 < 0.0f)
			m_unk340 = 0;
	}

	Vector4 start;
	Vector4 end;
	TransformPoint(start, m_bodies[0]->m_matrix, m_ends[0]);
	TransformPoint(end, m_bodies[1]->m_matrix, m_ends[1]);
	float square = m_segmentLength * m_segmentLength;
	for (int i = 0; i < 16; i++)
	{
		Vector3 d(m_points[0].x - start.x, m_points[0].y - start.y, m_points[0].z - start.z);
		float length = d.Length();
		float factor = -((length - m_segmentLength) / length);
		m_points[0].x += d.x * factor;
		m_points[0].y += d.y * factor;
		m_points[0].z += d.z * factor;
		for (int j = 0; j < 15; j++)
		{
			Vector4 &a = m_points[j];
			Vector4 &b = m_points[j + 1];
			Vector3 d(b.x - a.x, b.y - a.y, b.z - a.z);
			d *= square / (d.Dot(d) + square) - 0.5f;
			a.x -= d.x;
			a.y -= d.y;
			a.z -= d.z;
			b.x += d.x;
			b.y += d.y;
			b.z += d.z;
		}
		d = Vector3(m_points[15].x - end.x, m_points[15].y - end.y, m_points[15].z - end.z);
		length = d.Length();
		factor = -((length - m_segmentLength) / length);
		m_points[15].x += d.x * factor;
		m_points[15].y += d.y * factor;
		m_points[15].z += d.z * factor;
	}
}

// FUNCTION: FLATOUT 0x004c97c0
// name: inferred - "wiredummy_" and the name of an object with two digits: a wire hangs between the numbers that follow each other
void TrackObjects::CreateWires(const Dummy *dummies, int count)
{
	if (!count)
		return;
	const Dummy **sorted = (const Dummy **)_alloca(count * sizeof(Dummy *));
	for (int i = 0; i < count; i++)
		sorted[i] = &dummies[i];
	qsort(sorted, count, sizeof(Dummy *), CompareNodeNames);

	for (int i = 0; i < count - 1; i++)
	{
		if (g_loadingScreen)
			g_loadingScreen->Update();
		const Dummy *start = sorted[i];
		const Dummy *end = sorted[i + 1];
		int startLength = start->m_name.length();
		int endLength = end->m_name.length();
		if (startLength != endLength)
			continue;
		if (strnicmp(start->m_name.c_str(), "wiredummy_", 10) != 0)
			continue;
		if (strnicmp(start->m_name.c_str(), end->m_name.c_str(), startLength - 2) != 0)
			continue;
		int startNumber = atoi(start->m_name.c_str() + startLength - 2);
		int endNumber = atoi(end->m_name.c_str() + endLength - 2);
		if (endNumber != startNumber + 1)
			continue;

		JointTrackObject *startObject = NULL;
		JointTrackObject *endObject = NULL;
		const char *startName = start->m_name.c_str() + 10;
		const char *endName = end->m_name.c_str() + 10;
		JointTrackObject **last = m_jointObjects.End();
		for (JointTrackObject **p = m_jointObjects.Begin(); p != last; p++)
		{
			JointTrackObject *object = *p;
			if (stricmp(object->m_name.c_str(), startName) == 0)
				startObject = object;
			else if (stricmp(object->m_name.c_str(), endName) == 0)
				endObject = object;
		}
		if (startObject && endObject)
		{
			Wire *wire = new Wire;
			wire->Init(*(const Vector3 *)start->m_matrix.m[3], *(const Vector3 *)end->m_matrix.m[3], &startObject->m_body, &endObject->m_body);
			startObject->m_unk344 = wire;
			endObject->m_unk348 = wire;
			m_wires.Add(wire);
		}
	}
}
