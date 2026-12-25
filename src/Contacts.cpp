// File name: inferred (0x4b1000..0x4b26a4 make the contacts of the world).
#include "DynamicObject.h"

// FUNCTION: FLATOUT 0x004b1000
// name: inferred - contacts between two bodies, a body with flag 0x80 has two boxes
int CollideBodies(RigidBody *a, RigidBody *b, ContactPoint *contacts, int maxContacts)
{
	int numBoxes = 2;
	if (a->m_flags & 0x80)
		numBoxes = 3;
	if (b->m_flags & 0x80)
		numBoxes++;
	if (numBoxes == 3)
	{
		if (maxContacts == 8)
			maxContacts = 4;
		if (a->m_flags & 0x80)
		{
			int count = CollideBoxes(a->m_boxes[0], b->m_box, a, b, contacts, maxContacts);
			return count + CollideBoxes(a->m_boxes[1], b->m_box, a, b, contacts + count, maxContacts);
		}
		int count = CollideBoxes(a->m_box, b->m_boxes[0], a, b, contacts, maxContacts);
		return count + CollideBoxes(a->m_box, b->m_boxes[1], a, b, contacts + count, maxContacts);
	}
	return CollideBoxes(a->m_box, b->m_box, a, b, contacts, maxContacts);
}

// FUNCTION: FLATOUT 0x004b23f0
// name: inferred - the body that set the other one in motion is responsible for this one and its group too
void SetCause(RigidBody *body, const RigidBody *other)
{
	RigidBody *cause = other->m_cause;
	body->m_cause = cause;
	BodyGroup *group = body->m_group;
	if (group)
	{
		for (int i = 0; i < group->m_count; i++)
		{
			RigidBody *member = group->m_bodies[i];
			member->m_cause = cause;
			member->ReportBonus(cause);
		}
	}
	else
		body->ReportBonus(cause);
}

// FUNCTION: FLATOUT 0x004b24a0
// name: inferred - contact with something that is no body, 0x41aa20 makes one for each wheel
void PhysicsWorld::AddContact(RigidBody *body, const Vector3 &point, const Vector3 &normal, float depth, float restitution)
{
	if (m_numContactJoints >= MAX_CONTACTS || m_numContacts >= MAX_CONTACTS)
		return;
	ContactPoint *contact = &m_contacts[m_numContacts++];
	contact->m_point = point;
	contact->m_normal = normal;
	contact->m_unk18.Clear();
	contact->m_unk24.Clear();
	contact->m_depth = depth;
	contact->m_surface = 0;
	ContactJoint *joint = &m_contactJoints[m_numContactJoints++];
	joint->Init();
	joint->m_flags = 4;
	joint->m_unkC = 0;
	joint->Connect(body, NULL, contact);
	joint->Append(1, body);
	joint->m_restitution = restitution;
	joint->m_friction = 0.0f;
	if (restitution > 0.0f)
		joint->m_flags |= 2;
}

// FUNCTION: FLATOUT 0x004b25a0
// name: inferred - joint for a contact, without a second body the surface of the triangle decides
void PhysicsWorld::AddContactJoint(RigidBody *a, RigidBody *b, ContactPoint *contact, unsigned int flags)
{
	if (m_numContactJoints >= MAX_CONTACTS)
		return;
	ContactJoint *joint = &m_contactJoints[m_numContactJoints++];
	joint->Init();
	joint->m_flags = flags | 7;
	joint->m_unkC = 0;
	joint->Connect(a, b, contact);
	joint->Append(1, a);
	if (b)
	{
		joint->Append(0, b);
		joint->m_restitution = (a->m_restitution + b->m_restitution) * 0.5f;
		joint->m_friction = 0.7f;
	}
	else
	{
		if (flags & 8)
			joint->m_friction = m_surfaces[contact->m_surface].m_friction * 1.25f;
		else
			joint->m_friction = m_surfaces[contact->m_surface].m_friction;
		joint->m_restitution = m_surfaces[contact->m_surface].m_restitution * a->m_restitution;
	}
}

