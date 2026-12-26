// File name: inferred, see DynamicObject.h.
#include <string.h>
#include "Car.h"
#include "Camera.h"
#include "DynamicObject.h"
#include "LuaTable.h"
#include "NodeTree.h"
#include "RenderDevice.h"
#include "VectorTools.h"

PointerList<SceneNode *> g_flaggedNodes(8192);

// FUNCTION: FLATOUT 0x00417180
// name: inferred - constructor without arguments, stores the vtable 0x65dc88
DynamicObject::DynamicObject()
{
}

// FUNCTION: FLATOUT 0x00417b10
// name: inferred - seventh virtual function, draws the node with the state
void DynamicObject::Show(ObjectState *state)
{
	if (m_unk10 != 3)
		g_scene->m_nodes.m_list.Add(m_node, -1.0f);
	m_node->m_state = state;
}

// FUNCTION: FLATOUT 0x00426df0
// name: inferred - constructor with the owner and the node of the object
DynamicObject::DynamicObject(Car *car, ObjectNode *node, LuaState *lua, const Dummy *dummies, int numDummies)
{
	Init(car, node);
	Load(lua, dummies, numDummies);
}

// FUNCTION: FLATOUT 0x00426e80
// name: inferred - destructor, stores the vtable 0x65dc88
DynamicObject::~DynamicObject()
{
	delete m_nodeParts[0];
	delete m_nodeParts[1];
}

// FUNCTION: FLATOUT 0x00426f00
// name: inferred - second virtual function of the class, only stores the vector
void DynamicObject::SetUnk34C(const Vector3 &value)
{
	m_unk34C = value;
}

// FUNCTION: FLATOUT 0x00426f30
// name: inferred - called by both constructors, sets the defaults and takes box and position of the body from the node
void DynamicObject::Init(Car *car, ObjectNode *node)
{
	m_joints[0].m_isUsed = 0;
	m_joints[1].m_isUsed = 0;
	m_nodes[1] = 0;
	m_nodeParts[0] = 0;
	m_nodeParts[1] = 0;
	m_unk24 = 0;
	m_parentNode = 0;
	m_damage = 0.0f;
	m_unk10 = 0;
	m_parts = 0;
	m_car = car;
	m_nodes[0] = node;
	m_node = node;
	m_body.m_shape.m_category = 8;
	m_body.m_shape.m_mask = 28;
	m_startPosition = *(const Vector3 *)node->m_matrix.m[3];
	m_startMatrix = node->m_matrix;
	m_body.SetBox((node->m_boxMin + node->m_boxMax) * 0.5f, (node->m_boxMax - node->m_boxMin) * 0.5f);
	m_body.SetMatrix(node->m_matrix);
	m_body.m_object = this;
	m_body.m_applyForces = ApplyGravity;
	m_body.m_moved = UpdateNode;
	m_body.SetFlags(4);
	m_body.m_shape.m_group = m_car->m_body.m_shape.m_group;
}

