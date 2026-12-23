// File name: inferred, see Joint.h.
#include "DynamicObject.h"

float g_infinity = (float)(1e300 * 1e300);
float g_minusInfinity = -(float)(1e300 * 1e300);

// FUNCTION: FLATOUT 0x004acbb0
// name: inferred - third function, no bodies yet
void Joint::Unk8()
{
	m_flags = 4;
	m_type = 0;
	m_unkC = 0;
	m_limits = NULL;
	m_links[0].m_joint = this;
	m_links[0].m_body = NULL;
	m_links[0].m_unk8 = NULL;
	m_links[0].m_unkC = NULL;
	m_links[1].m_joint = this;
	m_links[1].m_body = NULL;
	m_links[1].m_unk8 = NULL;
	m_links[1].m_unkC = NULL;
}

// FUNCTION: FLATOUT 0x004acbe0
// name: inferred - third function
void HingeJoint::Unk8()
{
	Joint::Unk8();
	m_motor.Init();
	m_type = 2;
}

// FUNCTION: FLATOUT 0x004acd80
// name: inferred - keeps the rotation of the second body relative to the first one, 0x4acec0 measures the angle from it
void HingeJoint::SetStartRotation()
{
	RigidBody *body = m_links[0].m_body;
	if (!body)
		return;
	const Quaternion &a = body->m_rotation;
	if (m_links[1].m_body)
	{
		const Quaternion &b = m_links[1].m_body->m_rotation;
		m_startRotation.x = a.w * b.x - a.x * b.w - b.z * a.y + b.y * a.z;
		m_startRotation.y = a.w * b.y - b.w * a.y - b.x * a.z + a.x * b.z;
		m_startRotation.z = a.w * b.z - b.w * a.z - a.x * b.y + b.x * a.y;
		m_startRotation.w = a.x * b.x + b.z * a.z + b.y * a.y + a.w * b.w;
	}
	else
	{
		m_startRotation.x = -a.x;
		m_startRotation.y = -a.y;
		m_startRotation.z = -a.z;
		m_startRotation.w = a.w;
	}
}

// FUNCTION: FLATOUT 0x004b4ca0
// name: inferred - no limits and no drive
void JointMotor::Init()
{
	m_low = g_minusInfinity;
	m_high = g_infinity;
	m_unk8 = 0.0f;
	m_unkC = 0.0f;
	m_unk10 = 0.0f;
	m_unk14 = 0.0f;
	m_unk18 = 1e-5f;
	m_unk1C = 1e-5f;
	m_unk20 = 0.1f;
	m_unk24 = 1.0f;
	m_limit = 0;
	m_limitError = 0.0f;
}

// FUNCTION: FLATOUT 0x004b4ce0
// name: inferred - tells whether the angle is at an end and keeps how far it is beyond
int JointMotor::TestLimits(float angle)
{
	int atLimit = 0;
	if (angle <= m_low)
	{
		m_limit = 1;
		m_limitError = angle - m_low;
		atLimit = 1;
	}
	else if (angle >= m_high)
	{
		m_limit = 2;
		m_limitError = angle - m_high;
		atLimit = 1;
	}
	else
		m_limit = 0;
	return atLimit;
}

// FUNCTION: FLATOUT 0x004b5090
// name: inferred - one row against the contact and two for friction
void ContactJoint::GetSize(JointSize *size)
{
	size->m_unk4 = 0;
	if (m_flags & 1)
		size->m_numRows = 3;
	else
		size->m_numRows = 1;
}