// FUNCTION: FLATOUT 0x004b3e20
// name: inferred - one step of the simulation
// origin: ODE 0.5 ode/src/util.cpp dxProcessIslands, changed: lists of the world for bodies and joints, callbacks, boxes and records of the bodies, bodies at rest leave
void PhysicsWorld::Step(float time)
{
	m_numContacts = 0;
	m_numContactJoints = 0;
	FindPairs();
	ListNode<RigidBody *> *node;
	for (node = m_activeBodies.m_next; node != &m_activeBodies; node = node->m_next)
	{
		RigidBody *body = node->m_item;
		body->CollectLinks();
		body->m_unk12C = 0;
		if (body->m_applyForces)
			body->m_applyForces(time, body->m_object);
	}
	Unk4b10e0();

	m_unkEC.Clear();
	m_unkF8.Clear();
	for (node = m_activeBodies.m_next; node != &m_activeBodies; node = node->m_next)
	{
		if (node->m_item->m_unk12C)
			continue;
		RigidBody *stack[512];
		stack[0] = node->m_item;
		int stackSize = 1;
		do
		{
			RigidBody *body = stack[--stackSize];
			m_unkEC.Add(body);
			body->m_unk12C = 1;
			for (JointLink *link = body->m_lastLink; link; link = link->m_unk8)
			{
				Joint *joint = link->m_joint;
				if (joint->m_unkC)
					continue;
				joint->m_unkC = 1;
				m_unkF8.Add(joint);
				RigidBody *other = link->m_body;
				if (other && !other->m_unk12C)
				{
					stack[stackSize++] = other;
					other->m_unk12C = 1;
				}
			}
		} while (stackSize > 0);
		StepIsland(m_unkEC, m_unkF8);
		m_unkEC.Clear();
		m_unkF8.Clear();
	}

	MoveBodies(m_activeBodies);
	for (node = m_activeBodies.m_next; node != &m_activeBodies; node = node->m_next)
	{
		RigidBody *body = node->m_item;
		body->m_flags &= ~0x30;
		body->m_unk1AC.Unk4adb40(body, m_track, 0, 1);
		if (body->m_moved && !(body->m_flags & 0x1000))
		{
			body->m_flags |= 0x1000;
			m_movedBodies.Add(body);
		}
	}

	m_unkEC.Clear();
	for (node = m_activeBodies.m_next; node != &m_activeBodies; node = node->m_next)
	{
		RigidBody *body = node->m_item;
		if (!(body->m_flags & 0x10004))
			continue;
		bool isMoving = true;
		body->m_unk15C += time;
		Vector3 distance(body->m_matrix.m[3][0] - body->m_previousPosition.x, body->m_matrix.m[3][1] - body->m_previousPosition.y, body->m_matrix.m[3][2] - body->m_previousPosition.z);
		if (distance.LengthSquared() < 0.0004f)
		{
			Quaternion turn;
			turn.x = body->m_rotation.x;
			turn.y = body->m_rotation.y;
			turn.z = body->m_rotation.z;
			turn.w = body->m_rotation.w;
			turn.x -= body->m_previousRotation.x;
			turn.y -= body->m_previousRotation.y;
			turn.z -= body->m_previousRotation.z;
			turn.w -= body->m_previousRotation.w;
			if (turn.x * turn.x + turn.y * turn.y + turn.z * turn.z + turn.w * turn.w <= 0.01f)
				isMoving = false;
		}
		if (body->m_matrix.m[3][1] < -250.0f && (body->m_flags & 4))
			body->m_unk15C = m_unk1E13C + 1.0f;	// fell out of the track
		else if (isMoving)
		{
			body->m_unk15C = 0.0f;
			body->m_previousPosition.x = body->m_matrix.m[3][0];
			body->m_previousPosition.y = body->m_matrix.m[3][1];
			body->m_previousPosition.z = body->m_matrix.m[3][2];
			body->m_previousRotation.x = body->m_rotation.x;
			body->m_previousRotation.y = body->m_rotation.y;
			body->m_previousRotation.z = body->m_rotation.z;
			body->m_previousRotation.w = body->m_rotation.w;
			continue;
		}
		if (!(body->m_flags & 0x10000) && body->m_unk15C > m_unk1E13C)
			m_unkEC.Add(node->m_item);
	}
	for (unsigned int i = 0; i < m_unkEC.GetCount(); i++)
		Deactivate(m_unkEC[i]);
}