// FUNCTION: FLATOUT 0x004270c0
// name: inferred - last virtual function, reads mass, strength and joints from the script table with the name of the node
void DynamicObject::Load(LuaState *lua, const Dummy *dummies, int numDummies)
{
	LuaStackGuard guard(lua->m_state);
	LuaValue table = lua->GetGlobal(m_node->m_name.c_str());
	if (table.IsNil())
		FatalError("cannot find panel: %s", m_node->m_name.c_str());
	m_body.SetMass(table.GetFloat("Mass"));
	Vector3 size = m_body.m_box.m_halfSize + m_body.m_box.m_halfSize;
	if (size.x < 0.1f)
		size.x = 0.1f;
	if (size.y < 0.1f)
		size.y = 0.1f;
	if (size.z < 0.1f)
		size.z = 0.1f;
	float carMass = m_car->m_body.m_mass;
	m_body.SetInertia(Vector3((size.y * size.y + size.z * size.z) * m_body.m_mass * (1.0f / 12.0f),
		(size.x * size.x + size.z * size.z) * m_body.m_mass * (1.0f / 12.0f),
		(size.x * size.x + size.y * size.y) * m_body.m_mass * (1.0f / 12.0f)));
	Vector2 crashMomentum = table.GetVector2("CrashMomentum");
	m_crashMomentum.x = crashMomentum.x * carMass;
	m_crashMomentum.y = crashMomentum.y * carMass;
	SetCrashVolume(table.GetVector2("CrashVolume"));
	m_crashNominal = table.GetFloat("CrashNominal") * carMass;
	const Vector2 &unlockMomentum = table.GetVector2("UnlockMomentum");
	m_unlockMomentum.x = unlockMomentum.x * carMass;
	m_unlockMomentum.y = unlockMomentum.y * carMass;
	m_releaseMomentum = table.GetFloat("ReleaseMomentum") * carMass;
	if (!table["Parent"].IsNil())
		m_parentName = table.GetString("Parent");
	if (!table["Joints"].IsNil())
	{
		LuaValue joints = table["Joints"];
		for (int i = 0, count = joints.GetCount(); i < count; i++)
		{
			LuaValue entry = joints[i + 1];
			m_joints[i].m_isUsed = 1;
			const char *name = entry.GetString("Position");
			const Dummy *dummy = NULL;
			for (int j = 0; j < numDummies; j++)
			{
				if (strcmp(name, dummies[j].m_name.c_str()) == 0)
				{
					dummy = &dummies[j];
					break;
				}
			}
			if (!dummy)
				FatalError("Cannot find dummy %s for panel %s", name, m_node->m_name.c_str());
			m_joints[i].m_position = *(const Vector3 *)dummy->m_matrix.m[3];
			Vector3 offset = m_joints[i].m_position - m_startPosition;
			float x = offset.Dot(*(const Vector3 *)m_startMatrix.m[0]);
			float y = offset.Dot(*(const Vector3 *)m_startMatrix.m[1]);
			float z = offset.Dot(*(const Vector3 *)m_startMatrix.m[2]);
			const ObjectNode *node = m_node;
			if (x < node->m_boxMin.x + 0.03f)
				x = node->m_boxMin.x + 0.03f;
			if (x > node->m_boxMax.x - 0.03f)
				x = node->m_boxMax.x - 0.03f;
			if (y < node->m_boxMin.y + 0.03f)
				y = node->m_boxMin.y + 0.03f;
			if (y > node->m_boxMax.y - 0.03f)
				y = node->m_boxMax.y - 0.03f;
			if (z < node->m_boxMin.z + 0.03f)
				z = node->m_boxMin.z + 0.03f;
			if (z > node->m_boxMax.z - 0.03f)
				z = node->m_boxMax.z - 0.03f;
			m_joints[i].m_position = m_startPosition;
			m_joints[i].m_position += *(const Vector3 *)m_startMatrix.m[0] * x;
			m_joints[i].m_position += *(const Vector3 *)m_startMatrix.m[1] * y;
			m_joints[i].m_position += *(const Vector3 *)m_startMatrix.m[2] * z;
			m_joints[i].m_minAngle = entry.GetVector3("MinAngle");
			m_joints[i].m_maxAngle = entry.GetVector3("MaxAngle");
			m_joints[i].m_restAngle = entry.GetVector3("RestAngle");
			m_joints[i].m_stiffness = entry.GetVector3("Stiffness");
			m_joints[i].m_minAngle *= 3.14159265f / 180.0f;
			m_joints[i].m_maxAngle *= 3.14159265f / 180.0f;
			m_joints[i].m_restAngle *= 3.14159265f / 180.0f;
		}
	}
}

// FUNCTION: FLATOUT 0x00427900
// name: inferred - third virtual function, finds the parent by its name and makes the start matrix relative to it
void DynamicObject::Unk8(const PointerList<DynamicObject *> &objects, const Dummy *dummies, int numDummies)
{
	if (m_parentName.size() > 0)
	{
		DynamicObject *parent = 0;
		for (DynamicObject **p = objects.Begin(); p != objects.End(); p++)
		{
			DynamicObject *object = *p;
			if (stricmp(object->m_node->m_name.c_str(), m_parentName.c_str()) == 0)
			{
				parent = object;
				break;
			}
		}
		if (!parent)
			FatalError("Cannot find parent object %s for %s", m_parentName.c_str(), m_node->m_name.c_str());
		m_parentNode = parent->m_node;
		const Matrix &start = parent->m_startMatrix;
		Matrix inverse;
		inverse.SetInverseColumn(0, start);
		inverse.SetInverseColumn(1, start);
		inverse.SetInverseColumn(2, start);
		inverse.SetLastColumn();
		Matrix matrix;
		matrix.SetProduct(m_startMatrix, inverse);
		m_startMatrix = matrix;
		m_startPosition = Vector3(matrix.m[3][0], matrix.m[3][1], matrix.m[3][2]);
		m_node->m_matrix = m_startMatrix;
		SetTranslation(m_node->m_matrix, m_startPosition);
	}
}

