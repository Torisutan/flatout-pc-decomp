// File name: inferred (functions 0x4311e0..0x431280 in address order).
#include "Drivetrain.h"

// FUNCTION: FLATOUT 0x004311e0
// name: inferred - slot 1 of every drivetrain vtable, clears the motion state
void DrivetrainPart::Reset()
{
	m_angularVelocity = 0.0f;
	m_angularAcceleration = 0.0f;
}

// FUNCTION: FLATOUT 0x004311f0
// name: inferred - own ratio times the total ratio of the first child
void DrivetrainPart::UpdateTotalRatio()
{
	m_totalRatio = m_ratio;
	if (GetChild(0))
		GetChild(0)->UpdateTotalRatio();
	if (GetChild(1))
		GetChild(1)->UpdateTotalRatio();
	if (GetChild(0))
		m_totalRatio *= GetChild(0)->m_totalRatio;
}

// FUNCTION: FLATOUT 0x00431230
// name: inferred - own inertia at the root plus that of the children
void DrivetrainPart::UpdateTotalInertia()
{
	m_totalInertia = m_inertia * m_totalRatio * m_totalRatio;
	for (int i = 0; i < 2; i++)
	{
		DrivetrainPart *child = m_children[i];
		if (child)
		{
			child->UpdateTotalInertia();
			m_totalInertia += child->m_totalInertia;
		}
	}
}

// FUNCTION: FLATOUT 0x00431280
// name: inferred - slot 4 of every drivetrain vtable, sums +0x38 and +0x3C over the children
void DrivetrainPart::CollectTorque()
{
	m_unk38 = 0.0f;
	m_unk3C = 0.0f;
	for (int i = 0; i < 2; i++)
	{
		DrivetrainPart *child = m_children[i];
		if (child)
		{
			child->CollectTorque();
			m_unk38 += m_children[i]->m_unk38;
			m_unk3C += m_children[i]->m_unk3C;
		}
	}
	m_unk38 *= m_invRatio;
	m_unk3C *= m_invRatio;
}
