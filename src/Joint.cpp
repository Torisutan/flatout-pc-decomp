// File name: inferred, see Joint.h.
#include "DynamicObject.h"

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