// FUNCTION: FLATOUT 0x00427b60
// name: inferred - collects the contacts of the car that are strong and near enough for this object, moved into its space.
// The original has inline assembly for the moved point and normal, written in C++, stays OPEN
void DynamicObject::CollectContacts(Array<Contact> &result, const Array<Contact> &contacts)
{
	const Contact *contact = contacts.m_begin;
	if (contacts.m_end == contact)
		return;
	const Matrix &world = m_node->m_worldMatrix;
	Matrix inverse;
	inverse.SetInverseColumn(0, world);
	inverse.SetInverseColumn(1, world);
	inverse.SetInverseColumn(2, world);
	inverse.SetLastColumn();
	Matrix matrix;
	matrix.SetProduct(m_car->m_rootNode->m_worldMatrix, inverse);
	for (; contact != contacts.m_end; contact++)
	{
		if (contact->m_strength >= m_crashMomentum.x)
		{
			Contact moved;
			TransformPoint(moved.m_position, matrix, contact->m_position);
			float radius;
			if (contact->m_strength > m_crashMomentum.y)
				radius = m_crashVolume.y;
			else
				radius = (m_crashVolume.y - m_crashVolume.x) * (contact->m_strength - m_crashMomentum.x) / (m_crashMomentum.y - m_crashMomentum.x) + m_crashVolume.x;

			// distance from the box of the body
			float distance = 0.0f;
			float x = fabsf(m_body.m_box.m_center.x - moved.m_position.x) - m_body.m_box.m_halfSize.x;
			if (x > 0.0f)
				distance = x * x;
			float y = fabsf(m_body.m_box.m_center.y - moved.m_position.y) - m_body.m_box.m_halfSize.y;
			if (y > 0.0f)
				distance += y * y;
			float z = fabsf(m_body.m_box.m_center.z - moved.m_position.z) - m_body.m_box.m_halfSize.z;
			if (z > 0.0f)
				distance += z * z;
			if (distance < radius * radius)
			{
				Rotate(moved.m_normal, matrix, contact->m_normal);
				moved.m_strength = contact->m_strength;
				moved.m_otherBody = contact->m_otherBody;
				result.Add(moved);
			}
		}
	}
}

