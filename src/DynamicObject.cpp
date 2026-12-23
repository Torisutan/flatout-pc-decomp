// File name: inferred, see DynamicObject.h.
#include <string.h>
#include "Car.h"
#include "DynamicObject.h"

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
DynamicObject::DynamicObject(Car *car, ObjectNode *node, int a, int b, int c)
{
	Init(car, node);
	Unk30(a, b, c);
}

// FUNCTION: FLATOUT 0x00426e80
// name: inferred - destructor, stores the vtable 0x65dc88
DynamicObject::~DynamicObject()
{
	delete m_unk1C;
	delete m_unk20;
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
	m_unk28 = 0;
	m_unk68 = 0;
	m_unk18 = 0;
	m_unk1C = 0;
	m_unk20 = 0;
	m_unk24 = 0;
	m_parentNode = 0;
	m_damage = 0.0f;
	m_unk10 = 0;
	m_parts = 0;
	m_car = car;
	m_unk14 = node;
	m_node = node;
	m_body.m_unkA0 = 8;
	m_body.m_unkA4 = 28;
	m_startPosition = Vector3(node->m_matrix.m[3][0], node->m_matrix.m[3][1], node->m_matrix.m[3][2]);
	m_startMatrix = node->m_matrix;
	m_body.SetBox((node->m_boxMin + node->m_boxMax) * 0.5f, (node->m_boxMax - node->m_boxMin) * 0.5f);
	m_body.SetMatrix(node->m_matrix);
	m_body.m_object = this;
	m_body.m_applyForces = ApplyGravity;
	m_body.m_moved = UpdateNode;
	m_body.m_flags |= 4;
	m_body.m_unkA8 = m_car->m_body.m_unkA8;
}

// FUNCTION: FLATOUT 0x00427900
// name: inferred - third virtual function, finds the parent by its name and makes the start matrix relative to it
void DynamicObject::Unk8(const Array<DynamicObject *> &objects, int a, int b)
{
	if (m_parentName.size() > 0)
	{
		DynamicObject *parent = 0;
		for (DynamicObject **p = objects.m_begin; p != objects.m_end; p++)
		{
			if (stricmp((*p)->m_node->m_name.c_str(), m_parentName.c_str()) == 0)
			{
				parent = *p;
				break;
			}
		}
		if (!parent)
			FatalError("Cannot find parent object %s for %s", m_parentName.c_str(), m_node->m_name.c_str());
		m_parentNode = parent->m_node;
		Matrix inverse;
		inverse.SetRigidInverse(parent->m_startMatrix);
		Matrix matrix;
		matrix.SetProduct(m_startMatrix, inverse);
		m_startMatrix = matrix;
		m_startPosition = Vector3(matrix.m[3][0], matrix.m[3][1], matrix.m[3][2]);
		m_node->m_matrix = m_startMatrix;
		SetTranslation(m_node->m_matrix, m_startPosition);
	}
}

// FUNCTION: FLATOUT 0x004286a0
// name: inferred - tenth virtual function, adds up the strength of the contacts, enough of them break the object
void DynamicObject::Unk24(const Array<Contact> &contacts)
{
	if (m_unk10 <= 1 && contacts.m_end != contacts.m_begin)
	{
		CollectContacts(g_contacts, contacts);
		if (m_parts && g_contacts.GetCount())
			DamageParts(g_contacts, 0, m_parts);
		for (Contact *contact = g_contacts.m_begin; contact != g_contacts.m_end; contact++)
		{
			m_damage += contact->m_strength;
			if (m_damage > m_unk364)
			{
				Unk2C();
				break;
			}
			if (m_unk28 && m_unk10 == 0 && m_damage > m_unk35C)
				Unk28();
		}
		g_contacts.Clear();
	}
}

