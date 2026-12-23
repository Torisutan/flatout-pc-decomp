// File name: inferred, see Joint.h.
// Contains code from the Open Dynamics Engine, Copyright (c) 2001-2004 Russell L. Smith, see docs/licenses/ODE-BSD.txt
#include "DynamicObject.h"

float g_infinity = (float)(1e300 * 1e300);
float g_minusInfinity = -(float)(1e300 * 1e300);

// FUNCTION: FLATOUT 0x004ac860
// name: sdk - ODE 0.5 "getHingeAngleFromRelativeQuat", angle of a rotation around the axis, between -pi and pi
// origin: ODE 0.5 ode/src/joint.cpp getHingeAngleFromRelativeQuat, changed: the scalar part is the last float, constants are floats
float GetHingeAngle(const Quaternion &q, const Vector4 &axis)
{
	float cost2 = q.w;
	float sint2 = sqrtf(q.x * q.x + q.y * q.y + q.z * q.z);
	if (q.x * axis.x + q.y * axis.y + q.z * axis.z < 0.0f)
		cost2 = -cost2;
	float theta = 2.0f * atan2f(sint2, cost2);
	if (theta > 3.14159265f)
		theta -= 6.28318531f;
	theta = -theta;
	return theta;
}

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

// FUNCTION: FLATOUT 0x004acec0
// name: inferred - first function, five rows and one more for the drive or for an end of the range
// origin: ODE 0.5 ode/src/joint.cpp hingeGetInfo1 with getHingeAngle, changed: the angle is always measured and kept
void HingeJoint::GetSize(JointSize *size)
{
	int numRows = 5;
	if (m_motor.m_unkC > 0.0f)
		numRows = 6;
	Quaternion q;
	const Quaternion &a = m_links[0].m_body->m_rotation;
	const Quaternion &start = m_startRotation;
	RigidBody *body = m_links[1].m_body;
	if (body)
	{
		Quaternion qq;
		qq.x = a.w * body->m_rotation.x - a.x * body->m_rotation.w - a.y * body->m_rotation.z + a.z * body->m_rotation.y;
		qq.y = a.w * body->m_rotation.y - a.y * body->m_rotation.w - a.z * body->m_rotation.x + a.x * body->m_rotation.z;
		qq.z = a.w * body->m_rotation.z - a.z * body->m_rotation.w - a.x * body->m_rotation.y + a.y * body->m_rotation.x;
		qq.w = a.w * body->m_rotation.w + a.x * body->m_rotation.x + a.y * body->m_rotation.y + a.z * body->m_rotation.z;
		q.x = -qq.w * start.x + qq.x * start.w - qq.y * start.z + qq.z * start.y;
		q.y = -qq.w * start.y + qq.y * start.w - qq.z * start.x + qq.x * start.z;
		q.z = -qq.w * start.z + qq.z * start.w - qq.x * start.y + qq.y * start.x;
		q.w = qq.w * start.w + qq.x * start.x + qq.y * start.y + qq.z * start.z;
	}
	else
	{
		q.x = -a.w * start.x - a.x * start.w + a.y * start.z - a.z * start.y;
		q.y = -a.w * start.y - a.y * start.w + a.z * start.x - a.x * start.z;
		q.z = -a.w * start.z - a.z * start.w + a.x * start.y - a.y * start.x;
		q.w = a.w * start.w - a.x * start.x - a.y * start.y - a.z * start.z;
	}
	float angle = GetHingeAngle(q, m_axis);
	m_unkC0 = angle;
	if (m_motor.TestLimits(angle))
		numRows = 6;
	size->m_numRows = numRows;
	size->m_unk4 = 5;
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