// FUNCTION: FLATOUT 0x00427e90
// name: inferred - ninth virtual function, a loose object swings about its joint: the change of speed at the joint, its weight and the springs turn it
// within the limits, more of them the more it is damaged.
// The original has inline assembly for the turned vectors and the cross products, written in C++, stays OPEN
void DynamicObject::Unk20(PhysicsWorld *world, float time)
{
	if (m_unk10 != 1)
		return;
	float looseness = (m_damage - m_unlockMomentum.x) / (m_unlockMomentum.y - m_unlockMomentum.x);
	if (looseness > 1.0f)
		looseness = 1.0f;
	const RigidBody &carBody = m_car->m_body;
	const PanelJoint &joint = m_joints[0];

	// speed of the joint and the force that its change puts on the object
	Vector3 arm;
	Rotate(arm, carBody.m_matrix, joint.m_position);
	Vector3 speed;
	SetCross(speed, carBody.m_unk120, arm);
	speed += carBody.m_speed;
	float factor = m_body.m_mass / time;
	Vector3 force = (speed - m_unkB4) * factor;
	force.y += m_body.m_mass * 9.81f;
	m_unkB4 = speed;
	Vector3 localForce;
	RotateInverse(localForce, carBody.m_matrix, force);
	Vector3 lever = joint.m_position - m_startPosition;
	Vector3 torque;
	SetCross(torque, lever, localForce);
	torque.x *= m_body.m_inverseInertia.x;
	torque.y *= m_body.m_inverseInertia.y;
	torque.z *= m_body.m_inverseInertia.z;
	m_unkA8 += torque * time;
	if (m_unkA8.x < -3.0f)
		m_unkA8.x = -3.0f;
	else if (m_unkA8.x > 3.0f)
		m_unkA8.x = 3.0f;
	if (m_unkA8.y < -3.0f)
		m_unkA8.y = -3.0f;
	else if (m_unkA8.y > 3.0f)
		m_unkA8.y = 3.0f;
	if (m_unkA8.z < -3.0f)
		m_unkA8.z = -3.0f;
	else if (m_unkA8.z > 3.0f)
		m_unkA8.z = 3.0f;
	m_unkA8 *= 1.0f - time * 0.1f;

	// the springs, m_unkC0 holds the three angles and m_unkA8 their speeds
	Vector3 minAngle = joint.m_minAngle * looseness;
	Vector3 maxAngle = joint.m_maxAngle * looseness;
	Vector3 restAngle = joint.m_restAngle * looseness;
	Vector3 pull = m_unkC0 - restAngle;
	pull.x *= joint.m_stiffness.x;
	pull.y *= joint.m_stiffness.y;
	pull.z *= joint.m_stiffness.z;
	m_unkA8 -= pull;
	m_unkC0 += m_unkA8 * time;
	if (m_unkC0.x < minAngle.x)
	{
		m_unkC0.x = minAngle.x;
		if (m_unkA8.x < 0.0f)
			m_unkA8.x *= -0.5f;
	}
	else if (m_unkC0.x > maxAngle.x)
	{
		m_unkC0.x = maxAngle.x;
		if (m_unkA8.x > 0.0f)
			m_unkA8.x *= -0.5f;
	}
	if (m_unkC0.y < minAngle.y)
	{
		m_unkC0.y = minAngle.y;
		if (m_unkA8.y < 0.0f)
			m_unkA8.y *= -0.5f;
	}
	else if (m_unkC0.y > maxAngle.y)
	{
		m_unkC0.y = maxAngle.y;
		if (m_unkA8.y > 0.0f)
			m_unkA8.y *= -0.5f;
	}
	if (m_unkC0.z < minAngle.z)
	{
		m_unkC0.z = minAngle.z;
		if (m_unkA8.z < 0.0f)
			m_unkA8.z *= -0.5f;
	}
	else if (m_unkC0.z > maxAngle.z)
	{
		m_unkC0.z = maxAngle.z;
		if (m_unkA8.z > 0.0f)
			m_unkA8.z *= -0.5f;
	}

	// the node turns about the joint
	Matrix rotation;
	rotation.SetFromAngles(m_unkC0.x, m_unkC0.y, m_unkC0.z);
	Vector3 distance = m_startPosition - joint.m_position;
	Vector3 localDistance;
	RotateInverse(localDistance, m_startMatrix, distance);
	m_node->m_matrix.SetRotationProduct(m_startMatrix, rotation);
	Vector3 place;
	Rotate(place, m_node->m_matrix, localDistance);
	place += joint.m_position;
	SetTranslation(m_node->m_matrix, place);
}

// FUNCTION: FLATOUT 0x004286a0
// name: inferred - tenth virtual function, adds up the strength of the contacts, enough of them break the object
void DynamicObject::Unk24(const Array<Contact> &contacts)
{
	if (m_unk10 <= 1 && contacts.m_end != contacts.m_begin)
	{
		CollectContacts(g_contacts, contacts);
		if (m_parts && g_contacts.GetCount())
			m_parts->Damage(g_contacts, 0);
		for (Contact *contact = g_contacts.m_begin; contact != g_contacts.m_end; contact++)
		{
			m_damage += contact->m_strength;
			if (m_damage > m_releaseMomentum)
			{
				Unk2C();
				break;
			}
			if (m_joints[0].m_isUsed && m_unk10 == 0 && m_damage > m_unlockMomentum.x)
				Unk28();
		}
		g_contacts.Clear();
	}
}

// FUNCTION: FLATOUT 0x00428790
// name: inferred - callback of the body, 0x426f30 stores its address; adds -9.81 * mass to the force
void ApplyGravity(float time, void *object)
{
	RigidBody &body = ((DynamicObject *)object)->m_body;
	body.m_force += Vector3(0.0f, body.m_mass * -9.81f, 0.0f);
}

