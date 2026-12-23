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
			group->m_bodies[i]->m_cause = cause;
			group->m_bodies[i]->ReportBonus(cause);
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
