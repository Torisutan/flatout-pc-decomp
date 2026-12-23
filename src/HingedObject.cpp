// File name: inferred, see HingedObject.h.
#include "HingedObject.h"
#include <math.h>

// FUNCTION: FLATOUT 0x00417200
// name: inferred - constructor, stores the vtable 0x65dcbc and connects the body with the track
HingedObject::HingedObject(Track *track, ObjectNode *node, int a, int b, int c, bool turnsBack)
{
	Init(track, node);
	Unk30(a, b, c);
	m_joint.Init();
	m_joint.m_links[0].m_body = &m_body;
	m_joint.m_links[1].m_body = &track->m_body;
	m_limits.Clear();
	if (turnsBack)
	{
		m_joint.m_lowAngle = -1.2566371f;
		m_joint.m_highAngle = 0.0f;
		m_joint.m_unkA0 = 0.5f;
		m_joint.m_unkA4 = 0.01f;
	}
	else
	{
		m_joint.m_lowAngle = 0.0f;
		m_joint.m_highAngle = 1.2566371f;
		m_joint.m_unkA0 = 0.01f;
		m_joint.m_unkA4 = 0.5f;
	}
	m_joint.m_limits = &m_limits;
	m_limits.m_flags = 14;
	m_joint.m_unk98 = 0.0f;
	m_joint.m_unk9C = 10.0f;
	m_limits.m_unk4 = m_body.m_mass * 2452.5f;
	m_limits.m_unk8 = m_body.m_mass * 1177.2f;
	m_joint.m_unkB0 = 0.8f;
	m_joint.m_unkB4 = 0.1f;
	m_limits.m_unk10 = 0.0f;
}

// FUNCTION: FLATOUT 0x00417370
// name: inferred - fourth virtual function, the start position is relative to the track
void HingedObject::Reset()
{
	m_state.m_unk0 = true;
	m_state.m_unk4 = 0;
	if (m_unk10 == 1)
	{
		m_node->m_matrix = m_startMatrix;
		SetTranslation(m_node->m_matrix, m_startPosition);
		Matrix matrix;
		matrix.SetProduct(m_startMatrix, m_track->m_body.m_matrix);
		m_body.SetMatrix(matrix);
		m_body.ClearMotion();
	}
}

// FUNCTION: FLATOUT 0x00417420
// name: inferred - sixth virtual function, like that of the base class but also takes the joint out
void HingedObject::Unk14(ObjectState *state)
{
	m_body.m_unkA8 = m_track->m_body.m_unkA8;
	m_damage = 0.0f;
	if (m_parts)
	{
		for (ObjectPart **p = m_parts->m_parts.m_begin; p != m_parts->m_parts.m_end; p++)
			(*p)->Reset();
	}
	m_node->m_matrix = m_startMatrix;
	SetTranslation(m_node->m_matrix, m_startPosition);
	ShowAtStart();
	if (m_unk10 == 3)
		g_scene->m_nodes.m_list.Add(m_node, -1.0f);
	else if (m_unk10 == 1)
	{
		RemoveJoint();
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
void HingedObject::Unk20(int a, float time)
{
	if (m_unk10 == 1)
	{
		m_node->m_matrix = m_body.m_matrix;
		m_node->m_worldMatrix = m_body.m_matrix;
		if (m_joint.m_flags & 4)
		{
			int atLow = m_joint.m_lowAngle == 0.0f && fabsf(m_joint.m_unkC0) < 0.01f;
			int atHigh = m_joint.m_highAngle == 0.0f && fabsf(m_joint.m_unkC0) < 0.01f;
			if (atHigh || atLow)
			{
				m_restTime += time;
				if (m_restTime > 1.0f)
				{
					m_restTime = 0.0f;
					m_node->m_matrix = m_startMatrix;
					SetTranslation(m_node->m_matrix, m_startPosition);
					ShowAtStart();
					RemoveJoint();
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

// FUNCTION: FLATOUT 0x00417b60
// name: inferred - eighth virtual function, like that of the base class but also takes the joint out
void HingedObject::Hide()
{
	g_scene->m_nodes.Remove(m_node);
	if (m_unk10 == 2 || m_unk10 == 1)
	{
		if (m_unk10 == 1)
			RemoveJoint();
		g_scene->m_physics->Remove(&m_body);
	}
}
