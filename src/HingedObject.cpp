// File name: inferred, see HingedObject.h.
#include "HingedObject.h"
#include "VectorTools.h"
#include <math.h>

// FUNCTION: FLATOUT 0x00417200
// name: inferred - constructor, stores the vtable 0x65dcbc and connects the body with the car
HingedObject::HingedObject(Car *car, ObjectNode *node, LuaState *lua, const Dummy *dummies, int numDummies, bool turnsBack)
{
	Init(car, node);
	Load(lua, dummies, numDummies);
	m_joint.Init();
	m_joint.m_links[0].m_body = &m_body;
	m_joint.m_links[1].m_body = &car->m_body;
	m_limits.Clear();
	float low;
	float high;
	float unk10;
	float unk14;
	if (turnsBack)
	{
		low = -1.2566371f;
		high = 0.0f;
		unk10 = 0.5f;
		unk14 = 0.01f;
	}
	else
	{
		low = 0.0f;
		high = 1.2566371f;
		unk10 = 0.01f;
		unk14 = 0.5f;
	}
	m_joint.m_motor.m_low = low;
	m_joint.m_motor.m_high = high;
	m_joint.m_motor.m_unk10 = unk10;
	m_joint.m_motor.m_unk14 = unk14;
	m_joint.m_limits = &m_limits;
	m_limits.m_flags = 14;
	m_joint.m_motor.m_unk8 = 0.0f;
	m_joint.m_motor.m_unkC = 10.0f;
	m_limits.m_unk4 = m_body.m_mass * 2452.5f;
	m_limits.m_unk8 = m_body.m_mass * 1177.2f;
	m_joint.m_motor.m_unk20 = 0.8f;
	m_joint.m_motor.m_unk24 = 0.1f;
	m_limits.m_unk10 = 0.0f;
}

// FUNCTION: FLATOUT 0x00417370
// name: inferred - fourth virtual function, the start position is relative to the car
void HingedObject::Reset()
{
	m_state.m_unk0 = true;
	m_state.m_unk4 = 0;
	if (m_unk10 == 1)
	{
		m_node->m_matrix = m_startMatrix;
		SetTranslation(m_node->m_matrix, m_startPosition);
		Matrix matrix;
		matrix.SetProduct(m_startMatrix, m_car->m_body.m_matrix);
		m_body.SetMatrix(matrix);
		m_body.ClearMotion();
	}
}

// FUNCTION: FLATOUT 0x00417420
// name: inferred - sixth virtual function, like that of the base class but also takes the joint out
void HingedObject::Unk14(ObjectState *state)
{
	m_body.m_shape.m_group = m_car->m_body.m_shape.m_group;
	m_damage = 0.0f;
	if (m_parts)
	{
		for (ObjectPart **p = m_parts->m_parts.Begin(), **end = m_parts->m_parts.End(); p != end; p++)
			(*p)->Reset();
	}
	m_node->m_matrix = m_startMatrix;
	SetTranslation(m_node->m_matrix, m_startPosition);
	ShowAtStart();
	if (m_unk10 == 3)
		g_scene->m_nodes.m_list.Add(m_node, -1.0f);
	else if (m_unk10 == 1)
	{
		m_body.RemoveLink(&m_joint.m_links[1]);
		m_car->m_body.RemoveLink(&m_joint.m_links[0]);
		g_scene->m_physics->Remove(&m_body);
	}
	else if (m_unk10 == 2)
		g_scene->m_physics->Remove(&m_body);
	m_unk10 = 0;
	if (state)
		m_node->m_state = state;
	Reset();
	m_limits.m_flags &= ~1;
	m_joint.m_flags |= 4;
}

