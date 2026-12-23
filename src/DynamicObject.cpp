// File name: inferred, see DynamicObject.h.
#include <string.h>
#include "Car.h"
#include "Camera.h"
#include "DynamicObject.h"
#include "RenderDevice.h"

int g_lastShapeGroup;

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
	m_body.m_shape.m_category = 8;
	m_body.m_shape.m_mask = 28;
	m_startPosition = Vector3(node->m_matrix.m[3][0], node->m_matrix.m[3][1], node->m_matrix.m[3][2]);
	m_startMatrix = node->m_matrix;
	m_body.SetBox((node->m_boxMin + node->m_boxMax) * 0.5f, (node->m_boxMax - node->m_boxMin) * 0.5f);
	m_body.SetMatrix(node->m_matrix);
	m_body.m_object = this;
	m_body.m_applyForces = ApplyGravity;
	m_body.m_moved = UpdateNode;
	m_body.m_flags |= 4;
	m_body.m_shape.m_group = m_car->m_body.m_shape.m_group;
}

// FUNCTION: FLATOUT 0x00427900
// name: inferred - third virtual function, finds the parent by its name and makes the start matrix relative to it
void DynamicObject::Unk8(const PointerList<DynamicObject *> &objects, int a, int b)
{
	if (m_parentName.size() > 0)
	{
		DynamicObject *parent = 0;
		for (DynamicObject **p = objects.Begin(); p != objects.End(); p++)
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
		inverse.SetInverseColumn(0, parent->m_startMatrix);
		inverse.SetInverseColumn(1, parent->m_startMatrix);
		inverse.SetInverseColumn(2, parent->m_startMatrix);
		inverse.SetLastColumn();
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
			m_parts->Damage(g_contacts, 0);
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
void ApplyGravity(float time, void *object)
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
	m_body.m_shape.m_group = m_car->m_body.m_shape.m_group;
	m_damage = 0.0f;
	if (m_parts)
	{
		for (ObjectPart **p = m_parts->m_parts.Begin(); p != m_parts->m_parts.End(); p++)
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

// FUNCTION: FLATOUT 0x004ad3a0
// name: inferred - constructor
PhysicsWorld::PhysicsWorld() : m_movedBodies(1024), m_unkEC(1024), m_unkF8(1024), m_pairs(1024)
{
	m_track = 0;
	m_surfaces = NULL;
	m_numContacts = 0;
	m_numContactJoints = 0;
	m_collisionCallback = NULL;
	m_unk1E138 = 0.1f;
	m_unk1E134 = 1e-5f;
	m_unk1E13C = 0.25f;
	m_unk1E140 = 1.25f;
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
		Deactivate(body);
		RemoveShape(&body->m_shape);
		body->m_flags &= ~0x200;
		if (body->m_flags & 0x1000)
		{
			body->m_flags &= ~0x1000;
			RigidBody **p = m_movedBodies.Begin();
			while (p != m_movedBodies.End() && *p != body)
				p++;
			m_movedBodies.Erase(p);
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

// FUNCTION: FLATOUT 0x004ef4e0
// name: inferred - destructor, stores the vtable; forgets the node in the list of the nodes with flag 1
SceneNode::~SceneNode()
{
	if (m_flags & 1)
	{
		ObjectNode **p = g_flaggedNodes.Begin();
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

// FUNCTION: FLATOUT 0x004ef820
// name: inferred - destructor, stores the vtable
Dummy::~Dummy()
{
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
// name: inferred - puts the body into the list of the active ones
void PhysicsWorld::Activate(RigidBody *body)
{
	if (body->m_flags & 1)
		return;
	body->m_flags |= 1;
	m_activeBodies.Add(body);
	body->m_activeNode = m_activeBodies.m_previous;
}

// FUNCTION: FLATOUT 0x004ad590
// name: inferred - the body is simulated from now on
void PhysicsWorld::Add(RigidBody *body)
{
	if (body->m_flags & 0x200)
		return;
	body->m_flags |= 0x230;
	AddBody(body);
	body->m_unk1AC.Unk4adb40(body, m_track, 0, 1);
	if (body->m_moved && !(body->m_flags & 0x1000))
	{
		body->m_flags |= 0x1000;
		m_movedBodies.Add(body);
	}
}

// FUNCTION: FLATOUT 0x004ad720
// name: inferred - the body rests, it leaves the list of the active ones
void PhysicsWorld::Deactivate(RigidBody *body)
{
	if (!(body->m_flags & 1))
		return;
	if (!body->m_bonusHit)
		body->m_cause = NULL;
	body->ClearMotion();
	body->m_flags &= ~1;
	body->m_flags &= ~0x40;
	m_activeBodies.Remove(body->m_activeNode);
	body->m_activeNode = NULL;
}

// FUNCTION: FLATOUT 0x004ad790
// name: inferred - brings the box of a body up to date that was moved from outside
void PhysicsWorld::Move(RigidBody *body)
{
	if (!(body->m_flags & 0x200) || !(body->m_flags & 0x30))
		return;
	body->m_flags &= ~0x30;
	MoveBody(body);
	body->m_unk1AC.Unk4adb40(body, m_track, 0, 1);
	if (body->m_moved && !(body->m_flags & 0x1000))
	{
		body->m_flags |= 0x1000;
		m_movedBodies.Add(body);
	}
}

// FUNCTION: FLATOUT 0x004ad880
// name: inferred - tests the boxes of all pairs of active bodies, whoever an active body touches becomes active too
void PhysicsWorld::FindPairs()
{
	RigidBody *touched[2048];
	ShapePair *separate[4096];
	m_pairs.Clear();
	m_unkEC.Clear();
	int numTouched = 0;
	int numSeparate = 0;
	for (ListNode<RigidBody *> *node = m_activeBodies.m_next; node != &m_activeBodies; node = node->m_next)
	{
		RigidBody *body = node->m_item;
		int mask = body->m_shape.m_mask;
		for (ShapeLink *link = body->m_shape.m_links; link; link = link->m_next)
		{
			ShapePair *pair = ShapePair::FromLink(link);
			CollisionShape *shape = link->GetOther();
			if (pair->m_isTested || !(shape->m_category & mask))
				continue;
			RigidBody *other = shape->m_body;
			if (body->IsLinkedTo(other))
				continue;
			pair->m_isTested = 1;
			if (body->m_shape.m_box.m_y.GetGap(other->m_shape.m_box.m_y) < 0
				&& BoxesOverlap(other->m_matrix, other->m_box, body->m_matrix, body->m_box))
			{
				m_pairs.Add(pair);
				if (!(other->m_flags & 0x41))
				{
					BodyGroup *group = other->m_group;
					if (group)
					{
						for (int i = 0; i < group->m_count; i++)
						{
							group->m_bodies[i]->m_flags |= 0x40;
							touched[numTouched++] = group->m_bodies[i];
						}
					}
					else
					{
						other->m_flags |= 0x40;
						touched[numTouched++] = other;
					}
				}
			}
			else
				separate[numSeparate++] = pair;
		}
	}
	while (numSeparate > 0)
		separate[--numSeparate]->m_isTested = 0;
	for (int i = 0; i < numTouched; i++)
		Activate(touched[i]);
}

// FUNCTION: FLATOUT 0x004ad810
// name: inferred - tells the owners of the moved bodies, the list is empty after it
void PhysicsWorld::CallMoved()
{
	RigidBody **end = m_movedBodies.End();
	for (RigidBody **p = m_movedBodies.Begin(); p != end; p++)
	{
		RigidBody *body = *p;
		body->m_moved(m_seconds, body->m_object);
		body->m_flags &= ~0x1000;
	}
	m_movedBodies.Clear();
}

// FUNCTION: FLATOUT 0x004ad560
// name: inferred - number for the shapes of one car, 0 means no group
int GetNewShapeGroup()
{
	int group = g_lastShapeGroup;
	if (!group)
		group = 1;
	g_lastShapeGroup = group + 1;
	return group;
}

// FUNCTION: FLATOUT 0x004b5530
// name: inferred - the bodies no longer belong together
void BodyGroup::Dissolve()
{
	for (int i = 0; i < m_count; i++)
	{
		RigidBody *body = m_bodies[i];
		body->m_group = NULL;
		body->m_flags &= ~0x40;
	}
}

// FUNCTION: FLATOUT 0x004b5570
// name: inferred - the bodies belong together again
void BodyGroup::Connect()
{
	for (int i = 0; i < m_count; i++)
		m_bodies[i]->m_group = this;
}

// FUNCTION: FLATOUT 0x004adae0
// name: inferred - gives all nodes back, the list is empty after it
JointList::~JointList()
{
}