// FUNCTION: FLATOUT 0x004287d0
// name: inferred - callback of the body, 0x426f30 stores its address; the node follows the body.
// The original has inline assembly for the place, written in C++, stays OPEN
void UpdateNode(float time, void *object)
{
	DynamicObject *dynamicObject = (DynamicObject *)object;
	ObjectNode *node = dynamicObject->m_node;
	const RigidBody &body = dynamicObject->m_body;
	AddFlaggedNode(node);
	node->m_matrix = body.m_matrix;
	node->m_worldMatrix = body.m_matrix;
	node->m_flags |= 0x200;
	if (dynamicObject->m_unk10 == 2)
	{
		dynamicObject->m_state.m_unk0 = true;
		TransformPoint(dynamicObject->m_state.m_unk8, body.m_matrix, body.m_box.m_center);
	}
}

// FUNCTION: FLATOUT 0x004288f0
// name: inferred - fourth virtual function, puts a moved object back to its start position and clears its three vectors
void DynamicObject::Reset()
{
	m_state.m_unk0 = true;
	m_state.m_unk4 = 0;
	if (m_unk10 == 1)
	{
		m_node->m_matrix = m_startMatrix;
		SetTranslation(m_node->m_matrix, m_startPosition);
		m_unkC0.Clear();
		m_unkA8.Clear();
		m_unkB4.Clear();
	}
}

// FUNCTION: FLATOUT 0x00428980
// name: inferred - eleventh virtual function, the object gets loose and starts with the speed that the car has at its place.
// The original has inline assembly for the cross product, written in C++, stays OPEN
void DynamicObject::Unk28()
{
	m_unk10 = 1;
	m_unkA8.Clear();
	m_unkC0.Clear();
	const RigidBody &carBody = m_car->m_body;
	Vector3 distance = *(const Vector3 *)m_node->m_worldMatrix.m[3] - *(const Vector3 *)carBody.m_matrix.m[3];
	SetCross(m_unkB4, carBody.m_unk120, distance);
	m_unkB4 += carBody.m_speed;
}

// FUNCTION: FLATOUT 0x00428a70
// name: inferred - twelfth virtual function, the object leaves the car and is simulated on its own, see 0x42d1b0.
// The original has inline assembly for the cross product, written in C++, stays OPEN
void DynamicObject::Unk2C()
{
	m_unk10 = 2;
	m_body.m_shape.m_group = 0;
	m_node->Detach();
	m_node->m_flags &= ~2;
	m_body.SetMatrix(m_node->m_worldMatrix);
	PhysicsWorld *world = g_scene->m_physics;
	world->SetStartShape(&m_car->m_body.m_shape);
	world->Add(&m_body);
	world->Activate(&m_body);
	const RigidBody &carBody = m_car->m_body;
	Vector3 distance = *(const Vector3 *)m_node->m_worldMatrix.m[3] - *(const Vector3 *)carBody.m_matrix.m[3];
	Vector3 speed;
	SetCross(speed, carBody.m_unk120, distance);
	speed += carBody.m_speed;
	m_body.m_speed = speed;
	m_node->m_state = &m_state;
}

// FUNCTION: FLATOUT 0x00428c00
// name: inferred - fifth virtual function, puts the node to the start position and back into the tree
void DynamicObject::ShowAtStart()
{
	ObjectNode *node = m_node;
	node->m_matrix = m_startMatrix;
	SetTranslation(node->m_matrix, m_startPosition);
	node->SetParent(m_parentNode ? m_parentNode : m_car->m_rootNode);
}

// FUNCTION: FLATOUT 0x00428c80
// name: inferred - sixth virtual function, puts the object back for a new race
void DynamicObject::Unk14(ObjectState *state)
{
	m_body.m_shape.m_group = m_car->m_body.m_shape.m_group;
	m_damage = 0.0f;
	if (m_parts)
	{
		for (ObjectPart **p = m_parts->m_parts.Begin(), **end = m_parts->m_parts.End(); p != end; p++)
			(*p)->Reset();
	}
	ShowAtStart();
	if (m_unk10 == 3)
		g_scene->m_nodes.m_list.Add(m_node, -1.0f);
	else if (m_unk10 == 2)
		g_scene->m_physics->Remove(&m_body);
	m_unk10 = 0;
	if (state)
		m_node->m_state = state;
	Reset();
}

