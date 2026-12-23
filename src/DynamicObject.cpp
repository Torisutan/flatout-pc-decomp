// File name: inferred, see DynamicObject.h.
#include "DynamicObject.h"

// FUNCTION: FLATOUT 0x00417180
// name: inferred - constructor without arguments, stores the vtable 0x65dc88
DynamicObject::DynamicObject()
{
}

// FUNCTION: FLATOUT 0x00426df0
// name: inferred - constructor with the owner and the node of the object
DynamicObject::DynamicObject(Track *track, ObjectNode *node, int a, int b, int c)
{
	Init(track, node);
	Unk30(a, b, c);
}

// FUNCTION: FLATOUT 0x00426f00
// name: inferred - second virtual function of the class, only stores the vector
void DynamicObject::SetUnk34C(const Vector3 &value)
{
	m_unk34C = value;
}

// FUNCTION: FLATOUT 0x00426f30
// name: inferred - called by both constructors, sets the defaults and takes box and position of the body from the node
void DynamicObject::Init(Track *track, ObjectNode *node)
{
	m_unk18[4] = 0;
	m_unk68 = 0;
	m_unk18[0] = 0;
	m_unk18[1] = 0;
	m_unk18[2] = 0;
	m_unk18[3] = 0;
	m_parentNode = 0;
	m_unk368 = 0;
	m_unk10 = 0;
	m_unk358 = 0;
	m_track = track;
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
	m_body.m_unkA8 = m_track->m_body.m_unkA8;
}

// FUNCTION: FLATOUT 0x00428790
// name: inferred - callback of the body, 0x426f30 stores its address; adds -9.81 * mass to the force
void ApplyGravity(void *world, DynamicObject *object)
{
	RigidBody &body = object->m_body;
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
	node->SetParent(m_parentNode ? m_parentNode : m_track->m_rootNode);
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