// FUNCTION: FLATOUT 0x00417560
// name: inferred - ninth virtual function, node follows the body, after a second at rest the object is put back
void HingedObject::Unk20(PhysicsWorld *world, float time)
{
	if (m_unk10 == 1)
	{
		m_node->m_matrix = m_body.m_matrix;
		m_node->m_worldMatrix = m_body.m_matrix;
		if (m_joint.m_flags & 4)
		{
			int atLow = 0;
			if (m_joint.m_motor.m_low == 0.0f && fabsf(m_joint.m_unkC0) < 0.01f)
				atLow = 1;
			if ((m_joint.m_motor.m_high == 0.0f && fabsf(m_joint.m_unkC0) < 0.01f) || atLow)
			{
				m_restTime += time;
				if (m_restTime > 1.0f)
				{
					m_restTime = 0.0f;
					m_node->m_matrix = m_startMatrix;
					SetTranslation(m_node->m_matrix, m_startPosition);
					ShowAtStart();
					m_body.RemoveLink(&m_joint.m_links[1]);
					m_car->m_body.RemoveLink(&m_joint.m_links[0]);
					g_scene->m_physics->Remove(&m_body);
					m_unk10 = 0;
					Reset();
				}
			}
			else
				m_restTime = 0.0f;
		}
		else
		{
			m_unk10 = 2;
			m_node->m_state = &m_state;
		}
	}
}

// FUNCTION: FLATOUT 0x004176e0
// name: inferred - tenth virtual function, enough damage hangs the object on its hinge, more of it breaks the hinge.
// The original has inline assembly for the cross product and the moved point, written in C++, stays OPEN
void HingedObject::Unk24(const Array<Contact> &contacts)
{
	if (m_unk10 <= 1 && contacts.m_end != contacts.m_begin)
	{
		PhysicsWorld *world = g_scene->m_physics;
		CollectContacts(g_contacts, contacts);
		if (m_parts && g_contacts.GetCount())
			m_parts->Damage(g_contacts, 0);
		for (Contact *contact = g_contacts.m_begin; contact != g_contacts.m_end; contact++)
		{
			m_damage += contact->m_strength;
			if (m_unk10 == 1 && m_damage > m_releaseMomentum)
			{
				m_body.RemoveLink(&m_joint.m_links[1]);
				m_car->m_body.RemoveLink(&m_joint.m_links[0]);
				m_unk10 = 2;
				m_node->m_state = &m_state;
				break;
			}
			if (m_unk10 == 0 && m_damage > m_unlockMomentum.x)
			{
				m_restTime = 0.0f;
				m_unk10 = 1;
				m_node->Detach();
				m_node->m_flags &= ~2;
				m_body.SetMatrix(m_node->m_worldMatrix);
				const RigidBody &carBody = m_car->m_body;
				Vector3 distance = *(const Vector3 *)m_node->m_worldMatrix.m[3] - *(const Vector3 *)carBody.m_matrix.m[3];
				Vector3 speed;
				SetCross(speed, carBody.m_unk120, distance);
				speed += carBody.m_speed;
				m_body.m_speed = speed;
				m_body.ClearFlags(4);
				m_body.m_links.Add(&m_joint.m_links[1]);
				m_car->m_body.m_links.Add(&m_joint.m_links[0]);
				Vector3 place;
				TransformPoint(place, m_car->m_body.m_matrix, m_unk34C);
				m_joint.SetAnchor(place);
				m_joint.SetAxis(*(const Vector3 *)m_car->m_body.m_matrix.m[1]);
				m_joint.SetStartRotation();
				world->SetStartShape(&m_car->m_body.m_shape);
				world->Add(&m_body);
				world->Activate(&m_body);
				m_body.m_speed = speed;
			}
		}
		g_contacts.Clear();
	}
}

// FUNCTION: FLATOUT 0x00417b60
// name: inferred - eighth virtual function, like that of the base class but also takes the joint out
void HingedObject::Hide()
{
	g_scene->m_nodes.Remove(m_node);
	if (m_unk10 == 2 || m_unk10 == 1)
	{
		if (m_unk10 == 1)
		{
			m_body.RemoveLink(&m_joint.m_links[1]);
			m_car->m_body.RemoveLink(&m_joint.m_links[0]);
		}
		g_scene->m_physics->Remove(&m_body);
	}
}