// FUNCTION: FLATOUT 0x00428d30
// name: inferred - eighth virtual function, the node is no longer drawn and the body no longer simulated
void DynamicObject::Hide()
{
	g_scene->m_nodes.Remove(m_node);
	if (m_unk10 == 2)
		g_scene->m_physics->Remove(&m_body);
}

// FUNCTION: FLATOUT 0x004c1900
// name: inferred - gives the place of the node back, nodes with flag 1 are in a second list
void ActiveNodes::Remove(SceneNode *node)
{
	NodePlace *place = node->m_place;
	if (place)
	{
		m_list.Remove(place);
		m_list.m_pool.Put(place);
		node->m_place = 0;
	}
	if (node->m_flags & 1)
	{
		SceneNode **p = g_flaggedNodes.Begin();
		while (p != g_flaggedNodes.End() && *p != node)
			p++;
		if (p != g_flaggedNodes.End())
			g_flaggedNodes.Erase(p);
	}
}

// FUNCTION: FLATOUT 0x004ef4e0
// name: inferred - destructor, stores the vtable; forgets the node in the list of the nodes with flag 1
SceneNode::~SceneNode()
{
	if (m_flags & 1)
	{
		SceneNode **p = g_flaggedNodes.Begin();
		while (p != g_flaggedNodes.End() && *p != this)
			p++;
		if (p != g_flaggedNodes.End())
			g_flaggedNodes.Erase(p);
	}
}

// FUNCTION: FLATOUT 0x004ef570
// name: inferred - puts the parts of the model for the distance into the lists of things to draw
void ObjectNode::Draw(const CameraView *view, int a, DrawList *lists)
{
	int sortKey = m_unkC;
	if (m_flags & 2)
		return;
	Vector4 delta;
	delta.x = m_worldMatrix.m[3][0] - view->m_worldMatrix.m[3][0];
	delta.y = m_worldMatrix.m[3][1] - view->m_worldMatrix.m[3][1];
	delta.z = m_worldMatrix.m[3][2] - view->m_worldMatrix.m[3][2];
	Model *model = m_lods.Select((delta.x * delta.x + delta.y * delta.y + delta.z * delta.z) * view->m_unk11C);
	if (!model)
		return;
	ModelUpdater *updater = model->m_updater;
	if (updater)
		updater->Update(g_renderDevice->m_numFrames, this, model, view);
	DrawEntry entry;
	entry.m_distance = delta.x * view->m_worldMatrix.m[2][0] + delta.y * view->m_worldMatrix.m[2][1] + delta.z * view->m_worldMatrix.m[2][2];
	entry.m_unkC = sortKey;
	DrawCall **part;
	if (m_bones.m_matrices)
	{
		entry.m_place = &m_bones;
		for (part = model->m_parts.m_begin; part != model->m_parts.m_end; part++)
		{
			entry.m_call = *part;
			lists[SKIN_LAYER].Add(entry);
		}
	}
	else
	{
		entry.m_place = &m_worldMatrix;
		for (part = model->m_parts.m_begin; part != model->m_parts.m_end; part++)
		{
			entry.m_call = *part;
			lists[(*part)->m_layer].Add(entry);
		}
	}
}

// FUNCTION: FLATOUT 0x004ef720
// name: inferred - constructor, a node without parent and children at the origin
Dummy::Dummy()
{
	m_unk4 = 0;
	m_flags = 0;
	m_place = NULL;
	m_next = NULL;
	m_parent = NULL;
	m_firstChild = NULL;
	m_unkC = 0;
	m_matrix.Reset();
	m_worldMatrix.SetIdentity();
	m_center.Clear();
	m_radius = 0.0f;
	m_boxMin.Clear();
	m_boxMax.Clear();
}

// FUNCTION: FLATOUT 0x004ef820
// name: inferred - destructor, stores the vtable
Dummy::~Dummy()
{
}

// FUNCTION: FLATOUT 0x004ef870
// name: inferred - takes the node out of the list of its parent
void Dummy::Detach()
{
	if (!m_parent)
		return;
	if (m_parent->m_firstChild == this)
		m_parent->m_firstChild = m_next;
	else
	{
		for (Dummy *node = m_parent->m_firstChild; node->m_next; node = node->m_next)
		{
			if (node->m_next == this)
			{
				node->m_next = m_next;
				break;
			}
		}
	}
	m_parent = 0;
	m_next = 0;
}
