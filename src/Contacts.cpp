// File name: inferred (0x4b1000..0x4b26a4 make the contacts of the world).
#include "DynamicObject.h"
#include "CollisionQuery.h"
#include "CollisionSound.h"
#include "VectorTools.h"

// FUNCTION: FLATOUT 0x004b1000
// name: inferred - contacts between two bodies, a body with flag 0x80 has two boxes. The world is not used, 0x4b10e0 still passes it
int PhysicsWorld::CollideBodies(RigidBody *a, RigidBody *b, ContactPoint *contacts, int maxContacts)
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
			int count = a->m_boxes[0].Collide(b->m_box, a, b, contacts, maxContacts);
			return count + a->m_boxes[1].Collide(b->m_box, a, b, contacts + count, maxContacts);
		}
		int count = a->m_box.Collide(b->m_boxes[0], a, b, contacts, maxContacts);
		return count + a->m_box.Collide(b->m_boxes[1], a, b, contacts + count, maxContacts);
	}
	return a->m_box.Collide(b->m_box, a, b, contacts, maxContacts);
}

// FUNCTION: FLATOUT 0x004b10e0
// name: inferred - finds the contacts of all pairs and of the bodies with the track, makes a joint for each and tells the sounds and the damage about
// them. The original has inline assembly for the cross products and where vectors go through a matrix, written in C++, stays OPEN
void PhysicsWorld::Unk4b10e0()
{
	ContactPoint *contact = &m_contacts[m_numContacts];
	int maxContacts = 8;
	int numPairs = m_pairs.End() - m_pairs.Begin();
	if (numPairs > 96)
		maxContacts = 1;
	else if (numPairs > 48)
		maxContacts = 2;
	else if (numPairs > 16)
		maxContacts = 4;

	for (ShapePair **position = m_pairs.Begin(); position != m_pairs.End(); position++)
	{
		ShapePair *pair = *position;
		RigidBody *a = pair->m_links[0].GetOther()->m_body;
		RigidBody *b = pair->m_links[1].GetOther()->m_body;
		pair->m_isTested = 0;
		ContactPoint points[8];
		CollisionContact hardest;
		hardest.m_force = 0.0f;
		int count = CollideBodies(a, b, points, maxContacts);
		int fastest = -1;
		float lowestSpeed = -0.01f;
		for (int i = 0; i < count; i++)
		{
			ContactPoint &point = points[i];
			Vector3 arm;
			arm.x = point.m_point.x - a->m_matrix.m[3][0];
			arm.y = point.m_point.y - a->m_matrix.m[3][1];
			arm.z = point.m_point.z - a->m_matrix.m[3][2];
			SetCross(point.m_unk18, a->m_unk120, arm);
			point.m_unk18 += a->m_speed;
			arm.x = point.m_point.x - b->m_matrix.m[3][0];
			arm.y = point.m_point.y - b->m_matrix.m[3][1];
			arm.z = point.m_point.z - b->m_matrix.m[3][2];
			SetCross(point.m_unk24, b->m_unk120, arm);
			point.m_unk24 += b->m_speed;
			float speed = (point.m_unk18 - point.m_unk24).Dot(point.m_normal);
			float force = fabsf(speed);
			if ((a->m_flags & 0x40) && point.m_unk24.Dot(point.m_normal) * b->m_mass * a->m_inverseMass > a->m_wakeupVelocity)
				WakeUp(a, b);
			if ((b->m_flags & 0x40) && -(point.m_unk18.Dot(point.m_normal) * a->m_mass * b->m_inverseMass) > b->m_wakeupVelocity)
				WakeUp(b, a);
			if (force > 0.01f)
			{
				if (speed < lowestSpeed)
				{
					lowestSpeed = speed;
					fastest = i;
				}
				if (force > hardest.m_force)
				{
					hardest.m_position = point.m_point;
					hardest.m_force = force;
				}
				if (m_numContacts < MAX_CONTACTS)
				{
					*contact = point;
					AddContactJoint(a, b, contact, 0);
					m_numContacts++;
					contact++;
				}
			}
		}

		if (fastest != -1 && ((a->m_flags | b->m_flags) & 0x100))
		{
			const ContactPoint &point = points[fastest];
			Vector3 speed = point.m_unk18 - point.m_unk24;
			float normalSpeed = speed.Dot(point.m_normal);
			float speedB = point.m_unk24.Dot(point.m_normal);
			float partA;
			float partB;
			if (speedB <= 0.0f)
			{
				partA = 0.0f;
				partB = 2.0f;
			}
			else if (-point.m_unk18.Dot(point.m_normal) <= 0.0f)
			{
				partA = 2.0f;
				partB = 0.0f;
			}
			else
			{
				partA = speedB / fabsf(normalSpeed) * 2.0f;
				partB = 2.0f - partA;
			}
			if ((a->m_flags & 0x100) && a->m_contacts->m_end != a->m_contacts->m_storageEnd)
			{
				if (!(a->m_flags & 0x4000) || b->m_bonusType == 1000)
				{
					Contact damage;
					RotateInverse(damage.m_position, a->m_matrix, point.m_point - *(const Vector3 *)a->m_matrix.m[3]);
					RotateInverse(damage.m_normal, a->m_matrix, point.m_normal);
					damage.m_unk18 = speed;
					damage.m_strength = -(b->m_mass * a->m_mass / (b->m_mass + a->m_mass) * normalSpeed);
					damage.m_unk28 = partA;
					damage.m_unk2C = 0;
					damage.m_body = a;
					damage.m_otherBody = b;
					a->m_contacts->Add(damage);
				}
			}
			if ((b->m_flags & 0x100) && b->m_contacts->m_end != b->m_contacts->m_storageEnd)
			{
				if (!(b->m_flags & 0x4000) || a->m_bonusType == 1000)
				{
					Contact damage;
					RotateInverse(damage.m_position, b->m_matrix, point.m_point - *(const Vector3 *)b->m_matrix.m[3]);
					RotateInverse(damage.m_normal, b->m_matrix, point.m_normal);
					damage.m_normal.x = -damage.m_normal.x;
					damage.m_normal.y = -damage.m_normal.y;
					damage.m_normal.z = -damage.m_normal.z;
					damage.m_unk18.x = -speed.x;
					damage.m_unk18.y = -speed.y;
					damage.m_unk18.z = -speed.z;
					damage.m_strength = -(b->m_mass * a->m_mass / (b->m_mass + a->m_mass) * normalSpeed);
					damage.m_unk28 = partB;
					damage.m_unk2C = 0;
					damage.m_body = b;
					damage.m_otherBody = a;
					b->m_contacts->Add(damage);
				}
			}
		}

		if (a->m_flags & 0x8000)
			b->m_unk15C = 0.0f;
		if (b->m_flags & 0x8000)
			a->m_unk15C = 0.0f;
		if (m_collisionCallback && hardest.m_force >= m_unk1E148 && ((a->m_flags & 0x400) || (b->m_flags & 0x400)))
		{
			hardest.m_material1 = a->m_collisionSound;
			hardest.m_material2 = b->m_collisionSound;
			m_collisionCallback(&hardest);
		}
	}

	m_unkEC.Clear();
	ListNode<RigidBody *> *node;
	for (node = m_activeBodies.m_next; node != &m_activeBodies; node = node->m_next)
	{
		if (node->m_item->m_flags & 0x40)
			m_unkEC.Add(node->m_item);
	}
	for (RigidBody **resting = m_unkEC.Begin(); resting != m_unkEC.End(); resting++)
	{
		RigidBody *body = *resting;
		body->m_flags &= ~0x40;
		body->LeaveContacts();
		Deactivate(body);
	}

	for (node = m_activeBodies.m_next; node != &m_activeBodies; node = node->m_next)
	{
		RigidBody *body = node->m_item;
		body->m_flags &= ~0x800;
		if ((body->m_flags & 2) && m_numContacts < MAX_CONTACTS - 8)
		{
			int count = MAX_CONTACTS - m_numContacts;
			if (count > 12)
				count = 12;
			CollisionQuery query;
			count = query.FindContacts(m_track, body->m_unk1AC.m_nodes, body, contact, m_surfaces, SURFACE_BODY_COLLISION, count);
			unsigned int flags = body->m_flags & 8;
			int i;
			for (i = 0; i < count; i++)
				AddContactJoint(body, NULL, &contact[i], flags);

			CollisionContact hardest;
			hardest.m_force = 0.0f;
			hardest.m_material2 = 0;
			if (body->m_flags & 0x2000)
			{
				Matrix inverse;
				inverse.SetInverseColumn(0, body->m_matrix);
				inverse.SetInverseColumn(1, body->m_matrix);
				inverse.SetInverseColumn(2, body->m_matrix);
				inverse.SetLastColumn();
				Array<Contact> *contacts = body->m_contacts;
				for (i = 0; i < count && contacts->m_end != contacts->m_storageEnd; i++)
				{
					const ContactPoint &point = contact[i];
					Contact damage;
					TransformPoint(damage.m_position, point.m_point, inverse);
					Rotate(damage.m_normal, point.m_normal, inverse);
					damage.m_unk18 = point.m_unk18;
					damage.m_strength = -(point.m_unk18.Dot(point.m_normal) * body->m_mass);
					damage.m_unk28 = 1.0f;
					damage.m_unk2C = point.m_surface;
					damage.m_unk2E = body->m_flags & 0x400 ? m_surfaces[point.m_surface].m_collisionSound : 0;
					damage.m_body = body;
					damage.m_otherBody = NULL;
					contacts->Add(damage);
					float force = fabsf(-point.m_unk18.Dot(point.m_normal));
					if (force > hardest.m_force)
					{
						hardest.m_position = point.m_point;
						hardest.m_force = force;
						hardest.m_material2 = 2;
					}
				}
			}
			else if (body->m_collisionSound)
			{
				for (i = 0; i < count; i++)
				{
					const ContactPoint &point = contact[i];
					float force = fabsf(-point.m_unk18.Dot(point.m_normal));
					if (force > hardest.m_force)
					{
						hardest.m_position = point.m_point;
						hardest.m_force = force;
						hardest.m_material2 = 2;
					}
				}
			}
			m_numContacts += count;
			contact += count;
			if (m_collisionCallback && hardest.m_force >= m_unk1E148)
			{
				hardest.m_material1 = body->m_collisionSound;
				m_collisionCallback(&hardest);
			}
		}
		if (body->m_unk1A0)
		{
			body->m_unk1A0(m_seconds, body->m_object);
			contact = &m_contacts[m_numContacts];
		}
	}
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
		if (body->MustReportMovement())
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
