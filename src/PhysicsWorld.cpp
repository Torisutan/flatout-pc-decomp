// Rigid bodies and the world that moves them.
// File name: inferred (functions 0x4ab9d0..0x4b5570, between BodyRecord, Joint and CollisionSpace; the objects of the scene are in DynamicObject.cpp).
#include "DynamicObject.h"

int g_lastShapeGroup;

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
	const float *position = m_matrix.m[3];
	m_previousPosition.x = position[0];
	m_previousPosition.y = position[1];
	m_previousPosition.z = position[2];
	const Quaternion &rotation = m_rotation;
	m_previousRotation.x = rotation.x;
	m_previousRotation.y = rotation.y;
	m_previousRotation.z = rotation.z;
	m_previousRotation.w = rotation.w;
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

// FUNCTION: FLATOUT 0x004ac430
// name: inferred - takes the body out of its contacts, the other bodies then touch something that does not move. The other body becomes the first one, so the normal turns around
void RigidBody::LeaveContacts()
{
	JointLink *link = m_lastLink;
	while (link)
	{
		RigidBody *other = link->m_body;
		JointLink *next = link->m_unk8;
		if (other && link->m_joint->m_type == 0)
		{
			ContactJoint *joint = (ContactJoint *)link->m_joint;
			if (link == &joint->m_links[1])
			{
				joint->m_links[1].m_unk8 = joint->m_links[0].m_unk8;
				joint->m_links[1].m_unkC = joint->m_links[0].m_unkC;
				if (joint->m_links[1].m_unk8)
					joint->m_links[1].m_unk8->m_unkC = &joint->m_links[1];
				if (joint->m_links[1].m_unkC)
					joint->m_links[1].m_unkC->m_unk8 = &joint->m_links[1];
				ContactPoint *contact = joint->m_contact;
				contact->m_normal = Vector3(-contact->m_normal.x, -contact->m_normal.y, -contact->m_normal.z);
				joint->m_contact->m_unk18 = joint->m_contact->m_unk24;
				joint->m_links[0].m_body = other;
			}
			joint->m_links[1].m_body = NULL;
		}
		link = next;
	}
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

// FUNCTION: FLATOUT 0x004ad580
// name: inferred - the ground of the track that the bodies touch
void PhysicsWorld::SetTrack(TrackCollision *track)
{
	m_track = track;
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

// FUNCTION: FLATOUT 0x004ad6b0
// name: inferred - puts the body into the list of the active ones
void PhysicsWorld::Activate(RigidBody *body)
{
	if (body->m_flags & 1)
		return;
	body->m_flags |= 1;
	LinkedList<RigidBody *> &bodies = m_activeBodies;
	bodies.Add(body);
	body->m_activeNode = bodies.m_previous;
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
			if ((body->m_shape.m_box.m_y.GetGap(other->m_shape.m_box.m_y) & 0x80000000)
				&& other->m_box.Overlaps(other->m_matrix, body->m_box, body->m_matrix))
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
	for (int n = numSeparate; n > 0; n--)
		separate[n - 1]->m_isTested = 0;
	for (int i = 0; i < numTouched; i++)
		Activate(touched[i]);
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
