// File name: inferred, see TrackObject.h.
#include "TrackObject.h"
#include "Ragdoll.h"

// FUNCTION: FLATOUT 0x004c4e60
// name: inferred - moments of inertia of a solid box, all sides are twice the half sizes; "Inertia" 1 in the scripts
void GetBoxInertia(Vector3 &inertia, const Vector3 &halfSize, float mass)
{
	float width = halfSize.x * 2.0f;
	float height = halfSize.y * 2.0f;
	float depth = halfSize.z * 2.0f;
	float depthSquared = depth * depth;
	float heightSquared = height * height;
	float widthSquared = width * width;
	inertia.x = (depthSquared + heightSquared) * mass * (1.0f / 12.0f);
	inertia.y = (depthSquared + widthSquared) * mass * (1.0f / 12.0f);
	inertia.z = (widthSquared + heightSquared) * mass * (1.0f / 12.0f);
}

// FUNCTION: FLATOUT 0x004c4ec0
// name: inferred - moments of inertia of a solid cylinder that stands upright; "Inertia" 2 in the scripts
void GetCylinderInertia(Vector3 &inertia, const Vector3 &halfSize, float mass)
{
	float height = halfSize.y * 2.0f;
	float radius = (halfSize.x * 2.0f + halfSize.z * 2.0f) * 0.25f;
	float moment = radius * radius * mass;
	inertia.x = height * height * mass * (1.0f / 12.0f) + moment * 0.25f;
	inertia.y = moment * 0.5f;
	inertia.z = inertia.x;
}

// FUNCTION: FLATOUT 0x004c4f10
// name: inferred - moments of inertia of an upright tube, the inner radius is three quarters of the outer one; "Inertia" 4 in the scripts
void GetTubeInertia(Vector3 &inertia, const Vector3 &halfSize, float mass)
{
	float height = halfSize.y * 2.0f;
	float radius = (halfSize.x * 2.0f + halfSize.z * 2.0f) * 0.25f;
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

// FUNCTION: FLATOUT 0x004c5970
// name: inferred - fourth virtual function, called by the body through 0x4c5a50; adds -9.81 * mass to the force
void TrackObject::ApplyForces(float time)
{
	m_body.m_force = Vector3(m_body.m_force.x, m_body.m_mass * -9.81f + m_body.m_force.y, m_body.m_force.z);
}

// FUNCTION: FLATOUT 0x004c59b0
// name: inferred - third virtual function, puts the body at rest to its start position
void TrackObject::Reset()
{
	Matrix matrix;
	matrix.SetFromQuaternion(m_startRotation);
	SetTranslation(matrix, m_startPosition);
	matrix.m[3][3] = 1.0f;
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

// FUNCTION: FLATOUT 0x004c9100
// name: inferred - frees everything that 0x4ca150 has made, the wires are plain memory
TrackObjects::~TrackObjects()
{
	delete[] m_buffers;
	delete[] m_unk118;
	delete[] m_unkF4;
	delete[] m_unkF0;
	delete[] m_unkE0;
	delete[] m_parts;
	delete[] m_unkE4;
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
	m_folders[0] = a;
	m_folders[1] = b;
	m_folders[2] = c;
}

// FUNCTION: FLATOUT 0x004c9430
// name: inferred - gives the nodes of all objects to the scene and their bodies to the simulation
void TrackObjects::Show(ActiveNodes *nodes, PhysicsWorld *physics, void *a, void *b)
{
	for (TrackObject **p = m_objects.Begin(); p != m_objects.End(); p++)
	{
		TrackObject *object = *p;
		ObjectNode *node = object->m_node;
		nodes->m_list.Add(node, object->m_radius);
		physics->Add(&object->m_body);
		ObjectState *state = &object->m_state;
		if (a)
		{
			Unk4c0900(b, state, a);
			node->m_unkC = (state->m_unk2 << 8 | state->m_unk1) << 16 | 1;
		}
	}
}

// FUNCTION: FLATOUT 0x004c94d0
// name: inferred - takes the nodes and bodies back that Show gave away, 0x465910 calls it when the race is deleted
void TrackObjects::Hide(ActiveNodes *nodes, PhysicsWorld *physics)
{
	TrackObject **end = m_objects.End();
	for (TrackObject **p = m_objects.Begin(); p != end; p++)
	{
		TrackObject *object = *p;
		nodes->Remove(object->m_node);
		physics->Remove(&object->m_body);
	}
}

// FUNCTION: FLATOUT 0x004c95e0
// name: inferred - the type in the script of the object decides about its class, "dynamic object" is the word in the error text
TrackObject *TrackObjects::Create(const char *name, LuaState *lua, ObjectNode *node, const char *dummyName, const Matrix &matrix, int group, const Dummy *dummies, int dummyCount)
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
		bodies->m_bodies[bodies->m_count] = &object->m_body;
		bodies->m_count++;
		object->m_body.m_group = bodies;
	}
	m_objects.Add(object);
	return object;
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

// FUNCTION: FLATOUT 0x004d5920
// name: inferred - callback of the body, 0x4d5290 stores its address; sets two values in both partners
void DetachPartners(float time, void *object)
{
	JointTrackObject *jointObject = (JointTrackObject *)object;
	JointPartner *partner = jointObject->m_unk344;
	if (partner)
	{
		partner->m_unk340 = 1;
		partner->m_unk344 = 4.0f;
	}
	partner = jointObject->m_unk348;
	if (partner)
	{
		partner->m_unk340 = 1;
		partner->m_unk344 = 4.0f;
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