// FUNCTION: FLATOUT 0x00428790
// name: inferred - callback of the body, 0x426f30 stores its address; adds -9.81 * mass to the force
void ApplyGravity(void *world, void *object)
{
	RigidBody &body = ((DynamicObject *)object)->m_body;
	body.m_force = Vector3(body.m_force.x, body.m_force.y + body.m_mass * -9.81f, body.m_force.z);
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
	m_body.m_unkA8 = m_car->m_body.m_unkA8;
	m_damage = 0.0f;
	if (m_parts)
	{
		for (ObjectPart **p = m_parts->m_parts.m_begin; p != m_parts->m_parts.m_end; p++)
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

// FUNCTION: FLATOUT 0x0042f3c0
// name: inferred - deletes all parts
ObjectParts::~ObjectParts()
{
	int count = m_parts.m_end - m_parts.m_begin;
	for (int i = 0; i < count; i++)
		delete m_parts.m_begin[i];
}

// FUNCTION: FLATOUT 0x004ab9d0
// name: inferred - the list of the joints is the only member with a destructor
RigidBody::~RigidBody()
{
}

// FUNCTION: FLATOUT 0x004ab9e0
// name: inferred - stops the body, position and rotation become those of the update before
void RigidBody::ClearMotion()
{
	m_speed.Clear();
	m_unk120.Clear();
	m_force.Clear();
	m_unk140.Clear();
	m_unk15C = 0.0f;
	m_previousPosition.x = m_matrix.m[3][0];
	m_previousPosition.y = m_matrix.m[3][1];
	m_previousPosition.z = m_matrix.m[3][2];
	m_previousRotation.x = m_rotation.x;
	m_previousRotation.y = m_rotation.y;
	m_previousRotation.z = m_rotation.z;
	m_previousRotation.w = m_rotation.w;
}

// FUNCTION: FLATOUT 0x004ac3b0
// name: inferred - chains the links of all joints from the first to the last
void RigidBody::CollectLinks()
{
	m_lastLink = NULL;
	for (ListNode<JointLink *> *node = m_links.m_next; node != &m_links; node = node->m_next)
	{
		JointLink *link = node->m_item;
		link->m_unk8 = m_lastLink;
		link->m_joint->m_unkC = 0;
		link->m_unkC = NULL;
		m_lastLink = link;
	}
}

// FUNCTION: FLATOUT 0x004ac3f0
// name: inferred - takes the entry of the joint out of the list of the body
void RigidBody::RemoveLink(JointLink *link)
{
	ListNode<JointLink *> *node = m_links.Find(link);
	if (node != &m_links)
		m_links.Remove(node);
}

// FUNCTION: FLATOUT 0x004aa860
// name: inferred - destructor, 0x4ad4f0 calls it last
CollisionSpace::~CollisionSpace()
{
	m_pool.FreeBlocks();
}

// FUNCTION: FLATOUT 0x004ad4f0
// name: inferred - destructor, only the members are destroyed
PhysicsWorld::~PhysicsWorld()
{
}

// FUNCTION: FLATOUT 0x004ad610
// name: inferred - the body is no longer simulated
void PhysicsWorld::Remove(RigidBody *body)
{
	if (body->m_flags & 0x200)
	{
		body->Unk4ad720();
		Unk4aada0(body->m_unk40);
		body->m_flags &= ~0x200;
		if (body->m_flags & 0x1000)
		{
			body->m_flags &= ~0x1000;
			RigidBody **p = m_unkD0.m_begin;
			while (p != m_unkD0.m_end && *p != body)
				p++;
			RemovePointer(m_unkD0, p);
		}
	}
}

// FUNCTION: FLATOUT 0x004c1900
// name: inferred - gives the place of the node back, nodes with flag 1 are in a second list
void ActiveNodes::Remove(ObjectNode *node)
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
		ObjectNode **p = g_flaggedNodes.Begin();
		while (p != g_flaggedNodes.End() && *p != node)
			p++;
		if (p != g_flaggedNodes.End())
			g_flaggedNodes.Erase(p);
	}
}

// FUNCTION: FLATOUT 0x004ef870
// name: inferred - takes the node out of the list of its parent
void ObjectNode::Detach()
{
	if (!m_parent)
		return;
	if (m_parent->m_firstChild == this)
		m_parent->m_firstChild = m_next;
	else
	{
		for (ObjectNode *node = m_parent->m_firstChild; node->m_next; node = node->m_next)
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

// FUNCTION: FLATOUT 0x004ad6b0
// name: inferred - a body that rests is only in the list of the sleeping ones
void PhysicsWorld::PutToSleep(RigidBody *body)
{
	if (body->m_flags & 1)
		return;
	body->m_flags |= 1;
	body->m_sleepingNode = m_sleeping.Add(body);
}

// FUNCTION: FLATOUT 0x004adae0
// name: inferred - gives all nodes back, the list is empty after it
JointList::~JointList()
{
}
